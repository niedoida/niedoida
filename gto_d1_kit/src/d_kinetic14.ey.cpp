/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_32(double ae,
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
    const double C24553 = ae + be;
    const double C24555 = Pi / C24553;
    const double C24556 = std::sqrt(C24555);
    const double C24559 = std::pow(C24553, 2);
    const double C24558 = be * xAB;
    const double C24562 = 2. * C24553;
    const double C24561 = std::pow(C24558, 2);
    const double C24564 = C24556 / C24562;
    const double C24563 = C24556 * C24561;
    const double C24565 = C24563 / C24559;
    const double C24566 = C24565 + C24564;
    const double C24574 = ae * xAB;
    const double C24573 = C24566 * C24558;
    const double C24572 = 2. * C24559;
    const double C24571 = C24556 * C24558;
    const double C24576 = C24573 / C24553;
    const double C24575 = -2. * C24571;
    const double C24577 = C24575 / C24572;
    const double C24578 = C24577 - C24576;
    const double C24586 = be * yAB;
    const double C24592 = ae * yAB;
    const double C24591 = std::pow(C24586, 2);
    const double C24590 = C24556 * C24586;
    const double C24594 = C24556 * C24591;
    const double C24593 = -2. * C24590;
    const double C24596 = C24594 / C24559;
    const double C24595 = C24593 / C24572;
    const double C24597 = C24596 + C24564;
    const double C24598 = C24597 * C24586;
    const double C24599 = C24598 / C24553;
    const double C24600 = C24595 - C24599;
    const double C24603 = be * zAB;
    const double C24608 = ae * zAB;
    const double C24607 = std::pow(C24603, 2);
    const double C24606 = C24556 * C24603;
    const double C24610 = C24556 * C24607;
    const double C24609 = -2. * C24606;
    const double C24612 = C24610 / C24559;
    const double C24611 = C24609 / C24572;
    const double C24613 = C24612 + C24564;
    const double C24614 = C24613 * C24603;
    const double C24615 = C24614 / C24553;
    const double C24616 = C24611 - C24615;
    const double C24650 = C24608 * C24606;
    const double C24649 = C24592 * C24590;
    const double C24648 = C24574 * C24571;
    const double C24647 = C24613 * C24608;
    const double C24646 = 3. * C24613;
    const double C24645 = C24616 * C24608;
    const double C24644 = std::pow(C24603, 2);
    const double C24643 = C24597 * C24592;
    const double C24642 = 3. * C24597;
    const double C24641 = C24600 * C24592;
    const double C24640 = std::pow(C24586, 2);
    const double C24639 = C24556 * C24574;
    const double C24638 = ae * zAB;
    const double C24637 = ae * yAB;
    const double C24636 = C24566 * C24574;
    const double C24635 = 3. * C24566;
    const double C24634 = 2. * C24559;
    const double C24633 = C24556 * C24558;
    const double C24632 = 2. * C24553;
    const double C24631 = be * xAB;
    const double C24666 = C24650 / C24559;
    const double C24665 = C24649 / C24559;
    const double C24664 = C24648 / C24559;
    const double C24663 = C24647 / C24553;
    const double C24662 = C24646 / C24562;
    const double C24661 = C24645 / C24553;
    const double C24660 = C24556 * C24644;
    const double C24659 = C24643 / C24553;
    const double C24658 = C24642 / C24562;
    const double C24657 = C24641 / C24553;
    const double C24656 = C24556 * C24640;
    const double C24655 = C24639 / C24553;
    const double C24654 = C24636 / C24553;
    const double C24653 = C24635 / C24562;
    const double C24652 = -2. * C24633;
    const double C24651 = C24556 / C24632;
    const double C24677 = C24564 - C24666;
    const double C24676 = C24564 - C24665;
    const double C24675 = C24564 - C24664;
    const double C24674 = C24663 + C24611;
    const double C24673 = C24661 + C24662;
    const double C24672 = C24660 / C24559;
    const double C24671 = C24659 + C24595;
    const double C24670 = C24657 + C24658;
    const double C24669 = C24656 / C24559;
    const double C24668 = C24654 + C24577;
    const double C24667 = C24652 / C24634;
    const double C24679 = C24672 + C24564;
    const double C24678 = C24669 + C24564;
    const double C23495 = std::sqrt(Pi / (ae + be));
    const double C23496 = -(std::sqrt(Pi / C24553) * C24631) / C24553;
    const double C23497 =
        (C24556 * std::pow(C24631, 2)) / std::pow(C24553, 2) + C24651;
    const double C23498 =
        C24667 -
        (((C24556 * std::pow(C24558, 2)) / C24559 + C24651) * C24558) / C24553;
    const double C23499 =
        ((C24667 - (C24566 * C24558) / C24553) * ae * xAB) / C24553 + C24653;
    const double C23502 = -(C24556 * be * yAB) / C24553;
    const double C23503 =
        (((C24578 * C24574) / C24553 + C24653) * C24574) / C24553 +
        (3 * C24668 + C24578) / C24562;
    const double C23504 = -(C24556 * be * zAB) / C24553;
    const double C23726 = (C24556 * std::pow(C24637, 2)) / C24559 + C24564;
    const double C23727 = (C24556 * C24637) / C24553;
    const double C23786 = (C24556 * std::pow(C24638, 2)) / C24559 + C24564;
    const double C23787 = (C24556 * C24638) / C24553;
    const double C23853 =
        (-2. * C24556 * C24586) / C24572 - (C24678 * C24586) / C24553;
    const double C23855 = (C24556 * std::pow(C24574, 2)) / C24559 + C24564;
    const double C23955 =
        (C24670 * C24592) / C24553 + (3 * C24671 + C24600) / C24562;
    const double C24066 =
        (-2. * C24556 * C24603) / C24572 - (C24679 * C24603) / C24553;
    const double C24134 =
        (C24673 * C24608) / C24553 + (3 * C24674 + C24616) / C24562;
    const double C24244 =
        (C24668 * C24574) / C24553 + (2 * C24675 + C24566) / C24562;
    const double C24291 =
        (C24676 * C24592) / C24553 +
        ((C24556 * C24592) / C24553 - C24590 / C24553) / C24562;
    const double C24350 =
        (C24677 * C24608) / C24553 +
        ((C24556 * C24608) / C24553 - C24606 / C24553) / C24562;
    const double C24405 =
        (C24671 * C24592) / C24553 + (2 * C24676 + C24597) / C24562;
    const double C24446 =
        (C24675 * C24574) / C24553 + (C24655 - C24571 / C24553) / C24562;
    const double C24490 =
        (C24674 * C24608) / C24553 + (2 * C24677 + C24613) / C24562;
    const double C23519 = ae * C23504;
    const double C23518 = ae * C23502;
    const double C23517 = be * zAB;
    const double C23516 = be * yAB;
    const double C23515 = std::pow(ae, 2);
    const double C23514 = ae * C23499;
    const double C23513 = ae * C23497;
    const double C23512 = ae * C23498;
    const double C23511 = ae * xAB;
    const double C23510 = be * C23496;
    const double C23509 = be * C23497;
    const double C23508 = be * xAB;
    const double C23507 = ae * C23496;
    const double C23506 = ae + be;
    const double C23505 = be * C23495;
    const double C23536 = 2 * C23519;
    const double C23535 = 2 * C23518;
    const double C23534 = std::pow(C23508, 2);
    const double C23533 = C23508 / C23506;
    const double C23532 = std::pow(C23506, 2);
    const double C23531 = C23517 / C23506;
    const double C23530 = Pi / C23506;
    const double C23529 = C23516 / C23506;
    const double C23528 = 2 * C23514;
    const double C23527 = 2 * C23513;
    const double C23526 = 2 * C23512;
    const double C23525 = 2 * C23510;
    const double C23524 = 2 * C23507;
    const double C23523 = 2 * C23509;
    const double C23522 = C23507 * C23508;
    const double C23521 = 2. * C23506;
    const double C23520 = 2 * C23505;
    const double C23546 = 2. * C23532;
    const double C23545 = std::pow(C23533, 2);
    const double C23544 = std::pow(C23531, 2);
    const double C23543 = be * C23524;
    const double C23542 = std::sqrt(C23530);
    const double C23541 = 1 / C23521;
    const double C23540 = std::pow(C23529, 2);
    const double C23539 = C23524 - C23525;
    const double C23538 = 2 * C23522;
    const double C23537 = -C23520;
    const double C23556 = C23542 / C23521;
    const double C23555 = C23542 * C23534;
    const double C23554 = C23545 + C23541;
    const double C23553 = C23542 * C23508;
    const double C23552 = C23544 + C23541;
    const double C23551 = 4 * C23543;
    const double C23550 = C23540 + C23541;
    const double C23549 = C23539 / C23521;
    const double C23548 = C23538 / C23506;
    const double C23547 = C23537 / C23521;
    const double C23564 = -2. * C23553;
    const double C23563 = C23555 / C23532;
    const double C23562 = C23515 * C23554;
    const double C23561 = ae * C23553;
    const double C23560 = C23515 * C23552;
    const double C23559 = -C23551;
    const double C23558 = C23515 * C23550;
    const double C23557 = C23547 - C23548;
    const double C23576 = C23564 / C23506;
    const double C23575 = C23564 / C23546;
    const double C23574 = C23563 + C23556;
    const double C23573 = 2 * C23562;
    const double C23572 = -2 * C23561;
    const double C23571 = 2 * C23560;
    const double C23570 = be * C23557;
    const double C23569 = C23559 / C23521;
    const double C23568 = ae * C23557;
    const double C23567 = 2 * C23558;
    const double C23566 = C23557 * C23508;
    const double C23565 = 2 * C23557;
    const double C23590 = C23574 * C23511;
    const double C23589 = 3. * C23574;
    const double C23588 = C23574 * C23508;
    const double C23587 = ae * C23574;
    const double C23586 = ae - C23573;
    const double C23585 = be * C23572;
    const double C23584 = ae - C23571;
    const double C23583 = 4 * C23570;
    const double C23582 = C23568 * C23508;
    const double C23581 = 2 * C23568;
    const double C23580 = ae - C23567;
    const double C23579 = C23565 + C23527;
    const double C23578 = C23566 / C23506;
    const double C23577 = C23565 - C23523;
    const double C23604 = C23590 / C23506;
    const double C23603 = C23589 / C23521;
    const double C23602 = C23588 / C23506;
    const double C23601 = 2 * C23587;
    const double C23600 = C23586 * C23542;
    const double C23599 = C23585 / C23532;
    const double C23598 = C23584 * C23542;
    const double C23597 = C23581 - C23583;
    const double C23596 = 2 * C23582;
    const double C23595 = be * C23581;
    const double C23594 = C23580 * C23542;
    const double C23593 = C23579 / C23521;
    const double C23592 = C23549 - C23578;
    const double C23591 = C23577 / C23521;
    const double C23616 = C23604 + C23575;
    const double C23615 = C23575 - C23602;
    const double C23614 = C23601 - C23542;
    const double C23613 = C23600 / C23521;
    const double C23612 = C23600 * C23508;
    const double C23611 = be * C23592;
    const double C23610 = C23597 / C23521;
    const double C23609 = C23596 / C23506;
    const double C23608 = 6 * C23595;
    const double C23607 = C23592 * C23511;
    const double C23606 = 3 * C23592;
    const double C23605 = C23592 * C23508;
    const double C23628 = 3 * C23616;
    const double C23627 = be * C23616;
    const double C23626 = C23615 * C23511;
    const double C23625 = ae * C23615;
    const double C23624 = C23614 * be;
    const double C23623 = C23612 / C23506;
    const double C23622 = 4 * C23611;
    const double C23621 = C23569 - C23609;
    const double C23620 = -C23608;
    const double C23619 = C23607 / C23506;
    const double C23618 = C23606 + C23526;
    const double C23617 = C23605 / C23506;
    const double C23642 = C23628 + C23615;
    const double C23641 = C23627 * ae;
    const double C23640 = C23626 / C23506;
    const double C23639 = 2 * C23625;
    const double C23638 = C23624 / C23506;
    const double C23637 = C23599 - C23623;
    const double C23636 = 2 * C23621;
    const double C23635 = be * C23621;
    const double C23634 = C23621 * C23508;
    const double C23633 = ae * C23621;
    const double C23632 = C23620 / C23521;
    const double C23631 = C23619 + C23593;
    const double C23630 = C23618 / C23521;
    const double C23629 = C23591 - C23617;
    const double C23655 = C23642 / C23521;
    const double C23654 = 2 * C23641;
    const double C23653 = C23640 + C23603;
    const double C23652 = C23639 - C23576;
    const double C23651 = C23637 * C23508;
    const double C23650 = C23637 / C23506;
    const double C23649 = C23636 - C23622;
    const double C23648 = 6 * C23635;
    const double C23647 = 2 * C23633;
    const double C23646 = C23634 / C23506;
    const double C23645 = C23633 * C23508;
    const double C23644 = 3 * C23631;
    const double C23643 = C23629 * C23511;
    const double C23665 = C23653 * C23511;
    const double C23664 = be * C23653;
    const double C23663 = C23652 * be;
    const double C23662 = C23651 / C23506;
    const double C23661 = C23649 / C23521;
    const double C23660 = C23647 - C23648;
    const double C23659 = C23610 - C23646;
    const double C23658 = 2 * C23645;
    const double C23657 = C23644 + C23629;
    const double C23656 = C23643 / C23506;
    const double C23675 = C23665 / C23506;
    const double C23674 = C23664 * ae;
    const double C23673 = C23663 / C23506;
    const double C23672 = C23613 - C23662;
    const double C23671 = C23659 * C23508;
    const double C23670 = C23660 / C23521;
    const double C23669 = be * C23659;
    const double C23668 = C23658 / C23506;
    const double C23667 = C23657 + C23528;
    const double C23666 = C23656 + C23630;
    const double C23683 = C23675 + C23655;
    const double C23682 = 2 * C23674;
    const double C23681 = C23672 + C23638;
    const double C23680 = C23671 / C23506;
    const double C23679 = 6 * C23669;
    const double C23678 = C23632 - C23668;
    const double C23677 = C23667 / C23521;
    const double C23676 = C23666 * C23511;
    const double C23692 = be * C23683;
    const double C23691 = C23681 * C23511;
    const double C23690 = C23682 / C23506;
    const double C23689 = 3 * C23681;
    const double C23688 = C23681 * C23508;
    const double C23687 = C23661 - C23680;
    const double C23686 = C23678 * C23508;
    const double C23685 = 2 * C23678;
    const double C23684 = C23676 / C23506;
    const double C23699 = 2 * C23692;
    const double C23698 = C23691 + C23637;
    const double C23697 = C23689 / C23521;
    const double C23696 = C23688 / C23506;
    const double C23695 = C23686 / C23506;
    const double C23694 = C23685 - C23679;
    const double C23693 = C23684 + C23677;
    const double C23704 = C23699 - C23615;
    const double C23703 = C23698 + C23654;
    const double C23702 = C23650 - C23696;
    const double C23701 = C23670 - C23695;
    const double C23700 = C23694 / C23521;
    const double C23708 = C23704 * ae;
    const double C23707 = 3 * C23703;
    const double C23706 = C23702 + C23673;
    const double C23705 = C23701 * C23508;
    const double C23712 = C23708 / C23506;
    const double C23711 = C23707 / C23506;
    const double C23710 = C23706 * C23511;
    const double C23709 = C23705 / C23506;
    const double C23715 = C23711 + C23706;
    const double C23714 = C23710 / C23506;
    const double C23713 = C23700 - C23709;
    const double C23717 = C23715 / C23521;
    const double C23716 = C23714 + C23697;
    const double C23718 = C23716 + C23690;
    const double C23719 = C23718 * C23511;
    const double C23720 = C23719 / C23506;
    const double C23721 = C23720 + C23717;
    const double C23722 = C23721 + C23712;
    const double C23734 = C23518 * C23516;
    const double C23733 = be * C24556;
    const double C23732 = be * C23535;
    const double C23731 = ae * C23727;
    const double C23730 = ae * C24556;
    const double C23729 = C23594 / C23521;
    const double C23728 = ae * yAB;
    const double C23743 = 2 * C23734;
    const double C23742 = 2 * C23733;
    const double C23741 = 4 * C23732;
    const double C23740 = 2 * C23731;
    const double C23739 = 2. * C23730;
    const double C23738 = C23518 * C23728;
    const double C23737 = std::pow(C23728, 2);
    const double C23736 = C23542 * C23728;
    const double C23735 = C23594 * C23728;
    const double C23752 = C23743 / C23506;
    const double C23751 = -C23742;
    const double C23750 = -C23741;
    const double C23749 = C23535 + C23740;
    const double C23748 = C23739 / C23521;
    const double C23747 = 2 * C23738;
    const double C23746 = C23542 * C23737;
    const double C23745 = be * C23736;
    const double C23744 = C23735 / C23506;
    const double C23758 = C23751 / C23521;
    const double C23757 = C23750 / C23521;
    const double C23756 = C23749 / C23521;
    const double C23755 = C23747 / C23506;
    const double C23754 = C23746 / C23532;
    const double C23753 = 2 * C23745;
    const double C23762 = C23758 - C23752;
    const double C23761 = C23755 + C23748;
    const double C23760 = C23754 + C23556;
    const double C23759 = ae * C23753;
    const double C23766 = ae * C23762;
    const double C23765 = C23761 * C23728;
    const double C23764 = be * C23760;
    const double C23763 = C23759 / C23532;
    const double C23770 = C23766 * C23516;
    const double C23769 = C23765 / C23506;
    const double C23768 = 2 * C23764;
    const double C23767 = C23744 + C23763;
    const double C23774 = 2 * C23770;
    const double C23773 = C23769 + C23756;
    const double C23772 = C23768 - C23542;
    const double C23771 = C23767 * C23728;
    const double C23777 = C23774 / C23506;
    const double C23776 = C23772 * ae;
    const double C23775 = C23771 / C23506;
    const double C23780 = C23757 - C23777;
    const double C23779 = C23776 / C23506;
    const double C23778 = C23775 + C23729;
    const double C23782 = ae * C23780;
    const double C23781 = C23778 + C23779;
    const double C23794 = C23519 * C23517;
    const double C23793 = be * C24556;
    const double C23792 = be * C23536;
    const double C23791 = ae * C23787;
    const double C23790 = ae * C24556;
    const double C23789 = C23598 / C23521;
    const double C23788 = ae * zAB;
    const double C23803 = 2 * C23794;
    const double C23802 = 2 * C23793;
    const double C23801 = 4 * C23792;
    const double C23800 = 2 * C23791;
    const double C23799 = 2. * C23790;
    const double C23798 = C23519 * C23788;
    const double C23797 = std::pow(C23788, 2);
    const double C23796 = C23542 * C23788;
    const double C23795 = C23598 * C23788;
    const double C23812 = C23803 / C23506;
    const double C23811 = -C23802;
    const double C23810 = -C23801;
    const double C23809 = C23536 + C23800;
    const double C23808 = C23799 / C23521;
    const double C23807 = 2 * C23798;
    const double C23806 = C23542 * C23797;
    const double C23805 = be * C23796;
    const double C23804 = C23795 / C23506;
    const double C23818 = C23811 / C23521;
    const double C23817 = C23810 / C23521;
    const double C23816 = C23809 / C23521;
    const double C23815 = C23807 / C23506;
    const double C23814 = C23806 / C23532;
    const double C23813 = 2 * C23805;
    const double C23822 = C23818 - C23812;
    const double C23821 = C23815 + C23808;
    const double C23820 = C23814 + C23556;
    const double C23819 = ae * C23813;
    const double C23826 = ae * C23822;
    const double C23825 = C23821 * C23788;
    const double C23824 = be * C23820;
    const double C23823 = C23819 / C23532;
    const double C23830 = C23826 * C23517;
    const double C23829 = C23825 / C23506;
    const double C23828 = 2 * C23824;
    const double C23827 = C23804 + C23823;
    const double C23834 = 2 * C23830;
    const double C23833 = C23829 + C23816;
    const double C23832 = C23828 - C23542;
    const double C23831 = C23827 * C23788;
    const double C23837 = C23834 / C23506;
    const double C23836 = C23832 * ae;
    const double C23835 = C23831 / C23506;
    const double C23840 = C23817 - C23837;
    const double C23839 = C23836 / C23506;
    const double C23838 = C23835 + C23789;
    const double C23842 = ae * C23840;
    const double C23841 = C23838 + C23839;
    const double C23870 = C23782 * C23516;
    const double C23869 = 2 * C23766;
    const double C23868 = C23762 * C23516;
    const double C23867 = be * C23502;
    const double C23866 = be * C24678;
    const double C23865 = 2 * C23762;
    const double C23864 = std::pow(C23511, 2);
    const double C23863 = C23542 * C23511;
    const double C23862 = C23600 * C23511;
    const double C23861 = std::pow(C23516, 2);
    const double C23860 = C23594 * C23516;
    const double C23859 = C23542 * C23516;
    const double C23858 = ae * C24655;
    const double C23857 = ae * C23495;
    const double C23856 = C23507 * C23511;
    const double C23885 = 2 * C23870;
    const double C23884 = be * C23869;
    const double C23883 = C23868 / C23506;
    const double C23882 = 2 * C23867;
    const double C23881 = 2 * C23866;
    const double C23880 = C23542 * C23864;
    const double C23879 = be * C23863;
    const double C23878 = C23862 / C23506;
    const double C23877 = -2. * C23859;
    const double C23876 = C23542 * C23861;
    const double C23875 = C23860 / C23506;
    const double C23874 = ae * C23859;
    const double C23873 = 2 * C23858;
    const double C23872 = 2. * C23857;
    const double C23871 = 2 * C23856;
    const double C23898 = C23885 / C23506;
    const double C23897 = 6 * C23884;
    const double C23896 = C23535 - C23882;
    const double C23895 = C23865 - C23881;
    const double C23894 = C23880 / C23532;
    const double C23893 = 2 * C23879;
    const double C23892 = C23877 / C23506;
    const double C23891 = C23877 / C23546;
    const double C23890 = C23876 / C23532;
    const double C23889 = -2 * C23874;
    const double C23888 = C23524 + C23873;
    const double C23887 = C23872 / C23521;
    const double C23886 = C23871 / C23506;
    const double C23907 = -C23897;
    const double C23906 = C23896 / C23521;
    const double C23905 = C23895 / C23521;
    const double C23904 = C23894 + C23556;
    const double C23903 = ae * C23893;
    const double C23902 = C23890 + C23556;
    const double C23901 = be * C23889;
    const double C23900 = C23888 / C23521;
    const double C23899 = C23886 + C23887;
    const double C23915 = C23907 / C23521;
    const double C23914 = C23906 - C23883;
    const double C23913 = be * C23904;
    const double C23912 = C23903 / C23532;
    const double C23911 = C23902 * C23516;
    const double C23910 = ae * C23902;
    const double C23909 = C23901 / C23532;
    const double C23908 = C23899 * C23511;
    const double C23923 = C23915 - C23898;
    const double C23922 = C23914 * C23516;
    const double C23921 = 2 * C23913;
    const double C23920 = C23878 + C23912;
    const double C23919 = C23911 / C23506;
    const double C23918 = 2 * C23910;
    const double C23917 = C23909 - C23875;
    const double C23916 = C23908 / C23506;
    const double C23931 = C23922 / C23506;
    const double C23930 = C23921 - C23542;
    const double C23929 = C23920 * C23511;
    const double C23928 = C23891 - C23919;
    const double C23927 = C23918 - C23542;
    const double C23926 = C23917 * C23516;
    const double C23925 = C23917 / C23506;
    const double C23924 = C23916 + C23900;
    const double C23937 = C23905 - C23931;
    const double C23936 = C23930 * ae;
    const double C23935 = C23929 / C23506;
    const double C23934 = ae * C23928;
    const double C23933 = C23927 * be;
    const double C23932 = C23926 / C23506;
    const double C23942 = C23936 / C23506;
    const double C23941 = C23935 + C23613;
    const double C23940 = 2 * C23934;
    const double C23939 = C23933 / C23506;
    const double C23938 = C23729 - C23932;
    const double C23945 = C23941 + C23942;
    const double C23944 = C23940 - C23892;
    const double C23943 = C23938 + C23939;
    const double C23947 = C23944 * be;
    const double C23946 = C23943 * C23516;
    const double C23949 = C23947 / C23506;
    const double C23948 = C23946 / C23506;
    const double C23950 = C23925 - C23948;
    const double C23951 = C23950 + C23949;
    const double C23976 = be * C23914;
    const double C23975 = 2 * C23780;
    const double C23974 = C23923 * C23516;
    const double C23973 = be * C23780;
    const double C23972 = 2 * C23782;
    const double C23971 = C23780 * C23516;
    const double C23970 = be * C23762;
    const double C23969 = 2 * C23923;
    const double C23968 = ae * C24670;
    const double C23967 = ae * C24678;
    const double C23966 = C23914 * C23728;
    const double C23965 = ae * C23853;
    const double C23964 = 3 * C23914;
    const double C23963 = C23937 * C23728;
    const double C23962 = C23902 * C23728;
    const double C23961 = C23943 * C23728;
    const double C23960 = 3. * C23902;
    const double C23959 = C23928 * C23728;
    const double C23958 = 3 * C23943;
    const double C23957 = C23951 * C23728;
    const double C23992 = 4 * C23976;
    const double C23991 = C23974 / C23506;
    const double C23990 = 6 * C23973;
    const double C23989 = C23971 / C23506;
    const double C23988 = 4 * C23970;
    const double C23987 = 2 * C23968;
    const double C23986 = 2 * C23967;
    const double C23985 = C23966 / C23506;
    const double C23984 = 2 * C23965;
    const double C23983 = C23963 / C23506;
    const double C23982 = C23962 / C23506;
    const double C23981 = C23961 + C23917;
    const double C23980 = C23960 / C23521;
    const double C23979 = C23959 / C23506;
    const double C23978 = C23958 / C23521;
    const double C23977 = C23957 / C23506;
    const double C24000 = C23975 - C23992;
    const double C23999 = C23972 - C23990;
    const double C23998 = C23869 - C23988;
    const double C23997 = C23865 + C23986;
    const double C23996 = C23964 + C23984;
    const double C23995 = C23982 + C23891;
    const double C23994 = C23979 + C23980;
    const double C23993 = C23977 + C23978;
    const double C24009 = C24000 / C23521;
    const double C24008 = C23999 / C23521;
    const double C24007 = C23998 / C23521;
    const double C24006 = C23997 / C23521;
    const double C24005 = C23996 / C23521;
    const double C24004 = 3 * C23995;
    const double C24003 = C23994 * C23728;
    const double C24002 = be * C23995;
    const double C24001 = be * C23994;
    const double C24017 = C24008 - C23991;
    const double C24016 = C24007 - C23989;
    const double C24015 = C23985 + C24006;
    const double C24014 = C23983 + C24005;
    const double C24013 = C24004 + C23928;
    const double C24012 = C24003 / C23506;
    const double C24011 = C24002 * ae;
    const double C24010 = C24001 * ae;
    const double C24025 = C24016 * C23516;
    const double C24024 = C24017 * C23516;
    const double C24023 = be * C24016;
    const double C24022 = 3 * C24015;
    const double C24021 = C24014 * C23728;
    const double C24020 = C24013 / C23521;
    const double C24019 = 2 * C24011;
    const double C24018 = 2 * C24010;
    const double C24033 = C24025 / C23506;
    const double C24032 = C24024 / C23506;
    const double C24031 = 6 * C24023;
    const double C24030 = C24022 + C23937;
    const double C24029 = C24021 / C23506;
    const double C24028 = C24012 + C24020;
    const double C24027 = C23981 + C24019;
    const double C24026 = C24018 / C23506;
    const double C24039 = C24009 - C24033;
    const double C24038 = C23969 - C24031;
    const double C24037 = C24030 + C23987;
    const double C24036 = be * C24028;
    const double C24035 = 3 * C24027;
    const double C24034 = C23993 + C24026;
    const double C24044 = C24038 / C23521;
    const double C24043 = C24037 / C23521;
    const double C24042 = 2 * C24036;
    const double C24041 = C24035 / C23506;
    const double C24040 = C24034 * C23728;
    const double C24049 = C24044 - C24032;
    const double C24048 = C24029 + C24043;
    const double C24047 = C24042 - C23928;
    const double C24046 = C24041 + C23951;
    const double C24045 = C24040 / C23506;
    const double C24051 = C24047 * ae;
    const double C24050 = C24046 / C23521;
    const double C24053 = C24051 / C23506;
    const double C24052 = C24045 + C24050;
    const double C24054 = C24052 + C24053;
    const double C24076 = C23842 * C23517;
    const double C24075 = 2 * C23826;
    const double C24074 = C23822 * C23517;
    const double C24073 = be * C23504;
    const double C24072 = be * C24679;
    const double C24071 = 2 * C23822;
    const double C24070 = std::pow(C23517, 2);
    const double C24069 = C23598 * C23517;
    const double C24068 = C23542 * C23517;
    const double C24085 = 2 * C24076;
    const double C24084 = be * C24075;
    const double C24083 = C24074 / C23506;
    const double C24082 = 2 * C24073;
    const double C24081 = 2 * C24072;
    const double C24080 = -2. * C24068;
    const double C24079 = C23542 * C24070;
    const double C24078 = C24069 / C23506;
    const double C24077 = ae * C24068;
    const double C24093 = C24085 / C23506;
    const double C24092 = 6 * C24084;
    const double C24091 = C23536 - C24082;
    const double C24090 = C24071 - C24081;
    const double C24089 = C24080 / C23506;
    const double C24088 = C24080 / C23546;
    const double C24087 = C24079 / C23532;
    const double C24086 = -2 * C24077;
    const double C24098 = -C24092;
    const double C24097 = C24091 / C23521;
    const double C24096 = C24090 / C23521;
    const double C24095 = C24087 + C23556;
    const double C24094 = be * C24086;
    const double C24103 = C24098 / C23521;
    const double C24102 = C24097 - C24083;
    const double C24101 = C24095 * C23517;
    const double C24100 = ae * C24095;
    const double C24099 = C24094 / C23532;
    const double C24108 = C24103 - C24093;
    const double C24107 = C24102 * C23517;
    const double C24106 = C24101 / C23506;
    const double C24105 = 2 * C24100;
    const double C24104 = C24099 - C24078;
    const double C24113 = C24107 / C23506;
    const double C24112 = C24088 - C24106;
    const double C24111 = C24105 - C23542;
    const double C24110 = C24104 * C23517;
    const double C24109 = C24104 / C23506;
    const double C24117 = C24096 - C24113;
    const double C24116 = ae * C24112;
    const double C24115 = C24111 * be;
    const double C24114 = C24110 / C23506;
    const double C24120 = 2 * C24116;
    const double C24119 = C24115 / C23506;
    const double C24118 = C23789 - C24114;
    const double C24122 = C24120 - C24089;
    const double C24121 = C24118 + C24119;
    const double C24124 = C24122 * be;
    const double C24123 = C24121 * C23517;
    const double C24126 = C24124 / C23506;
    const double C24125 = C24123 / C23506;
    const double C24127 = C24109 - C24125;
    const double C24128 = C24127 + C24126;
    const double C24155 = be * C24102;
    const double C24154 = 2 * C23840;
    const double C24153 = C24108 * C23517;
    const double C24152 = be * C23840;
    const double C24151 = 2 * C23842;
    const double C24150 = C23840 * C23517;
    const double C24149 = be * C23822;
    const double C24148 = 2 * C24108;
    const double C24147 = ae * C24673;
    const double C24146 = ae * C24679;
    const double C24145 = C24102 * C23788;
    const double C24144 = ae * C24066;
    const double C24143 = 3 * C24102;
    const double C24142 = C24117 * C23788;
    const double C24141 = C24095 * C23788;
    const double C24140 = C24121 * C23788;
    const double C24139 = 3. * C24095;
    const double C24138 = C24112 * C23788;
    const double C24137 = 3 * C24121;
    const double C24136 = C24128 * C23788;
    const double C24171 = 4 * C24155;
    const double C24170 = C24153 / C23506;
    const double C24169 = 6 * C24152;
    const double C24168 = C24150 / C23506;
    const double C24167 = 4 * C24149;
    const double C24166 = 2 * C24147;
    const double C24165 = 2 * C24146;
    const double C24164 = C24145 / C23506;
    const double C24163 = 2 * C24144;
    const double C24162 = C24142 / C23506;
    const double C24161 = C24141 / C23506;
    const double C24160 = C24140 + C24104;
    const double C24159 = C24139 / C23521;
    const double C24158 = C24138 / C23506;
    const double C24157 = C24137 / C23521;
    const double C24156 = C24136 / C23506;
    const double C24179 = C24154 - C24171;
    const double C24178 = C24151 - C24169;
    const double C24177 = C24075 - C24167;
    const double C24176 = C24071 + C24165;
    const double C24175 = C24143 + C24163;
    const double C24174 = C24161 + C24088;
    const double C24173 = C24158 + C24159;
    const double C24172 = C24156 + C24157;
    const double C24188 = C24179 / C23521;
    const double C24187 = C24178 / C23521;
    const double C24186 = C24177 / C23521;
    const double C24185 = C24176 / C23521;
    const double C24184 = C24175 / C23521;
    const double C24183 = 3 * C24174;
    const double C24182 = C24173 * C23788;
    const double C24181 = be * C24174;
    const double C24180 = be * C24173;
    const double C24196 = C24187 - C24170;
    const double C24195 = C24186 - C24168;
    const double C24194 = C24164 + C24185;
    const double C24193 = C24162 + C24184;
    const double C24192 = C24183 + C24112;
    const double C24191 = C24182 / C23506;
    const double C24190 = C24181 * ae;
    const double C24189 = C24180 * ae;
    const double C24204 = C24195 * C23517;
    const double C24203 = C24196 * C23517;
    const double C24202 = be * C24195;
    const double C24201 = 3 * C24194;
    const double C24200 = C24193 * C23788;
    const double C24199 = C24192 / C23521;
    const double C24198 = 2 * C24190;
    const double C24197 = 2 * C24189;
    const double C24212 = C24204 / C23506;
    const double C24211 = C24203 / C23506;
    const double C24210 = 6 * C24202;
    const double C24209 = C24201 + C24117;
    const double C24208 = C24200 / C23506;
    const double C24207 = C24191 + C24199;
    const double C24206 = C24160 + C24198;
    const double C24205 = C24197 / C23506;
    const double C24218 = C24188 - C24212;
    const double C24217 = C24148 - C24210;
    const double C24216 = C24209 + C24166;
    const double C24215 = be * C24207;
    const double C24214 = 3 * C24206;
    const double C24213 = C24172 + C24205;
    const double C24223 = C24217 / C23521;
    const double C24222 = C24216 / C23521;
    const double C24221 = 2 * C24215;
    const double C24220 = C24214 / C23506;
    const double C24219 = C24213 * C23788;
    const double C24228 = C24223 - C24211;
    const double C24227 = C24208 + C24222;
    const double C24226 = C24221 - C24112;
    const double C24225 = C24220 + C24128;
    const double C24224 = C24219 / C23506;
    const double C24230 = C24226 * ae;
    const double C24229 = C24225 / C23521;
    const double C24232 = C24230 / C23506;
    const double C24231 = C24224 + C24229;
    const double C24233 = C24231 + C24232;
    const double C24252 = C23616 * C23511;
    const double C24251 = C23511 * C23553;
    const double C24250 = C23637 * C23511;
    const double C24249 = C23511 * C23703;
    const double C24248 = ae * C24668;
    const double C24247 = 4. * C23507;
    const double C24246 = C23557 * C23511;
    const double C24245 = C23631 * C23511;
    const double C24260 = C24252 / C23506;
    const double C24259 = C24251 / C23532;
    const double C24258 = C24250 / C23506;
    const double C24257 = C24249 / C23532;
    const double C24256 = 2 * C24248;
    const double C24255 = C24247 / C23521;
    const double C24254 = C24246 / C23506;
    const double C24253 = C24245 / C23506;
    const double C24263 = C23556 - C24259;
    const double C24262 = C24258 + C23613;
    const double C24261 = C24254 + C24255;
    const double C24266 = 2 * C24263;
    const double C24265 = be * C24263;
    const double C24264 = 2 * C24261;
    const double C24269 = C24266 + C23574;
    const double C24268 = C24265 * ae;
    const double C24267 = C24264 + C23592;
    const double C24272 = C24269 / C23521;
    const double C24271 = 2 * C24268;
    const double C24270 = C24267 + C24256;
    const double C24275 = C24260 + C24272;
    const double C24274 = C24271 / C23506;
    const double C24273 = C24270 / C23521;
    const double C24278 = be * C24275;
    const double C24277 = C24262 + C24274;
    const double C24276 = C24253 + C24273;
    const double C24280 = 2 * C24278;
    const double C24279 = 2 * C24277;
    const double C24282 = C24280 - C23574;
    const double C24281 = C24279 + C23681;
    const double C24284 = C24282 * ae;
    const double C24283 = C24281 / C23521;
    const double C24286 = C24284 / C23506;
    const double C24285 = C24257 + C24283;
    const double C24287 = C24285 + C24286;
    const double C24301 = ae * C24676;
    const double C24300 = C23761 + C23762;
    const double C24299 = 4. * C23518;
    const double C24298 = C23762 * C23728;
    const double C24297 = C23859 / C23506;
    const double C24296 = C23736 / C23506;
    const double C24295 = C23767 + C23917;
    const double C24294 = C23728 * C23859;
    const double C24293 = C23917 * C23728;
    const double C24308 = 2 * C24301;
    const double C24307 = C24299 / C23521;
    const double C24306 = C24298 / C23506;
    const double C24305 = C24296 - C24297;
    const double C24304 = C24295 / C23521;
    const double C24303 = C24294 / C23532;
    const double C24302 = C24293 / C23506;
    const double C24313 = C24300 + C24308;
    const double C24312 = C24306 + C24307;
    const double C24311 = C24305 / C23521;
    const double C24310 = C23556 - C24303;
    const double C24309 = C24302 + C23729;
    const double C24317 = C24313 / C23521;
    const double C24316 = C24312 * C23728;
    const double C24315 = C24310 * C23728;
    const double C24314 = be * C24310;
    const double C24320 = C24316 / C23506;
    const double C24319 = C24315 / C23506;
    const double C24318 = C24314 * ae;
    const double C24323 = C24320 + C24317;
    const double C24322 = C24319 + C24311;
    const double C24321 = 2 * C24318;
    const double C24325 = be * C24322;
    const double C24324 = C24321 / C23506;
    const double C24327 = 2 * C24325;
    const double C24326 = C24309 + C24324;
    const double C24329 = C24327 + C24297;
    const double C24328 = C24326 * C23728;
    const double C24331 = C24329 * ae;
    const double C24330 = C24328 / C23506;
    const double C24333 = C24331 / C23506;
    const double C24332 = C24330 + C24304;
    const double C24334 = C24332 + C24333;
    const double C24360 = ae * C24677;
    const double C24359 = C23821 + C23822;
    const double C24358 = 4. * C23519;
    const double C24357 = C23822 * C23788;
    const double C24356 = C24068 / C23506;
    const double C24355 = C23796 / C23506;
    const double C24354 = C23827 + C24104;
    const double C24353 = C23788 * C24068;
    const double C24352 = C24104 * C23788;
    const double C24367 = 2 * C24360;
    const double C24366 = C24358 / C23521;
    const double C24365 = C24357 / C23506;
    const double C24364 = C24355 - C24356;
    const double C24363 = C24354 / C23521;
    const double C24362 = C24353 / C23532;
    const double C24361 = C24352 / C23506;
    const double C24372 = C24359 + C24367;
    const double C24371 = C24365 + C24366;
    const double C24370 = C24364 / C23521;
    const double C24369 = C23556 - C24362;
    const double C24368 = C24361 + C23789;
    const double C24376 = C24372 / C23521;
    const double C24375 = C24371 * C23788;
    const double C24374 = C24369 * C23788;
    const double C24373 = be * C24369;
    const double C24379 = C24375 / C23506;
    const double C24378 = C24374 / C23506;
    const double C24377 = C24373 * ae;
    const double C24382 = C24379 + C24376;
    const double C24381 = C24378 + C24370;
    const double C24380 = 2 * C24377;
    const double C24384 = be * C24381;
    const double C24383 = C24380 / C23506;
    const double C24386 = 2 * C24384;
    const double C24385 = C24368 + C24383;
    const double C24388 = C24386 + C24356;
    const double C24387 = C24385 * C23788;
    const double C24390 = C24388 * ae;
    const double C24389 = C24387 / C23506;
    const double C24392 = C24390 / C23506;
    const double C24391 = C24389 + C24363;
    const double C24393 = C24391 + C24392;
    const double C24413 = ae * C24671;
    const double C24412 = 2 * C24312;
    const double C24411 = C24015 * C23728;
    const double C24410 = 2 * C24310;
    const double C24409 = C23995 * C23728;
    const double C24408 = 2 * C24326;
    const double C24407 = C23728 * C24027;
    const double C24420 = 2 * C24413;
    const double C24419 = C24412 + C23914;
    const double C24418 = C24411 / C23506;
    const double C24417 = C24410 + C23902;
    const double C24416 = C24409 / C23506;
    const double C24415 = C24408 + C23943;
    const double C24414 = C24407 / C23532;
    const double C24423 = C24419 + C24420;
    const double C24422 = C24417 / C23521;
    const double C24421 = C24415 / C23521;
    const double C24426 = C24423 / C23521;
    const double C24425 = C24416 + C24422;
    const double C24424 = C24414 + C24421;
    const double C24428 = C24418 + C24426;
    const double C24427 = be * C24425;
    const double C24429 = 2 * C24427;
    const double C24430 = C24429 - C23902;
    const double C24431 = C24430 * ae;
    const double C24432 = C24431 / C23506;
    const double C24433 = C24424 + C24432;
    const double C24454 = C23553 / C23506;
    const double C24453 = C23863 / C23506;
    const double C24452 = C24263 * C23511;
    const double C24451 = C23920 + C23637;
    const double C24450 = C24277 * C23511;
    const double C24449 = ae * C24675;
    const double C24448 = C23899 + C23557;
    const double C24447 = C24261 * C23511;
    const double C24460 = C24453 - C24454;
    const double C24459 = C24452 / C23506;
    const double C24458 = C24451 / C23521;
    const double C24457 = C24450 / C23506;
    const double C24456 = 2 * C24449;
    const double C24455 = C24447 / C23506;
    const double C24463 = C24460 / C23521;
    const double C24462 = C24457 + C24458;
    const double C24461 = C24448 + C24456;
    const double C24465 = C24459 + C24463;
    const double C24464 = C24461 / C23521;
    const double C24467 = be * C24465;
    const double C24466 = C24455 + C24464;
    const double C24468 = 2 * C24467;
    const double C24469 = C24468 + C24454;
    const double C24470 = C24469 * ae;
    const double C24471 = C24470 / C23506;
    const double C24472 = C24462 + C24471;
    const double C24498 = ae * C24674;
    const double C24497 = 2 * C24371;
    const double C24496 = C24194 * C23788;
    const double C24495 = 2 * C24369;
    const double C24494 = C24174 * C23788;
    const double C24493 = 2 * C24385;
    const double C24492 = C23788 * C24206;
    const double C24505 = 2 * C24498;
    const double C24504 = C24497 + C24102;
    const double C24503 = C24496 / C23506;
    const double C24502 = C24495 + C24095;
    const double C24501 = C24494 / C23506;
    const double C24500 = C24493 + C24121;
    const double C24499 = C24492 / C23532;
    const double C24508 = C24504 + C24505;
    const double C24507 = C24502 / C23521;
    const double C24506 = C24500 / C23521;
    const double C24511 = C24508 / C23521;
    const double C24510 = C24501 + C24507;
    const double C24509 = C24499 + C24506;
    const double C24513 = C24503 + C24511;
    const double C24512 = be * C24510;
    const double C24514 = 2 * C24512;
    const double C24515 = C24514 - C24095;
    const double C24516 = C24515 * ae;
    const double C24517 = C24516 / C23506;
    const double C24518 = C24509 + C24517;
    const double C24741 = ae * C24102;
    const double C24740 = C24195 * C23788;
    const double C24739 = C24170 - C24187;
    const double C24738 = C23668 - C23632;
    const double C24737 = 6. * C23568;
    const double C24736 = C23621 * C23511;
    const double C24735 = ae * C23914;
    const double C24734 = C24016 * C23728;
    const double C24733 = C23991 - C24008;
    const double C24732 = 6. * C23826;
    const double C24731 = C23840 * C23788;
    const double C24730 = 8. * C23842;
    const double C24729 = C24108 * C23788;
    const double C24728 = C24093 - C24103;
    const double C24727 = 6. * C23766;
    const double C24726 = C23780 * C23728;
    const double C24725 = 8. * C23782;
    const double C24724 = C23923 * C23728;
    const double C24723 = C23695 - C23670;
    const double C24722 = C23898 - C23915;
    const double C24721 = ae * C23592;
    const double C24720 = C23659 * C23511;
    const double C24719 = 8. * C23633;
    const double C24718 = C23678 * C23511;
    const double C24717 = ae * C24195;
    const double C24716 = C24196 * C23788;
    const double C24715 = ae * C24218;
    const double C24714 = 3 * C24196;
    const double C24713 = C24228 * C23788;
    const double C24712 = C24211 - C24223;
    const double C24711 = ae * C24016;
    const double C24710 = C24017 * C23728;
    const double C24709 = ae * C24039;
    const double C24708 = 3 * C24017;
    const double C24707 = C24049 * C23728;
    const double C24706 = -2 * C23633;
    const double C24705 = C24032 - C24044;
    const double C24704 = ae * C23524;
    const double C24703 = C23568 * C23511;
    const double C24702 = ae * C23581;
    const double C24701 = C23633 * C23511;
    const double C24700 = -2 * C23842;
    const double C24699 = ae * C23536;
    const double C24698 = C23826 * C23788;
    const double C24697 = ae * C24075;
    const double C24696 = C23842 * C23788;
    const double C24695 = ae * C23535;
    const double C24694 = C23766 * C23728;
    const double C24693 = ae * C23869;
    const double C24692 = C23782 * C23728;
    const double C24691 = C23709 - C23700;
    const double C24690 = C23758 - C23812;
    const double C24689 = -2 * C23782;
    const double C24688 = ae * C23659;
    const double C24687 = C23701 * C23511;
    const double C24686 = ae * C23687;
    const double C24685 = 3 * C23701;
    const double C24684 = C23713 * C23511;
    const double C24784 = 4 * C24741;
    const double C24783 = C24740 / C23506;
    const double C24782 = C24737 / C23521;
    const double C24781 = C24736 / C23506;
    const double C24780 = 4 * C24735;
    const double C24779 = C24734 / C23506;
    const double C24778 = C24732 / C23521;
    const double C24777 = C24731 / C23506;
    const double C24776 = C24730 / C23521;
    const double C24775 = C24729 / C23506;
    const double C24774 = C24727 / C23521;
    const double C24773 = C24726 / C23506;
    const double C24772 = C24725 / C23521;
    const double C24771 = C24724 / C23506;
    const double C24770 = 4 * C24721;
    const double C24769 = C24720 / C23506;
    const double C24768 = C24719 / C23521;
    const double C24767 = C24718 / C23506;
    const double C24766 = 6 * C24717;
    const double C24765 = C24716 / C23506;
    const double C24764 = 6 * C24715;
    const double C24763 = C24713 / C23506;
    const double C24762 = 6 * C24711;
    const double C24761 = C24710 / C23506;
    const double C24760 = 6 * C24709;
    const double C24759 = C24707 / C23506;
    const double C24758 = 4. * C24704;
    const double C24757 = 2 * C24703;
    const double C24756 = 6. * C24702;
    const double C24755 = 2 * C24701;
    const double C24754 = 4. * C24699;
    const double C24753 = 2 * C24698;
    const double C24752 = 6. * C24697;
    const double C24751 = 2 * C24696;
    const double C24750 = 4. * C24695;
    const double C24749 = 2 * C24694;
    const double C24748 = 6. * C24693;
    const double C24747 = 2 * C24692;
    const double C24746 = ae * C24690;
    const double C24745 = 6 * C24688;
    const double C24744 = C24687 / C23506;
    const double C24743 = 6 * C24686;
    const double C24742 = C24684 / C23506;
    const double C24812 = C24154 + C24784;
    const double C24811 = C24781 + C24782;
    const double C24810 = C23975 + C24780;
    const double C24809 = C24777 + C24778;
    const double C24808 = C24775 + C24776;
    const double C24807 = C24773 + C24774;
    const double C24806 = C24771 + C24772;
    const double C24805 = C23636 + C24770;
    const double C24804 = C24767 + C24768;
    const double C24803 = C24148 + C24766;
    const double C24802 = C24714 + C24764;
    const double C24801 = C23969 + C24762;
    const double C24800 = C24708 + C24760;
    const double C24799 = C24758 / C23521;
    const double C24798 = C24757 / C23506;
    const double C24797 = C24756 / C23521;
    const double C24796 = C24755 / C23506;
    const double C24795 = C24754 / C23521;
    const double C24794 = C24753 / C23506;
    const double C24793 = C24752 / C23521;
    const double C24792 = C24751 / C23506;
    const double C24791 = C24750 / C23521;
    const double C24790 = C24749 / C23506;
    const double C24789 = C24748 / C23521;
    const double C24788 = C24747 / C23506;
    const double C24787 = C24746 * C23517;
    const double C24786 = C23685 + C24745;
    const double C24785 = C24685 + C24743;
    const double C24837 = C24812 / C23521;
    const double C24836 = 2 * C24808;
    const double C24835 = ae * C24811;
    const double C24834 = C24804 * C23511;
    const double C24833 = C24810 / C23521;
    const double C24832 = 2 * C24806;
    const double C24831 = ae * C24809;
    const double C24830 = C24808 * C23788;
    const double C24829 = ae * C24807;
    const double C24828 = C24806 * C23728;
    const double C24827 = C24805 / C23521;
    const double C24826 = 2 * C24804;
    const double C24825 = C24803 / C23521;
    const double C24824 = C24802 / C23521;
    const double C24823 = C24801 / C23521;
    const double C24822 = C24800 / C23521;
    const double C24821 = C24798 + C24799;
    const double C24820 = C24796 + C24797;
    const double C24819 = C24794 + C24795;
    const double C24818 = C24792 + C24793;
    const double C24817 = C24790 + C24791;
    const double C24816 = C24788 + C24789;
    const double C24815 = 2 * C24787;
    const double C24814 = C24786 / C23521;
    const double C24813 = C24785 / C23521;
    const double C24865 = C24783 + C24837;
    const double C24864 = C24836 + C24196;
    const double C24863 = 6 * C24835;
    const double C24862 = C24820 + C23678;
    const double C24861 = C24834 / C23506;
    const double C24860 = C24779 + C24833;
    const double C24859 = C24832 + C24017;
    const double C24858 = 6 * C24831;
    const double C24857 = C24818 + C24108;
    const double C24856 = C24830 / C23506;
    const double C24855 = 6 * C24829;
    const double C24854 = C24816 + C23923;
    const double C24853 = C24828 / C23506;
    const double C24852 = C24769 + C24827;
    const double C24851 = C24826 + C23701;
    const double C24850 = C24765 + C24825;
    const double C24849 = C24763 + C24824;
    const double C24848 = C24761 + C24823;
    const double C24847 = C24759 + C24822;
    const double C24846 = ae * C24821;
    const double C24845 = C24820 * C23511;
    const double C24844 = ae * C24819;
    const double C24843 = C24818 * C23788;
    const double C24842 = ae * C24817;
    const double C24841 = C24816 * C23728;
    const double C24840 = C24815 / C23506;
    const double C24839 = C24744 + C24814;
    const double C24838 = C24742 + C24813;
    const double C24881 = ae * C24865;
    const double C24880 = C24850 * C23788;
    const double C24879 = C24862 + C24863;
    const double C24878 = ae * C24860;
    const double C24877 = C24848 * C23728;
    const double C24876 = C24857 + C24858;
    const double C24875 = C24854 + C24855;
    const double C24874 = ae * C24852;
    const double C24873 = C24839 * C23511;
    const double C24872 = 6 * C24846;
    const double C24871 = C24845 / C23506;
    const double C24870 = 6 * C24844;
    const double C24869 = C24843 / C23506;
    const double C24868 = 6 * C24842;
    const double C24867 = C24841 / C23506;
    const double C24866 = C23817 - C24840;
    const double C24894 = 6 * C24881;
    const double C24893 = C24880 / C23506;
    const double C24892 = C24879 / C23521;
    const double C24891 = 6 * C24878;
    const double C24890 = C24877 / C23506;
    const double C24889 = C24876 / C23521;
    const double C24888 = C24875 / C23521;
    const double C24887 = 6 * C24874;
    const double C24886 = C24873 / C23506;
    const double C24885 = C23647 + C24872;
    const double C24884 = C24151 + C24870;
    const double C24883 = C23972 + C24868;
    const double C24882 = ae * C24866;
    const double C24904 = C24864 + C24894;
    const double C24903 = C24861 + C24892;
    const double C24902 = C24859 + C24891;
    const double C24901 = C24856 + C24889;
    const double C24900 = C24853 + C24888;
    const double C24899 = C24851 + C24887;
    const double C24898 = C24885 / C23521;
    const double C24897 = C24884 / C23521;
    const double C24896 = C24883 / C23521;
    const double C24895 = -2 * C24882;
    const double C24910 = C24904 / C23521;
    const double C24909 = C24902 / C23521;
    const double C24908 = C24899 / C23521;
    const double C24907 = C24871 + C24898;
    const double C24906 = C24869 + C24897;
    const double C24905 = C24867 + C24896;
    const double C24913 = C24893 + C24910;
    const double C24912 = C24890 + C24909;
    const double C24911 = C24886 + C24908;
    const double gx300200 = C23693 * C23594 * C24556 -
                            (((C24838 * C23511) / C23506 +
                              (3 * C24839 + C23713 +
                               6 * ae *
                                   ((C23687 * C23511) / C23506 +
                                    (3 * C23659 + 4 * ae * C23629) / C23521)) /
                                  C23521) *
                             std::pow(C24556, 2)) /
                                2.0 +
                            C23693 * C24556 * C23598;
    const double gx300020 = (C24556 * C23726 * C24691) / 2.0 +
                            C23629 * C23781 * C24556 + C23629 * C23726 * C23598;
    const double gx300002 = (C23786 * C24556 * C24691) / 2.0 +
                            C23629 * C23594 * C23786 + C23629 * C24556 * C23841;
    const double gx300110 = C23666 * C23767 * C24556 -
                            (C24556 * C23727 * C24838) / 2.0 +
                            C23666 * C23727 * C23598;
    const double gx300101 = C23666 * C23594 * C23787 -
                            (C23787 * C24556 * C24838) / 2.0 +
                            C23666 * C24556 * C23827;
    const double gx300011 = (C23787 * C23727 * C24691) / 2.0 +
                            C23629 * C23767 * C23787 + C23629 * C23727 * C23827;
    const double gx030200 = C23924 * C23951 * C24556 -
                            (C24556 * C23853 * C24907) / 2.0 +
                            C23924 * C23853 * C23598;
    const double gx030020 = (C24556 * C23955 * C24706) / 2.0 +
                            2 * C23507 * C24054 * C24556 +
                            2 * C23507 * C23955 * C23598;
    const double gx030002 = (C23786 * C23853 * C24706) / 2.0 +
                            2 * C23507 * C23951 * C23786 +
                            2 * C23507 * C23853 * C23841;
    const double gx030110 = C23899 * C24034 * C24556 -
                            (C24556 * C24670 * C24820) / 2.0 +
                            C23899 * C24670 * C23598;
    const double gx030101 = C23899 * C23951 * C23787 -
                            (C23787 * C23853 * C24820) / 2.0 +
                            C23899 * C23853 * C23827;
    const double gx030011 = (C23787 * C24670 * C24706) / 2.0 +
                            2 * C23507 * C24034 * C23787 +
                            2 * C23507 * C24670 * C23827;
    const double gx003200 = C23924 * C23594 * C24066 -
                            (C24066 * C24556 * C24907) / 2.0 +
                            C23924 * C24556 * C24128;
    const double gx003020 = (C24066 * C23726 * C24706) / 2.0 +
                            2 * C23507 * C23781 * C24066 +
                            2 * C23507 * C23726 * C24128;
    const double gx003002 = (C24134 * C24556 * C24706) / 2.0 +
                            2 * C23507 * C23594 * C24134 +
                            2 * C23507 * C24556 * C24233;
    const double gx003110 = C23899 * C23767 * C24066 -
                            (C24066 * C23727 * C24820) / 2.0 +
                            C23899 * C23727 * C24128;
    const double gx003101 = C23899 * C23594 * C24673 -
                            (C24673 * C24556 * C24820) / 2.0 +
                            C23899 * C24556 * C24213;
    const double gx003011 = (C24673 * C23727 * C24706) / 2.0 +
                            2 * C23507 * C23767 * C24673 +
                            2 * C23507 * C23727 * C24213;
    const double gx210200 = C24276 * C23917 * C24556 -
                            (C24556 * C23502 * C24911) / 2.0 +
                            C24276 * C23502 * C23598;
    const double gx210020 = (C24556 * C24291 * C24723) / 2.0 +
                            C23592 * C24334 * C24556 + C23592 * C24291 * C23598;
    const double gx210002 = (C23786 * C23502 * C24723) / 2.0 +
                            C23592 * C23917 * C23786 + C23592 * C23502 * C23841;
    const double gx210110 = C23631 * C24326 * C24556 -
                            (C24556 * C24676 * C24839) / 2.0 +
                            C23631 * C24676 * C23598;
    const double gx210101 = C23631 * C23917 * C23787 -
                            (C23787 * C23502 * C24839) / 2.0 +
                            C23631 * C23502 * C23827;
    const double gx210011 = (C23787 * C24676 * C24723) / 2.0 +
                            C23592 * C24326 * C23787 + C23592 * C24676 * C23827;
    const double gx201200 = C24276 * C23594 * C23504 -
                            (C23504 * C24556 * C24911) / 2.0 +
                            C24276 * C24556 * C24104;
    const double gx201020 = (C23504 * C23726 * C24723) / 2.0 +
                            C23592 * C23781 * C23504 + C23592 * C23726 * C24104;
    const double gx201002 = (C24350 * C24556 * C24723) / 2.0 +
                            C23592 * C23594 * C24350 + C23592 * C24556 * C24393;
    const double gx201110 = C23631 * C23767 * C23504 -
                            (C23504 * C23727 * C24839) / 2.0 +
                            C23631 * C23727 * C24104;
    const double gx201101 = C23631 * C23594 * C24677 -
                            (C24677 * C24556 * C24839) / 2.0 +
                            C23631 * C24556 * C24385;
    const double gx201011 = (C24677 * C23727 * C24723) / 2.0 +
                            C23592 * C23767 * C24677 + C23592 * C23727 * C24385;
    const double gx021200 = C23924 * C23943 * C23504 -
                            (C23504 * C24678 * C24907) / 2.0 +
                            C23924 * C24678 * C24104;
    const double gx021020 = (C23504 * C24405 * C24706) / 2.0 +
                            2 * C23507 * C24433 * C23504 +
                            2 * C23507 * C24405 * C24104;
    const double gx021002 = (C24350 * C24678 * C24706) / 2.0 +
                            2 * C23507 * C23943 * C24350 +
                            2 * C23507 * C24678 * C24393;
    const double gx021110 = (C23504 * C23899 * C24027) / C23506 -
                            (C23504 * C24671 * C24820) / 2.0 +
                            C23899 * C24671 * C24104;
    const double gx021101 = C23899 * C23943 * C24677 -
                            (C24677 * C24678 * C24820) / 2.0 +
                            C23899 * C24678 * C24385;
    const double gx021011 = (C24677 * C24671 * C24706) / 2.0 +
                            (C24677 * 2 * C23507 * C24027) / C23506 +
                            2 * C23507 * C24671 * C24385;
    const double gx120200 = C24466 * C23943 * C24556 -
                            (C24556 * C24678 * C24903) / 2.0 +
                            C24466 * C24678 * C23598;
    const double gx120020 = (C24556 * C24405 * C24738) / 2.0 +
                            C23557 * C24433 * C24556 + C23557 * C24405 * C23598;
    const double gx120002 = (C23786 * C24678 * C24738) / 2.0 +
                            C23557 * C23943 * C23786 + C23557 * C24678 * C23841;
    const double gx120110 = (C24556 * C24261 * C24027) / C23506 -
                            (C24556 * C24671 * C24804) / 2.0 +
                            C24261 * C24671 * C23598;
    const double gx120101 = C24261 * C23943 * C23787 -
                            (C23787 * C24678 * C24804) / 2.0 +
                            C24261 * C24678 * C23827;
    const double gx120011 = (C23787 * C24671 * C24738) / 2.0 +
                            (C23787 * C23557 * C24027) / C23506 +
                            C23557 * C24671 * C23827;
    const double gx102200 = C24466 * C23594 * C24679 -
                            (C24679 * C24556 * C24903) / 2.0 +
                            C24466 * C24556 * C24121;
    const double gx102020 = (C24679 * C23726 * C24738) / 2.0 +
                            C23557 * C23781 * C24679 + C23557 * C23726 * C24121;
    const double gx102002 = (C24490 * C24556 * C24738) / 2.0 +
                            C23557 * C23594 * C24490 + C23557 * C24556 * C24518;
    const double gx102110 = C24261 * C23767 * C24679 -
                            (C24679 * C23727 * C24804) / 2.0 +
                            C24261 * C23727 * C24121;
    const double gx102101 = C24261 * C23594 * C24674 -
                            (C24674 * C24556 * C24804) / 2.0 +
                            (C24261 * C24556 * C24206) / C23506;
    const double gx102011 = (C24674 * C23727 * C24738) / 2.0 +
                            C23557 * C23767 * C24674 +
                            (C23557 * C23727 * C24206) / C23506;
    const double gx012200 = C23924 * C23917 * C24679 -
                            (C24679 * C23502 * C24907) / 2.0 +
                            C23924 * C23502 * C24121;
    const double gx012020 = (C24679 * C24291 * C24706) / 2.0 +
                            2 * C23507 * C24334 * C24679 +
                            2 * C23507 * C24291 * C24121;
    const double gx012002 = (C24490 * C23502 * C24706) / 2.0 +
                            2 * C23507 * C23917 * C24490 +
                            2 * C23507 * C23502 * C24518;
    const double gx012110 = C23899 * C24326 * C24679 -
                            (C24679 * C24676 * C24820) / 2.0 +
                            C23899 * C24676 * C24121;
    const double gx012101 = C23899 * C23917 * C24674 -
                            (C24674 * C23502 * C24820) / 2.0 +
                            (C23899 * C23502 * C24206) / C23506;
    const double gx012011 = (C24674 * C24676 * C24706) / 2.0 +
                            2 * C23507 * C24326 * C24674 +
                            (2 * C23507 * C24676 * C24206) / C23506;
    const double gx111200 = C24466 * C23917 * C23504 -
                            (C23504 * C23502 * C24903) / 2.0 +
                            C24466 * C23502 * C24104;
    const double gx111020 = (C23504 * C24291 * C24738) / 2.0 +
                            C23557 * C24334 * C23504 + C23557 * C24291 * C24104;
    const double gx111002 = (C24350 * C23502 * C24738) / 2.0 +
                            C23557 * C23917 * C24350 + C23557 * C23502 * C24393;
    const double gx111110 = C24261 * C24326 * C23504 -
                            (C23504 * C24676 * C24804) / 2.0 +
                            C24261 * C24676 * C24104;
    const double gx111101 = C24261 * C23917 * C24677 -
                            (C24677 * C23502 * C24804) / 2.0 +
                            C24261 * C23502 * C24385;
    const double gx111011 = (C24677 * C24676 * C24738) / 2.0 +
                            C23557 * C24326 * C24677 + C23557 * C24676 * C24385;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gx210110 - std::sqrt(15. / 8.0) * gx030110);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(135. / 8.0) * gx210011 - std::sqrt(15. / 8.0) * gx030011);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gx030200 + std::sqrt(1.25 / 8.0) * gx030020 -
         std::sqrt(5.0 / 8.0) * gx030002 - std::sqrt(11.25 / 8.0) * gx210200 -
         std::sqrt(11.25 / 8.0) * gx210020 + std::sqrt(45. / 8.0) * gx210002);
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(135. / 8.0) * gx210101 - std::sqrt(15. / 8.0) * gx030101);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gx030020 - std::sqrt(3.75 / 8.0) * gx030200 +
         std::sqrt(33.75 / 8.0) * gx210200 - std::sqrt(33.75 / 8.0) * gx210020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gx111110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx111011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gx111002 -
              (std::sqrt(3.75) * gx111020 + std::sqrt(3.75) * gx111200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gx111101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gx111200 - std::sqrt(11.25) * gx111020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx012110 - (std::sqrt(9. / 8.0) * gx210110 +
                                           std::sqrt(9. / 8.0) * gx030110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx012011 - (std::sqrt(9. / 8.0) * gx210011 +
                                           std::sqrt(9. / 8.0) * gx030011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gx030200 + std::sqrt(0.75 / 8.0) * gx030020 -
         std::sqrt(3.0 / 8.0) * gx030002 + std::sqrt(0.75 / 8.0) * gx210200 +
         std::sqrt(0.75 / 8.0) * gx210020 - std::sqrt(3.0 / 8.0) * gx210002 -
         std::sqrt(1.5) * gx012200 - std::sqrt(1.5) * gx012020 +
         std::sqrt(6.0) * gx012002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx012101 - (std::sqrt(9. / 8.0) * gx210101 +
                                           std::sqrt(9. / 8.0) * gx030101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gx030020 - std::sqrt(2.25 / 8.0) * gx030200 -
         std::sqrt(2.25 / 8.0) * gx210200 + std::sqrt(2.25 / 8.0) * gx210020 +
         std::sqrt(4.5) * gx012200 - std::sqrt(4.5) * gx012020);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx003110 - std::sqrt(6.75) * gx201110 -
              std::sqrt(6.75) * gx021110);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx003011 - std::sqrt(6.75) * gx201011 -
              std::sqrt(6.75) * gx021011);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx003200 - 0.5 * gx003020 + gx003002 + 0.75 * gx201200 +
              0.75 * gx201020 - 1.5 * gx201002 + 0.75 * gx021200 +
              0.75 * gx021020 - 1.5 * gx021002);
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx003101 - std::sqrt(6.75) * gx201101 -
              std::sqrt(6.75) * gx021101);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx003200 - std::sqrt(0.75) * gx003020 -
              std::sqrt(1.6875) * gx201200 + std::sqrt(1.6875) * gx201020 -
              std::sqrt(1.6875) * gx021200 + std::sqrt(1.6875) * gx021020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx102110 - (std::sqrt(9. / 8.0) * gx120110 +
                                           std::sqrt(9. / 8.0) * gx300110));
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx102011 - (std::sqrt(9. / 8.0) * gx120011 +
                                           std::sqrt(9. / 8.0) * gx300011));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gx300200 + std::sqrt(0.75 / 8.0) * gx300020 -
         std::sqrt(3.0 / 8.0) * gx300002 + std::sqrt(0.75 / 8.0) * gx120200 +
         std::sqrt(0.75 / 8.0) * gx120020 - std::sqrt(3.0 / 8.0) * gx120002 -
         std::sqrt(1.5) * gx102200 - std::sqrt(1.5) * gx102020 +
         std::sqrt(6.0) * gx102002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx102101 - (std::sqrt(9. / 8.0) * gx120101 +
                                           std::sqrt(9. / 8.0) * gx300101));
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gx300020 - std::sqrt(2.25 / 8.0) * gx300200 -
         std::sqrt(2.25 / 8.0) * gx120200 + std::sqrt(2.25 / 8.0) * gx120020 +
         std::sqrt(4.5) * gx102200 - std::sqrt(4.5) * gx102020);
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(45. / 4.) * gx201110 - std::sqrt(45. / 4.) * gx021110);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(45. / 4.) * gx201011 - std::sqrt(45. / 4.) * gx021011);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201002 -
         (std::sqrt(3.75 / 4.) * gx201020 + std::sqrt(3.75 / 4.) * gx201200) +
         std::sqrt(3.75 / 4.) * gx021200 + std::sqrt(3.75 / 4.) * gx021020 -
         std::sqrt(15.0 / 4.) * gx021002);
    gx[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(45. / 4.) * gx201101 - std::sqrt(45. / 4.) * gx021101);
    gx[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(11.25 / 4.) * gx201200 - std::sqrt(11.25 / 4.) * gx201020 -
         std::sqrt(11.25 / 4.) * gx021200 + std::sqrt(11.25 / 4.) * gx021020);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 8.0) * gx300110 - std::sqrt(135. / 8.0) * gx120110);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15. / 8.0) * gx300011 - std::sqrt(135. / 8.0) * gx120011);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300002 -
         (std::sqrt(1.25 / 8.0) * gx300020 + std::sqrt(1.25 / 8.0) * gx300200) +
         std::sqrt(11.25 / 8.0) * gx120200 + std::sqrt(11.25 / 8.0) * gx120020 -
         std::sqrt(45.0 / 8.0) * gx120002);
    gx[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15. / 8.0) * gx300101 - std::sqrt(135. / 8.0) * gx120101);
    gx[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gx300200 - std::sqrt(3.75 / 8.0) * gx300020 -
         std::sqrt(33.75 / 8.0) * gx120200 + std::sqrt(33.75 / 8.0) * gx120020);
    const double gy300200 = C23722 * C23535 * C24556 +
                            (C24556 * C23503 * C24689) / 2.0 +
                            C23503 * C23535 * C23598;
    const double gy300020 = C23706 * C23773 * C24556 -
                            (C24556 * C23498 * C24905) / 2.0 +
                            C23498 * C23773 * C23598;
    const double gy300002 = C23706 * C23535 * C23786 +
                            (C23786 * C23498 * C24689) / 2.0 +
                            C23498 * C23535 * C23841;
    const double gy300110 = C23718 * C23761 * C24556 -
                            (C24556 * C23499 * C24816) / 2.0 +
                            C23499 * C23761 * C23598;
    const double gy300101 = C23718 * C23535 * C23787 +
                            (C23787 * C23499 * C24689) / 2.0 +
                            C23499 * C23535 * C23827;
    const double gy300011 = C23706 * C23761 * C23787 -
                            (C23787 * C23498 * C24816) / 2.0 +
                            C23498 * C23761 * C23827;
    const double gy030200 = C23945 * C23937 * C24556 +
                            (C24556 * C23855 * C24705) / 2.0 +
                            C23855 * C23937 * C23598;
    const double gy030020 = C23600 * C24048 * C24556 -
                            (C24556 * C23495 *
                             ((C24847 * C23728) / C23506 +
                              (3 * C24848 + C24049 +
                               6 * ae *
                                   ((C24039 * C23728) / C23506 +
                                    (3 * C24016 + 4 * ae * C23937) / C23521)) /
                                  C23521)) /
                                2.0 +
                            C23495 * C24048 * C23598;
    const double gy030002 = C23600 * C23937 * C23786 +
                            (C23786 * C23495 * C24705) / 2.0 +
                            C23495 * C23937 * C23841;
    const double gy030110 = C23920 * C24014 * C24556 -
                            (C24556 * C24655 * C24847) / 2.0 +
                            C24655 * C24014 * C23598;
    const double gy030101 = C23920 * C23937 * C23787 +
                            (C23787 * C24655 * C24705) / 2.0 +
                            C24655 * C23937 * C23827;
    const double gy030011 = C23600 * C24014 * C23787 -
                            (C23787 * C23495 * C24847) / 2.0 +
                            C23495 * C24014 * C23827;
    const double gy003200 = C23945 * C23535 * C24066 +
                            (C24066 * C23855 * C24689) / 2.0 +
                            C23855 * C23535 * C24128;
    const double gy003020 = C23600 * C23773 * C24066 -
                            (C24066 * C23495 * C24905) / 2.0 +
                            C23495 * C23773 * C24128;
    const double gy003002 = C23600 * C23535 * C24134 +
                            (C24134 * C23495 * C24689) / 2.0 +
                            C23495 * C23535 * C24233;
    const double gy003110 = C23920 * C23761 * C24066 -
                            (C24066 * C24655 * C24816) / 2.0 +
                            C24655 * C23761 * C24128;
    const double gy003101 = C23920 * C23535 * C24673 +
                            (C24673 * C24655 * C24689) / 2.0 +
                            C24655 * C23535 * C24213;
    const double gy003011 = C23600 * C23761 * C24673 -
                            (C24673 * C23495 * C24816) / 2.0 +
                            C23495 * C23761 * C24213;
    const double gy210200 = C24287 * C23762 * C24556 +
                            (C24556 * C24244 * C24722) / 2.0 +
                            C24244 * C23762 * C23598;
    const double gy210020 = C23681 * C24323 * C24556 -
                            (C24556 * C23497 * C24900) / 2.0 +
                            C23497 * C24323 * C23598;
    const double gy210002 = C23681 * C23762 * C23786 +
                            (C23786 * C23497 * C24722) / 2.0 +
                            C23497 * C23762 * C23841;
    const double gy210110 = (C24556 * C24312 * C23703) / C23506 -
                            (C24556 * C24668 * C24806) / 2.0 +
                            C24668 * C24312 * C23598;
    const double gy210101 = (C23787 * C23762 * C23703) / C23506 +
                            (C23787 * C24668 * C24722) / 2.0 +
                            C24668 * C23762 * C23827;
    const double gy210011 = C23681 * C24312 * C23787 -
                            (C23787 * C23497 * C24806) / 2.0 +
                            C23497 * C24312 * C23827;
    const double gy201200 = C24287 * C23535 * C23504 +
                            (C23504 * C24244 * C24689) / 2.0 +
                            C24244 * C23535 * C24104;
    const double gy201020 = C23681 * C23773 * C23504 -
                            (C23504 * C23497 * C24905) / 2.0 +
                            C23497 * C23773 * C24104;
    const double gy201002 = C23681 * C23535 * C24350 +
                            (C24350 * C23497 * C24689) / 2.0 +
                            C23497 * C23535 * C24393;
    const double gy201110 = (C23504 * C23761 * C23703) / C23506 -
                            (C23504 * C24668 * C24816) / 2.0 +
                            C24668 * C23761 * C24104;
    const double gy201101 = (C24677 * 2 * C23518 * C23703) / C23506 +
                            (C24677 * C24668 * C24689) / 2.0 +
                            C24668 * C23535 * C24385;
    const double gy201011 = C23681 * C23761 * C24677 -
                            (C24677 * C23497 * C24816) / 2.0 +
                            C23497 * C23761 * C24385;
    const double gy021200 = C23945 * C23914 * C23504 +
                            (C23504 * C23855 * C24733) / 2.0 +
                            C23855 * C23914 * C24104;
    const double gy021020 = C23600 * C24428 * C23504 -
                            (C23504 * C23495 * C24912) / 2.0 +
                            C23495 * C24428 * C24104;
    const double gy021002 = C23600 * C23914 * C24350 +
                            (C24350 * C23495 * C24733) / 2.0 +
                            C23495 * C23914 * C24393;
    const double gy021110 = C23920 * C24015 * C23504 -
                            (C23504 * C24655 * C24848) / 2.0 +
                            C24655 * C24015 * C24104;
    const double gy021101 = C23920 * C23914 * C24677 +
                            (C24677 * C24655 * C24733) / 2.0 +
                            C24655 * C23914 * C24385;
    const double gy021011 = C23600 * C24015 * C24677 -
                            (C24677 * C23495 * C24848) / 2.0 +
                            C23495 * C24015 * C24385;
    const double gy120200 = C24472 * C23914 * C24556 +
                            (C24556 * C24446 * C24733) / 2.0 +
                            C24446 * C23914 * C23598;
    const double gy120020 = C23637 * C24428 * C24556 -
                            (C24556 * C23496 * C24912) / 2.0 +
                            C23496 * C24428 * C23598;
    const double gy120002 = C23637 * C23914 * C23786 +
                            (C23786 * C23496 * C24733) / 2.0 +
                            C23496 * C23914 * C23841;
    const double gy120110 = C24277 * C24015 * C24556 -
                            (C24556 * C24675 * C24848) / 2.0 +
                            C24675 * C24015 * C23598;
    const double gy120101 = C24277 * C23914 * C23787 +
                            (C23787 * C24675 * C24733) / 2.0 +
                            C24675 * C23914 * C23827;
    const double gy120011 = C23637 * C24015 * C23787 -
                            (C23787 * C23496 * C24848) / 2.0 +
                            C23496 * C24015 * C23827;
    const double gy102200 = C24472 * C23535 * C24679 +
                            (C24679 * C24446 * C24689) / 2.0 +
                            C24446 * C23535 * C24121;
    const double gy102020 = C23637 * C23773 * C24679 -
                            (C24679 * C23496 * C24905) / 2.0 +
                            C23496 * C23773 * C24121;
    const double gy102002 = C23637 * C23535 * C24490 +
                            (C24490 * C23496 * C24689) / 2.0 +
                            C23496 * C23535 * C24518;
    const double gy102110 = C24277 * C23761 * C24679 -
                            (C24679 * C24675 * C24816) / 2.0 +
                            C24675 * C23761 * C24121;
    const double gy102101 = C24277 * C23535 * C24674 +
                            (C24674 * C24675 * C24689) / 2.0 +
                            (C24675 * C23535 * C24206) / C23506;
    const double gy102011 = C23637 * C23761 * C24674 -
                            (C24674 * C23496 * C24816) / 2.0 +
                            (C23496 * C23761 * C24206) / C23506;
    const double gy012200 = C23945 * C23762 * C24679 +
                            (C24679 * C23855 * C24722) / 2.0 +
                            C23855 * C23762 * C24121;
    const double gy012020 = C23600 * C24323 * C24679 -
                            (C24679 * C23495 * C24900) / 2.0 +
                            C23495 * C24323 * C24121;
    const double gy012002 = C23600 * C23762 * C24490 +
                            (C24490 * C23495 * C24722) / 2.0 +
                            C23495 * C23762 * C24518;
    const double gy012110 = C23920 * C24312 * C24679 -
                            (C24679 * C24655 * C24806) / 2.0 +
                            C24655 * C24312 * C24121;
    const double gy012101 = C23920 * C23762 * C24674 +
                            (C24674 * C24655 * C24722) / 2.0 +
                            (C24655 * C23762 * C24206) / C23506;
    const double gy012011 = C23600 * C24312 * C24674 -
                            (C24674 * C23495 * C24806) / 2.0 +
                            (C23495 * C24312 * C24206) / C23506;
    const double gy111200 = C24472 * C23762 * C23504 +
                            (C23504 * C24446 * C24722) / 2.0 +
                            C24446 * C23762 * C24104;
    const double gy111020 = C23637 * C24323 * C23504 -
                            (C23504 * C23496 * C24900) / 2.0 +
                            C23496 * C24323 * C24104;
    const double gy111002 = C23637 * C23762 * C24350 +
                            (C24350 * C23496 * C24722) / 2.0 +
                            C23496 * C23762 * C24393;
    const double gy111110 = C24277 * C24312 * C23504 -
                            (C23504 * C24675 * C24806) / 2.0 +
                            C24675 * C24312 * C24104;
    const double gy111101 = C24277 * C23762 * C24677 +
                            (C24677 * C24675 * C24722) / 2.0 +
                            C24675 * C23762 * C24385;
    const double gy111011 = C23637 * C24312 * C24677 -
                            (C24677 * C23496 * C24806) / 2.0 +
                            C23496 * C24312 * C24385;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gy210110 - std::sqrt(15. / 8.0) * gy030110);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(135. / 8.0) * gy210011 - std::sqrt(15. / 8.0) * gy030011);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gy030200 + std::sqrt(1.25 / 8.0) * gy030020 -
         std::sqrt(5.0 / 8.0) * gy030002 - std::sqrt(11.25 / 8.0) * gy210200 -
         std::sqrt(11.25 / 8.0) * gy210020 + std::sqrt(45. / 8.0) * gy210002);
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(135. / 8.0) * gy210101 - std::sqrt(15. / 8.0) * gy030101);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gy030020 - std::sqrt(3.75 / 8.0) * gy030200 +
         std::sqrt(33.75 / 8.0) * gy210200 - std::sqrt(33.75 / 8.0) * gy210020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gy111110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy111011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gy111002 -
              (std::sqrt(3.75) * gy111020 + std::sqrt(3.75) * gy111200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gy111101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gy111200 - std::sqrt(11.25) * gy111020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy012110 - (std::sqrt(9. / 8.0) * gy210110 +
                                           std::sqrt(9. / 8.0) * gy030110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy012011 - (std::sqrt(9. / 8.0) * gy210011 +
                                           std::sqrt(9. / 8.0) * gy030011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gy030200 + std::sqrt(0.75 / 8.0) * gy030020 -
         std::sqrt(3.0 / 8.0) * gy030002 + std::sqrt(0.75 / 8.0) * gy210200 +
         std::sqrt(0.75 / 8.0) * gy210020 - std::sqrt(3.0 / 8.0) * gy210002 -
         std::sqrt(1.5) * gy012200 - std::sqrt(1.5) * gy012020 +
         std::sqrt(6.0) * gy012002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy012101 - (std::sqrt(9. / 8.0) * gy210101 +
                                           std::sqrt(9. / 8.0) * gy030101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gy030020 - std::sqrt(2.25 / 8.0) * gy030200 -
         std::sqrt(2.25 / 8.0) * gy210200 + std::sqrt(2.25 / 8.0) * gy210020 +
         std::sqrt(4.5) * gy012200 - std::sqrt(4.5) * gy012020);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy003110 - std::sqrt(6.75) * gy201110 -
              std::sqrt(6.75) * gy021110);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy003011 - std::sqrt(6.75) * gy201011 -
              std::sqrt(6.75) * gy021011);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy003200 - 0.5 * gy003020 + gy003002 + 0.75 * gy201200 +
              0.75 * gy201020 - 1.5 * gy201002 + 0.75 * gy021200 +
              0.75 * gy021020 - 1.5 * gy021002);
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy003101 - std::sqrt(6.75) * gy201101 -
              std::sqrt(6.75) * gy021101);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy003200 - std::sqrt(0.75) * gy003020 -
              std::sqrt(1.6875) * gy201200 + std::sqrt(1.6875) * gy201020 -
              std::sqrt(1.6875) * gy021200 + std::sqrt(1.6875) * gy021020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy102110 - (std::sqrt(9. / 8.0) * gy120110 +
                                           std::sqrt(9. / 8.0) * gy300110));
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy102011 - (std::sqrt(9. / 8.0) * gy120011 +
                                           std::sqrt(9. / 8.0) * gy300011));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gy300200 + std::sqrt(0.75 / 8.0) * gy300020 -
         std::sqrt(3.0 / 8.0) * gy300002 + std::sqrt(0.75 / 8.0) * gy120200 +
         std::sqrt(0.75 / 8.0) * gy120020 - std::sqrt(3.0 / 8.0) * gy120002 -
         std::sqrt(1.5) * gy102200 - std::sqrt(1.5) * gy102020 +
         std::sqrt(6.0) * gy102002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy102101 - (std::sqrt(9. / 8.0) * gy120101 +
                                           std::sqrt(9. / 8.0) * gy300101));
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gy300020 - std::sqrt(2.25 / 8.0) * gy300200 -
         std::sqrt(2.25 / 8.0) * gy120200 + std::sqrt(2.25 / 8.0) * gy120020 +
         std::sqrt(4.5) * gy102200 - std::sqrt(4.5) * gy102020);
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(45. / 4.) * gy201110 - std::sqrt(45. / 4.) * gy021110);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(45. / 4.) * gy201011 - std::sqrt(45. / 4.) * gy021011);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201002 -
         (std::sqrt(3.75 / 4.) * gy201020 + std::sqrt(3.75 / 4.) * gy201200) +
         std::sqrt(3.75 / 4.) * gy021200 + std::sqrt(3.75 / 4.) * gy021020 -
         std::sqrt(15.0 / 4.) * gy021002);
    gy[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(45. / 4.) * gy201101 - std::sqrt(45. / 4.) * gy021101);
    gy[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(11.25 / 4.) * gy201200 - std::sqrt(11.25 / 4.) * gy201020 -
         std::sqrt(11.25 / 4.) * gy021200 + std::sqrt(11.25 / 4.) * gy021020);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 8.0) * gy300110 - std::sqrt(135. / 8.0) * gy120110);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15. / 8.0) * gy300011 - std::sqrt(135. / 8.0) * gy120011);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300002 -
         (std::sqrt(1.25 / 8.0) * gy300020 + std::sqrt(1.25 / 8.0) * gy300200) +
         std::sqrt(11.25 / 8.0) * gy120200 + std::sqrt(11.25 / 8.0) * gy120020 -
         std::sqrt(45.0 / 8.0) * gy120002);
    gy[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15. / 8.0) * gy300101 - std::sqrt(135. / 8.0) * gy120101);
    gy[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gy300200 - std::sqrt(3.75 / 8.0) * gy300020 -
         std::sqrt(33.75 / 8.0) * gy120200 + std::sqrt(33.75 / 8.0) * gy120020);
    const double gz300200 = C23722 * C24556 * C23536 +
                            C23503 * C23594 * C23536 +
                            (C23503 * C24556 * C24895) / 2.0;
    const double gz300020 = C23706 * C23726 * C23536 +
                            C23498 * C23781 * C23536 +
                            (C23498 * C23726 * C24895) / 2.0;
    const double gz300002 = C23706 * C24556 * C23833 +
                            C23498 * C23594 * C23833 -
                            (C23498 * C24556 * C24906) / 2.0;
    const double gz300110 = C23718 * C23727 * C23536 +
                            C23499 * C23767 * C23536 +
                            (C23499 * C23727 * C24700) / 2.0;
    const double gz300101 = C23718 * C24556 * C23821 +
                            C23499 * C23594 * C23821 -
                            (C23499 * C24556 * C24818) / 2.0;
    const double gz300011 = C23706 * C23727 * C23821 +
                            C23498 * C23767 * C23821 -
                            (C23498 * C23727 * C24818) / 2.0;
    const double gz030200 = C23945 * C23853 * C23536 +
                            C23855 * C23951 * C23536 +
                            (C23855 * C23853 * C24700) / 2.0;
    const double gz030020 = C23600 * C23955 * C23536 +
                            C23495 * C24054 * C23536 +
                            (C23495 * C23955 * C24700) / 2.0;
    const double gz030002 = C23600 * C23853 * C23833 +
                            C23495 * C23951 * C23833 -
                            (C23495 * C23853 * C24906) / 2.0;
    const double gz030110 = C23920 * C24670 * C23536 +
                            C24655 * C24034 * C23536 +
                            (C24655 * C24670 * C24700) / 2.0;
    const double gz030101 = C23920 * C23853 * C23821 +
                            C24655 * C23951 * C23821 -
                            (C24655 * C23853 * C24818) / 2.0;
    const double gz030011 = C23600 * C24670 * C23821 +
                            C23495 * C24034 * C23821 -
                            (C23495 * C24670 * C24818) / 2.0;
    const double gz003200 = C23945 * C24556 * C24117 +
                            C23855 * C23594 * C24117 +
                            (C23855 * C24556 * C24712) / 2.0;
    const double gz003020 = C23600 * C23726 * C24117 +
                            C23495 * C23781 * C24117 +
                            (C23495 * C23726 * C24712) / 2.0;
    const double gz003002 = C23600 * C24556 * C24227 +
                            C23495 * C23594 * C24227 -
                            (C23495 * C24556 *
                             ((C24849 * C23788) / C23506 +
                              (3 * C24850 + C24228 +
                               6 * ae *
                                   ((C24218 * C23788) / C23506 +
                                    (3 * C24195 + 4 * ae * C24117) / C23521)) /
                                  C23521)) /
                                2.0;
    const double gz003110 = C23920 * C23727 * C24117 +
                            C24655 * C23767 * C24117 +
                            (C24655 * C23727 * C24712) / 2.0;
    const double gz003101 = C23920 * C24556 * C24193 +
                            C24655 * C23594 * C24193 -
                            (C24655 * C24556 * C24849) / 2.0;
    const double gz003011 = C23600 * C23727 * C24193 +
                            C23495 * C23767 * C24193 -
                            (C23495 * C23727 * C24849) / 2.0;
    const double gz210200 = C24287 * C23502 * C23536 +
                            C24244 * C23917 * C23536 +
                            (C24244 * C23502 * C24700) / 2.0;
    const double gz210020 = C23681 * C24291 * C23536 +
                            C23497 * C24334 * C23536 +
                            (C23497 * C24291 * C24700) / 2.0;
    const double gz210002 = C23681 * C23502 * C23833 +
                            C23497 * C23917 * C23833 -
                            (C23497 * C23502 * C24906) / 2.0;
    const double gz210110 = (2 * C23519 * C24676 * C23703) / C23506 +
                            C24668 * C24326 * C23536 +
                            (C24668 * C24676 * C24700) / 2.0;
    const double gz210101 = (C23821 * C23502 * C23703) / C23506 +
                            C24668 * C23917 * C23821 -
                            (C24668 * C23502 * C24818) / 2.0;
    const double gz210011 = C23681 * C24676 * C23821 +
                            C23497 * C24326 * C23821 -
                            (C23497 * C24676 * C24818) / 2.0;
    const double gz201200 = C24287 * C24556 * C23822 +
                            C24244 * C23594 * C23822 +
                            (C24244 * C24556 * C24728) / 2.0;
    const double gz201020 = C23681 * C23726 * C23822 +
                            C23497 * C23781 * C23822 +
                            (C23497 * C23726 * C24728) / 2.0;
    const double gz201002 = C23681 * C24556 * C24382 +
                            C23497 * C23594 * C24382 -
                            (C23497 * C24556 * C24901) / 2.0;
    const double gz201110 = (C23822 * C23727 * C23703) / C23506 +
                            C24668 * C23767 * C23822 +
                            (C24668 * C23727 * C24728) / 2.0;
    const double gz201101 = (C24371 * C24556 * C23703) / C23506 +
                            C24668 * C23594 * C24371 -
                            (C24668 * C24556 * C24808) / 2.0;
    const double gz201011 = C23681 * C23727 * C24371 +
                            C23497 * C23767 * C24371 -
                            (C23497 * C23727 * C24808) / 2.0;
    const double gz021200 = C23945 * C24678 * C23822 +
                            C23855 * C23943 * C23822 +
                            (C23855 * C24678 * C24728) / 2.0;
    const double gz021020 = C23600 * C24405 * C23822 +
                            C23495 * C24433 * C23822 +
                            (C23495 * C24405 * C24728) / 2.0;
    const double gz021002 = C23600 * C24678 * C24382 +
                            C23495 * C23943 * C24382 -
                            (C23495 * C24678 * C24901) / 2.0;
    const double gz021110 = C23920 * C24671 * C23822 +
                            (C23822 * C24655 * C24027) / C23506 +
                            (C24655 * C24671 * C24728) / 2.0;
    const double gz021101 = C23920 * C24678 * C24371 +
                            C24655 * C23943 * C24371 -
                            (C24655 * C24678 * C24808) / 2.0;
    const double gz021011 = C23600 * C24671 * C24371 +
                            (C24371 * C23495 * C24027) / C23506 -
                            (C23495 * C24671 * C24808) / 2.0;
    const double gz120200 = C24472 * C24678 * C23536 +
                            C24446 * C23943 * C23536 +
                            (C24446 * C24678 * C24700) / 2.0;
    const double gz120020 = C23637 * C24405 * C23536 +
                            C23496 * C24433 * C23536 +
                            (C23496 * C24405 * C24700) / 2.0;
    const double gz120002 = C23637 * C24678 * C23833 +
                            C23496 * C23943 * C23833 -
                            (C23496 * C24678 * C24906) / 2.0;
    const double gz120110 = C24277 * C24671 * C23536 +
                            (2 * C23519 * C24675 * C24027) / C23506 +
                            (C24675 * C24671 * C24700) / 2.0;
    const double gz120101 = C24277 * C24678 * C23821 +
                            C24675 * C23943 * C23821 -
                            (C24675 * C24678 * C24818) / 2.0;
    const double gz120011 = C23637 * C24671 * C23821 +
                            (C23821 * C23496 * C24027) / C23506 -
                            (C23496 * C24671 * C24818) / 2.0;
    const double gz102200 = C24472 * C24556 * C24102 +
                            C24446 * C23594 * C24102 +
                            (C24446 * C24556 * C24739) / 2.0;
    const double gz102020 = C23637 * C23726 * C24102 +
                            C23496 * C23781 * C24102 +
                            (C23496 * C23726 * C24739) / 2.0;
    const double gz102002 = C23637 * C24556 * C24513 +
                            C23496 * C23594 * C24513 -
                            (C23496 * C24556 * C24913) / 2.0;
    const double gz102110 = C24277 * C23727 * C24102 +
                            C24675 * C23767 * C24102 +
                            (C24675 * C23727 * C24739) / 2.0;
    const double gz102101 = C24277 * C24556 * C24194 +
                            C24675 * C23594 * C24194 -
                            (C24675 * C24556 * C24850) / 2.0;
    const double gz102011 = C23637 * C23727 * C24194 +
                            C23496 * C23767 * C24194 -
                            (C23496 * C23727 * C24850) / 2.0;
    const double gz012200 = C23945 * C23502 * C24102 +
                            C23855 * C23917 * C24102 +
                            (C23855 * C23502 * C24739) / 2.0;
    const double gz012020 = C23600 * C24291 * C24102 +
                            C23495 * C24334 * C24102 +
                            (C23495 * C24291 * C24739) / 2.0;
    const double gz012002 = C23600 * C23502 * C24513 +
                            C23495 * C23917 * C24513 -
                            (C23495 * C23502 * C24913) / 2.0;
    const double gz012110 = C23920 * C24676 * C24102 +
                            C24655 * C24326 * C24102 +
                            (C24655 * C24676 * C24739) / 2.0;
    const double gz012101 = C23920 * C23502 * C24194 +
                            C24655 * C23917 * C24194 -
                            (C24655 * C23502 * C24850) / 2.0;
    const double gz012011 = C23600 * C24676 * C24194 +
                            C23495 * C24326 * C24194 -
                            (C23495 * C24676 * C24850) / 2.0;
    const double gz111200 = C24472 * C23502 * C23822 +
                            C24446 * C23917 * C23822 +
                            (C24446 * C23502 * C24728) / 2.0;
    const double gz111020 = C23637 * C24291 * C23822 +
                            C23496 * C24334 * C23822 +
                            (C23496 * C24291 * C24728) / 2.0;
    const double gz111002 = C23637 * C23502 * C24382 +
                            C23496 * C23917 * C24382 -
                            (C23496 * C23502 * C24901) / 2.0;
    const double gz111110 = C24277 * C24676 * C23822 +
                            C24675 * C24326 * C23822 +
                            (C24675 * C24676 * C24728) / 2.0;
    const double gz111101 = C24277 * C23502 * C24371 +
                            C24675 * C23917 * C24371 -
                            (C24675 * C23502 * C24808) / 2.0;
    const double gz111011 = C23637 * C24676 * C24371 +
                            C23496 * C24326 * C24371 -
                            (C23496 * C24676 * C24808) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gz210110 - std::sqrt(15. / 8.0) * gz030110);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(135. / 8.0) * gz210011 - std::sqrt(15. / 8.0) * gz030011);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gz030200 + std::sqrt(1.25 / 8.0) * gz030020 -
         std::sqrt(5.0 / 8.0) * gz030002 - std::sqrt(11.25 / 8.0) * gz210200 -
         std::sqrt(11.25 / 8.0) * gz210020 + std::sqrt(45. / 8.0) * gz210002);
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(135. / 8.0) * gz210101 - std::sqrt(15. / 8.0) * gz030101);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gz030020 - std::sqrt(3.75 / 8.0) * gz030200 +
         std::sqrt(33.75 / 8.0) * gz210200 - std::sqrt(33.75 / 8.0) * gz210020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gz111110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz111011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gz111002 -
              (std::sqrt(3.75) * gz111020 + std::sqrt(3.75) * gz111200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gz111101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gz111200 - std::sqrt(11.25) * gz111020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz012110 - (std::sqrt(9. / 8.0) * gz210110 +
                                           std::sqrt(9. / 8.0) * gz030110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz012011 - (std::sqrt(9. / 8.0) * gz210011 +
                                           std::sqrt(9. / 8.0) * gz030011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gz030200 + std::sqrt(0.75 / 8.0) * gz030020 -
         std::sqrt(3.0 / 8.0) * gz030002 + std::sqrt(0.75 / 8.0) * gz210200 +
         std::sqrt(0.75 / 8.0) * gz210020 - std::sqrt(3.0 / 8.0) * gz210002 -
         std::sqrt(1.5) * gz012200 - std::sqrt(1.5) * gz012020 +
         std::sqrt(6.0) * gz012002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz012101 - (std::sqrt(9. / 8.0) * gz210101 +
                                           std::sqrt(9. / 8.0) * gz030101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gz030020 - std::sqrt(2.25 / 8.0) * gz030200 -
         std::sqrt(2.25 / 8.0) * gz210200 + std::sqrt(2.25 / 8.0) * gz210020 +
         std::sqrt(4.5) * gz012200 - std::sqrt(4.5) * gz012020);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz003110 - std::sqrt(6.75) * gz201110 -
              std::sqrt(6.75) * gz021110);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz003011 - std::sqrt(6.75) * gz201011 -
              std::sqrt(6.75) * gz021011);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz003200 - 0.5 * gz003020 + gz003002 + 0.75 * gz201200 +
              0.75 * gz201020 - 1.5 * gz201002 + 0.75 * gz021200 +
              0.75 * gz021020 - 1.5 * gz021002);
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz003101 - std::sqrt(6.75) * gz201101 -
              std::sqrt(6.75) * gz021101);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz003200 - std::sqrt(0.75) * gz003020 -
              std::sqrt(1.6875) * gz201200 + std::sqrt(1.6875) * gz201020 -
              std::sqrt(1.6875) * gz021200 + std::sqrt(1.6875) * gz021020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz102110 - (std::sqrt(9. / 8.0) * gz120110 +
                                           std::sqrt(9. / 8.0) * gz300110));
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz102011 - (std::sqrt(9. / 8.0) * gz120011 +
                                           std::sqrt(9. / 8.0) * gz300011));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gz300200 + std::sqrt(0.75 / 8.0) * gz300020 -
         std::sqrt(3.0 / 8.0) * gz300002 + std::sqrt(0.75 / 8.0) * gz120200 +
         std::sqrt(0.75 / 8.0) * gz120020 - std::sqrt(3.0 / 8.0) * gz120002 -
         std::sqrt(1.5) * gz102200 - std::sqrt(1.5) * gz102020 +
         std::sqrt(6.0) * gz102002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz102101 - (std::sqrt(9. / 8.0) * gz120101 +
                                           std::sqrt(9. / 8.0) * gz300101));
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(2.25 / 8.0) * gz300020 - std::sqrt(2.25 / 8.0) * gz300200 -
         std::sqrt(2.25 / 8.0) * gz120200 + std::sqrt(2.25 / 8.0) * gz120020 +
         std::sqrt(4.5) * gz102200 - std::sqrt(4.5) * gz102020);
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(45. / 4.) * gz201110 - std::sqrt(45. / 4.) * gz021110);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(45. / 4.) * gz201011 - std::sqrt(45. / 4.) * gz021011);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201002 -
         (std::sqrt(3.75 / 4.) * gz201020 + std::sqrt(3.75 / 4.) * gz201200) +
         std::sqrt(3.75 / 4.) * gz021200 + std::sqrt(3.75 / 4.) * gz021020 -
         std::sqrt(15.0 / 4.) * gz021002);
    gz[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(45. / 4.) * gz201101 - std::sqrt(45. / 4.) * gz021101);
    gz[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(11.25 / 4.) * gz201200 - std::sqrt(11.25 / 4.) * gz201020 -
         std::sqrt(11.25 / 4.) * gz021200 + std::sqrt(11.25 / 4.) * gz021020);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 8.0) * gz300110 - std::sqrt(135. / 8.0) * gz120110);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15. / 8.0) * gz300011 - std::sqrt(135. / 8.0) * gz120011);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300002 -
         (std::sqrt(1.25 / 8.0) * gz300020 + std::sqrt(1.25 / 8.0) * gz300200) +
         std::sqrt(11.25 / 8.0) * gz120200 + std::sqrt(11.25 / 8.0) * gz120020 -
         std::sqrt(45.0 / 8.0) * gz120002);
    gz[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15. / 8.0) * gz300101 - std::sqrt(135. / 8.0) * gz120101);
    gz[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gz300200 - std::sqrt(3.75 / 8.0) * gz300020 -
         std::sqrt(33.75 / 8.0) * gz120200 + std::sqrt(33.75 / 8.0) * gz120020);
}
