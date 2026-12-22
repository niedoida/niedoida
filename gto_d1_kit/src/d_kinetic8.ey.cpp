/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_20(double ae,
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
    const double C6740 = ae + be;
    const double C6743 = Pi / C6740;
    const double C6744 = std::sqrt(C6743);
    const double C6755 = be * zAB;
    const double C6754 = 2. * C6740;
    const double C6753 = std::pow(C6740, 2);
    const double C6752 = be * yAB;
    const double C6751 = be * xAB;
    const double C6750 = Pi / C6740;
    const double C6749 = ae + be;
    const double C6758 = C6744 / C6754;
    const double C6757 = std::sqrt(C6750);
    const double C6756 = Pi / C6749;
    const double C6759 = std::sqrt(C6756);
    const double C6537 = -(C6757 * C6751) / C6740;
    const double C6538 = -(C6757 * C6752) / C6740;
    const double C6539 = (C6744 * std::pow(C6751, 2)) / C6753 + C6758;
    const double C6540 = -(C6744 * C6755) / C6740;
    const double C6629 = (C6744 * std::pow(C6752, 2)) / C6753 + C6758;
    const double C6680 = (C6744 * std::pow(C6755, 2)) / C6753 + C6758;
    const double C6550 = ae * C6540;
    const double C6549 = ae * C6538;
    const double C6548 = be * zAB;
    const double C6547 = be * yAB;
    const double C6546 = std::pow(ae, 2);
    const double C6545 = be * C6537;
    const double C6544 = be * xAB;
    const double C6543 = ae * C6537;
    const double C6542 = ae + be;
    const double C6541 = be * C6759;
    const double C6563 = 2 * C6550;
    const double C6562 = 2 * C6549;
    const double C6561 = std::pow(C6544, 2);
    const double C6560 = std::pow(C6542, 2);
    const double C6559 = C6544 / C6542;
    const double C6558 = C6548 / C6542;
    const double C6557 = Pi / C6542;
    const double C6556 = C6547 / C6542;
    const double C6555 = 2 * C6545;
    const double C6554 = 2 * C6543;
    const double C6553 = C6543 * C6544;
    const double C6552 = 2. * C6542;
    const double C6551 = 2 * C6541;
    const double C6572 = std::pow(C6559, 2);
    const double C6571 = std::pow(C6558, 2);
    const double C6570 = std::sqrt(C6557);
    const double C6569 = 1 / C6552;
    const double C6568 = std::pow(C6556, 2);
    const double C6567 = C6554 - C6555;
    const double C6566 = be * C6554;
    const double C6565 = 2 * C6553;
    const double C6564 = -C6551;
    const double C6582 = C6570 / C6552;
    const double C6581 = C6570 * C6561;
    const double C6580 = C6570 * C6544;
    const double C6579 = C6572 + C6569;
    const double C6578 = C6571 + C6569;
    const double C6577 = C6568 + C6569;
    const double C6576 = C6567 / C6552;
    const double C6575 = 4 * C6566;
    const double C6574 = C6565 / C6542;
    const double C6573 = C6564 / C6552;
    const double C6589 = C6581 / C6560;
    const double C6588 = ae * C6580;
    const double C6587 = C6546 * C6579;
    const double C6586 = C6546 * C6578;
    const double C6585 = C6546 * C6577;
    const double C6584 = -C6575;
    const double C6583 = C6573 - C6574;
    const double C6597 = C6589 + C6582;
    const double C6596 = -2 * C6588;
    const double C6595 = 2 * C6587;
    const double C6594 = 2 * C6586;
    const double C6593 = 2 * C6585;
    const double C6592 = C6583 * C6544;
    const double C6591 = C6584 / C6552;
    const double C6590 = ae * C6583;
    const double C6604 = ae * C6597;
    const double C6603 = be * C6596;
    const double C6602 = ae - C6595;
    const double C6601 = ae - C6594;
    const double C6600 = ae - C6593;
    const double C6599 = C6592 / C6542;
    const double C6598 = C6590 * C6544;
    const double C6611 = 2 * C6604;
    const double C6610 = C6603 / C6560;
    const double C6609 = C6602 * C6570;
    const double C6608 = C6601 * C6570;
    const double C6607 = C6600 * C6570;
    const double C6606 = C6576 - C6599;
    const double C6605 = 2 * C6598;
    const double C6615 = C6611 - C6570;
    const double C6614 = C6609 * C6544;
    const double C6613 = C6609 / C6552;
    const double C6612 = C6605 / C6542;
    const double C6618 = C6615 * be;
    const double C6617 = C6614 / C6542;
    const double C6616 = C6591 - C6612;
    const double C6621 = C6618 / C6542;
    const double C6620 = C6610 - C6617;
    const double C6619 = ae * C6616;
    const double C6622 = C6620 * C6544;
    const double C6623 = C6622 / C6542;
    const double C6624 = C6613 - C6623;
    const double C6625 = C6624 + C6621;
    const double C6637 = be * C6562;
    const double C6636 = C6549 * C6547;
    const double C6635 = be * C6759;
    const double C6634 = be * C6538;
    const double C6633 = std::pow(C6547, 2);
    const double C6632 = C6607 * C6547;
    const double C6631 = C6570 * C6547;
    const double C6630 = C6607 / C6552;
    const double C6644 = 4 * C6637;
    const double C6643 = 2 * C6636;
    const double C6642 = 2 * C6635;
    const double C6641 = 2 * C6634;
    const double C6640 = C6570 * C6633;
    const double C6639 = C6632 / C6542;
    const double C6638 = ae * C6631;
    const double C6650 = -C6644;
    const double C6649 = C6643 / C6542;
    const double C6648 = -C6642;
    const double C6647 = C6562 - C6641;
    const double C6646 = C6640 / C6560;
    const double C6645 = -2 * C6638;
    const double C6655 = C6650 / C6552;
    const double C6654 = C6648 / C6552;
    const double C6653 = C6647 / C6552;
    const double C6652 = C6646 + C6582;
    const double C6651 = be * C6645;
    const double C6658 = C6654 - C6649;
    const double C6657 = ae * C6652;
    const double C6656 = C6651 / C6560;
    const double C6662 = ae * C6658;
    const double C6661 = C6658 * C6547;
    const double C6660 = 2 * C6657;
    const double C6659 = C6656 - C6639;
    const double C6666 = C6662 * C6547;
    const double C6665 = C6661 / C6542;
    const double C6664 = C6660 - C6570;
    const double C6663 = C6659 * C6547;
    const double C6670 = 2 * C6666;
    const double C6669 = C6653 - C6665;
    const double C6668 = C6664 * be;
    const double C6667 = C6663 / C6542;
    const double C6673 = C6670 / C6542;
    const double C6672 = C6668 / C6542;
    const double C6671 = C6630 - C6667;
    const double C6675 = C6655 - C6673;
    const double C6674 = C6671 + C6672;
    const double C6676 = ae * C6675;
    const double C6688 = be * C6563;
    const double C6687 = C6550 * C6548;
    const double C6686 = be * C6759;
    const double C6685 = be * C6540;
    const double C6684 = std::pow(C6548, 2);
    const double C6683 = C6608 * C6548;
    const double C6682 = C6570 * C6548;
    const double C6681 = C6608 / C6552;
    const double C6695 = 4 * C6688;
    const double C6694 = 2 * C6687;
    const double C6693 = 2 * C6686;
    const double C6692 = 2 * C6685;
    const double C6691 = C6570 * C6684;
    const double C6690 = C6683 / C6542;
    const double C6689 = ae * C6682;
    const double C6701 = -C6695;
    const double C6700 = C6694 / C6542;
    const double C6699 = -C6693;
    const double C6698 = C6563 - C6692;
    const double C6697 = C6691 / C6560;
    const double C6696 = -2 * C6689;
    const double C6706 = C6701 / C6552;
    const double C6705 = C6699 / C6552;
    const double C6704 = C6698 / C6552;
    const double C6703 = C6697 + C6582;
    const double C6702 = be * C6696;
    const double C6709 = C6705 - C6700;
    const double C6708 = ae * C6703;
    const double C6707 = C6702 / C6560;
    const double C6713 = ae * C6709;
    const double C6712 = C6709 * C6548;
    const double C6711 = 2 * C6708;
    const double C6710 = C6707 - C6690;
    const double C6717 = C6713 * C6548;
    const double C6716 = C6712 / C6542;
    const double C6715 = C6711 - C6570;
    const double C6714 = C6710 * C6548;
    const double C6721 = 2 * C6717;
    const double C6720 = C6704 - C6716;
    const double C6719 = C6715 * be;
    const double C6718 = C6714 / C6542;
    const double C6724 = C6721 / C6542;
    const double C6723 = C6719 / C6542;
    const double C6722 = C6681 - C6718;
    const double C6726 = C6706 - C6724;
    const double C6725 = C6722 + C6723;
    const double C6727 = ae * C6726;
    const double C6772 = C6727 * C6548;
    const double C6771 = 2 * C6713;
    const double C6770 = -2 * C6676;
    const double C6769 = C6676 * C6547;
    const double C6768 = 2 * C6662;
    const double C6767 = -2 * C6619;
    const double C6766 = C6573 - C6700;
    const double C6765 = C6619 * C6544;
    const double C6764 = 2 * C6590;
    const double C6779 = 2 * C6772;
    const double C6778 = be * C6771;
    const double C6777 = 2 * C6769;
    const double C6776 = be * C6768;
    const double C6775 = ae * C6766;
    const double C6774 = 2 * C6765;
    const double C6773 = be * C6764;
    const double C6786 = C6779 / C6542;
    const double C6785 = 6 * C6778;
    const double C6784 = C6777 / C6542;
    const double C6783 = 6 * C6776;
    const double C6782 = C6775 * C6548;
    const double C6781 = C6774 / C6542;
    const double C6780 = 6 * C6773;
    const double C6790 = -C6785;
    const double C6789 = -C6783;
    const double C6788 = 2 * C6782;
    const double C6787 = -C6780;
    const double C6794 = C6790 / C6552;
    const double C6793 = C6789 / C6552;
    const double C6792 = C6788 / C6542;
    const double C6791 = C6787 / C6552;
    const double C6798 = C6786 - C6794;
    const double C6797 = C6784 - C6793;
    const double C6796 = C6781 - C6791;
    const double C6795 = C6706 - C6792;
    const double C6799 = ae * C6795;
    const double C6800 = -2 * C6799;
    const double gx200000 = ((((C6791 - C6781) * C6544) / C6542 -
                              (2 * C6619 - 6 * be * C6616) / C6552) *
                             std::pow(C6759, 2)) /
                                2.0 +
                            C6606 * C6607 * C6759 + C6606 * C6759 * C6608;
    const double gx020000 = (C6759 * C6629 * C6767) / 2.0 +
                            2 * C6543 * C6674 * C6759 +
                            2 * C6543 * C6629 * C6608;
    const double gx002000 = (C6680 * C6759 * C6767) / 2.0 +
                            2 * C6543 * C6607 * C6680 +
                            2 * C6543 * C6759 * C6725;
    const double gx110000 = (C6759 * C6538 * C6796) / 2.0 +
                            C6583 * C6659 * C6759 + C6583 * C6538 * C6608;
    const double gx101000 = (C6540 * C6759 * C6796) / 2.0 +
                            C6583 * C6607 * C6540 + C6583 * C6759 * C6710;
    const double gx011000 = (C6540 * C6538 * C6767) / 2.0 +
                            2 * C6543 * C6659 * C6540 +
                            2 * C6543 * C6538 * C6710;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gx200000 - 0.5 * gx020000 + gx002000);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000);
    const double gy200000 =
        C6625 * C6562 * C6759 +
        (C6759 * C6539 * -2 * ae *
         (C6655 - (2 * ae * (C6573 - C6649) * C6547) / C6542)) /
            2.0 +
        C6539 * C6562 * C6608;
    const double gy020000 = C6609 * C6669 * C6759 +
                            ((((C6793 - C6784) * C6547) / C6542 -
                              (2 * C6676 - 6 * be * C6675) / C6552) *
                             std::pow(C6759, 2)) /
                                2.0 +
                            C6759 * C6669 * C6608;
    const double gy002000 = C6609 * C6562 * C6680 +
                            (C6680 * C6759 * C6770) / 2.0 +
                            C6759 * C6562 * C6725;
    const double gy110000 = C6620 * C6658 * C6759 +
                            (C6759 * C6537 * C6797) / 2.0 +
                            C6537 * C6658 * C6608;
    const double gy101000 = C6620 * C6562 * C6540 +
                            (C6540 * C6537 * C6770) / 2.0 +
                            C6537 * C6562 * C6710;
    const double gy011000 = C6609 * C6658 * C6540 +
                            (C6540 * C6759 * C6797) / 2.0 +
                            C6759 * C6658 * C6710;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gy200000 - 0.5 * gy020000 + gy002000);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000);
    const double gz200000 = C6625 * C6759 * C6563 + C6539 * C6607 * C6563 +
                            (C6539 * C6759 * C6800) / 2.0;
    const double gz020000 = C6609 * C6629 * C6563 + C6759 * C6674 * C6563 +
                            (C6759 * C6629 * C6800) / 2.0;
    const double gz002000 =
        C6609 * C6759 * C6720 + C6759 * C6607 * C6720 +
        (std::pow(C6759, 2) * (((C6794 - C6786) * C6548) / C6542 -
                               (2 * C6727 - 6 * be * C6726) / C6552)) /
            2.0;
    const double gz110000 = C6620 * C6538 * C6563 + C6537 * C6659 * C6563 +
                            (C6537 * C6538 * -2 * C6727) / 2.0;
    const double gz101000 = C6620 * C6759 * C6709 + C6537 * C6607 * C6709 +
                            (C6537 * C6759 * C6798) / 2.0;
    const double gz011000 = C6609 * C6538 * C6709 + C6759 * C6659 * C6709 +
                            (C6759 * C6538 * C6798) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gz200000 - 0.5 * gz020000 + gz002000);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000);
}
