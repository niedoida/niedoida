/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2110_4(const double ae,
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
    const double cnst1 = 1 / q;
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C3844 = be * xAB;
    const double C3851 = be * zAB;
    const double C3987 = p * q;
    const double C3988 = p + q;
    const double cnst3 = 1 / (C3987 * (std::sqrt(C3988)));
    const double C6477 = bs[0];
    const double C6478 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C6478 * cnst1) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double C6482 = std::pow(Pi, 2.5);
    const double yAB = yA - yB;
    const double cnst16 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double cnst17 = 2 * ((C6482 * kab) * kcd);
    const double C6629 = (cnst17 * C6477) * cnst3;
    const double C6473 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst1);
    const double cnst27 = 1 / C3988;
    const double C6479 = bs[1];
    const double C4035 = (cnst17 * C6479) * cnst3;
    const double C6904 = (C4035 * q) * cnst27;
    const double C6679 = -(((C6629 * C3851) * cnst2) + (C6473 * C6904));
    const double C6467 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst1);
    const double C6484 = bs[2];
    const double C4478 = (cnst17 * C6484) * cnst3;
    const double C6907 = (C4478 * q) * cnst27;
    const double C4146 = -(((C4035 * C3851) * cnst2) + (C6473 * C6907));
    const double cnst45 = (C4146 * q) * cnst27;
    const double cnst49 =
        ((-(((C6679 * C3844) * cnst2) + (C6467 * cnst45))) * de) * cnst1;
    const double C3847 = be * yAB;
    const double C3874 = C3847 + (de * yCD);
    const double C6519 = 4 * C6482;
    const double C6553 = kcd * (kab * C6478);
    const double C6575 = C6477 * C6553;
    const double cnst52 = 1 / (q * C3988);
    const double C6471 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst1);
    const double C6464 = C3987 * de;
    const double C6554 = kcd * (kab * C6464);
    const double C6576 = C6479 * C6554;
    const double C4833 =
        ((((yCD * C6575) * cnst1) + ((C6471 * C6576) * cnst52)) * C6519) *
        cnst3;
    const double cnst65 = 1 / (C3988 * p);
    const double C6577 = C6479 * C6553;
    const double C6578 = C6484 * C6554;
    const double C4834 =
        ((((yCD * C6577) * cnst1) + ((C6471 * C6578) * cnst52)) * C6519) *
        cnst3;
    const double C6527 = (C4834 * C3987) * cnst65;
    const double C2878 = -(((C4833 * C3851) * cnst2) + (C6473 * C6527));
    const double C6579 = C6484 * C6553;
    const double C6485 = bs[3];
    const double C6580 = C6485 * C6554;
    const double C5307 =
        ((((yCD * C6579) * cnst1) + ((C6471 * C6580) * cnst52)) * C6519) *
        cnst3;
    const double C6530 = (C5307 * C3987) * cnst65;
    const double C4986 = -(((C4834 * C3851) * cnst2) + (C6473 * C6530));
    const double cnst87 = (C4986 * C3987) * cnst65;
    const double C2580 = -(((C2878 * C3844) * cnst2) + (C6467 * cnst87));
    const double C3903 = C2580 * cnst1;
    const double C6500 = C6467 * C3987;
    const double C6582 = C6485 * C6553;
    const double C6487 = bs[4];
    const double C6583 = C6487 * C6554;
    const double C5518 =
        ((((yCD * C6582) * cnst1) + ((C6471 * C6583) * cnst52)) * C6519) *
        cnst3;
    const double C6532 = (C5518 * C3987) * cnst65;
    const double C5417 = -(((C5307 * C3851) * cnst2) + (C6473 * C6532));
    const double cnst103 = (C5417 * C3987) * cnst65;
    const double cnst105 = 1 / (C3988 * C3987);
    const double C4683 = (cnst17 * C6485) * cnst3;
    const double C6910 = (C4683 * q) * cnst27;
    const double C5493 = -(((C4478 * C3851) * cnst2) + (C6473 * C6910));
    const double C6565 = (C5493 * C6464) * cnst105;
    const double cnst115 =
        (((C6565 - ((C4986 * C3847) * cnst2)) - (C6471 * cnst103)) * C6500) *
        cnst65;
    const double C6544 = (C4146 * C6464) * cnst105;
    const double C2773 = (C6544 - ((C2878 * C3847) * cnst2)) - (C6471 * cnst87);
    const double C3008 = -(((C2773 * C3844) * cnst2) + cnst115);
    const double C3921 = C3008 * p;
    const double C1154 = (cnst49 - (C3874 * C3903)) - (C3921 * cnst1);
    const double cnst125 = 1 / (2 * p);
    const double C6915 = (C6629 - C6904) * cnst125;
    const double C2102 = C6915 - (((C6679 * C3851) * cnst2) + (C6473 * cnst45));
    const double C6903 = C6467 * q;
    const double C6916 = (C4035 - C6907) * cnst125;
    const double cnst135 = (C5493 * q) * cnst27;
    const double C4326 =
        C6916 - (((C4146 * C3851) * cnst2) + (C6473 * cnst135));
    const double cnst142 =
        ((-(((C2102 * C3844) * cnst2) + ((C4326 * C6903) * cnst27))) * de) *
        cnst1;
    const double C6586 = (C4833 - C6527) * cnst125;
    const double C2803 = C6586 - (((C2878 * C3851) * cnst2) + (C6473 * cnst87));
    const double C6588 = (C4834 - C6530) * cnst125;
    const double C5000 =
        C6588 - (((C4986 * C3851) * cnst2) + (C6473 * cnst103));
    const double C6529 = (C5000 * C3987) * cnst65;
    const double C2804 = -(((C2803 * C3844) * cnst2) + (C6467 * C6529));
    const double C6504 = C6471 * C3987;
    const double C6589 = (C5307 - C6532) * cnst125;
    const double C6505 = C6473 * C3987;
    const double C6584 = C6487 * C6553;
    const double C6585 = (bs[5]) * C6554;
    const double C5608 =
        ((((yCD * C6584) * cnst1) + ((C6471 * C6585) * cnst52)) * C6519) *
        cnst3;
    const double cnst170 =
        ((-(((C5518 * C3851) * cnst2) + ((C5608 * C6505) * cnst65))) * C6505) *
        cnst65;
    const double C5431 = C6589 - (((C5417 * C3851) * cnst2) + cnst170);
    const double C6917 = (C4478 - C6910) * cnst125;
    const double C6906 = C6473 * q;
    const double C4781 = (cnst17 * C6487) * cnst3;
    const double C6401 =
        -(((C4683 * C3851) * cnst2) + ((C4781 * C6906) * cnst27));
    const double C4589 =
        C6917 - (((C5493 * C3851) * cnst2) + ((C6401 * C6906) * cnst27));
    const double C6557 = (C4589 * C6464) * cnst105;
    const double C5147 =
        (C6557 - ((C5000 * C3847) * cnst2)) - ((C5431 * C6504) * cnst65);
    const double C6548 = (C4326 * C6464) * cnst105;
    const double C2848 = (C6548 - ((C2803 * C3847) * cnst2)) - (C6471 * C6529);
    const double C3915 =
        (-(((C2848 * C3844) * cnst2) + ((C5147 * C6500) * cnst65))) * p;
    const double C3929 = C3915 * cnst1;
    const double C1011 = (cnst142 - ((C2804 * C3874) * cnst1)) - C3929;
    gy[34] += cnst0 * (C1011 + (zAB * C1154));
    const double C3875 = C3851 + (de * zCD);
    const double C6541 = (C4035 * C6464) * cnst105;
    const double C2669 = (C6541 - ((C4833 * C3847) * cnst2)) - (C6471 * C6527);
    const double C6552 = (C4478 * C6464) * cnst105;
    const double C4942 = (C6552 - ((C4834 * C3847) * cnst2)) - (C6471 * C6530);
    const double cnst210 = (C4942 * C3987) * cnst65;
    const double C2535 = -(((C2669 * C3844) * cnst2) + (C6467 * cnst210));
    const double C1093 = -(((C2535 * C3875) + C3921) * cnst1);
    const double cnst217 = 1 / (2 * q);
    const double C1138 =
        ((C2535 * cnst217) - ((C3008 * C3875) * cnst1)) - C3929;
    gy[8] += cnst0 * (C1138 + (zAB * C1093));
    const double C2460 = -(((C4833 * C3844) * cnst2) + (C6467 * C6527));
    const double C3920 = C2460 * cnst217;
    const double C3914 = C2804 * p;
    const double C1162 = (C3920 - (C3875 * C3903)) - (C3914 * cnst1);
    gy[32] += cnst0 * (C1138 + (yAB * C1162));
    const double C3919 = C2669 * cnst217;
    const double C3911 = C2773 * cnst1;
    const double C3930 = (C2848 * p) * cnst1;
    const double C1228 = (C3919 - (C3875 * C3911)) - C3930;
    gy[11] += cnst0 * (C1138 + (xAB * C1228));
    const double C6654 = -(((C6629 * C3847) * cnst2) + (C6471 * C6904));
    const double C4101 = -(((C4035 * C3847) * cnst2) + (C6471 * C6907));
    const double cnst244 = (C4101 * q) * cnst27;
    const double cnst248 =
        ((-(((C6654 * C3844) * cnst2) + (C6467 * cnst244))) * de) * cnst1;
    const double C5656 =
        ((((zCD * C6575) * cnst1) + ((C6473 * C6576) * cnst52)) * C6519) *
        cnst3;
    const double C5657 =
        ((((zCD * C6577) * cnst1) + ((C6473 * C6578) * cnst52)) * C6519) *
        cnst3;
    const double C6533 = (C5657 * C3987) * cnst65;
    const double C3376 = -(((C5656 * C3847) * cnst2) + (C6471 * C6533));
    const double C6129 =
        ((((zCD * C6579) * cnst1) + ((C6473 * C6580) * cnst52)) * C6519) *
        cnst3;
    const double C6536 = (C6129 * C3987) * cnst65;
    const double C5765 = -(((C5657 * C3847) * cnst2) + (C6471 * C6536));
    const double cnst278 = (C5765 * C3987) * cnst65;
    const double C3242 = -(((C3376 * C3844) * cnst2) + (C6467 * cnst278));
    const double C3940 = C3242 * cnst1;
    const double C5808 = (C6552 - ((C5657 * C3851) * cnst2)) - (C6473 * C6536);
    const double C6338 =
        ((((zCD * C6582) * cnst1) + ((C6473 * C6583) * cnst52)) * C6519) *
        cnst3;
    const double C6537 = (C6338 * C3987) * cnst65;
    const double C6558 = (C4683 * C6464) * cnst105;
    const double C6238 = (C6558 - ((C6129 * C3851) * cnst2)) - (C6473 * C6537);
    const double cnst300 = (C6238 * C3987) * cnst65;
    const double cnst304 =
        ((-(((C5808 * C3847) * cnst2) + (C6471 * cnst300))) * C6500) * cnst65;
    const double C3585 = (C6541 - ((C5656 * C3851) * cnst2)) - (C6473 * C6533);
    const double cnst312 = (C5808 * C3987) * cnst65;
    const double C3480 = -(((C3585 * C3847) * cnst2) + (C6471 * cnst312));
    const double C3715 = -(((C3480 * C3844) * cnst2) + cnst304);
    const double C3962 = C3715 * p;
    const double C1519 = (cnst248 - (C3875 * C3940)) - (C3962 * cnst1);
    const double C1919 =
        C6915 - (((C6654 * C3847) * cnst2) + (C6471 * cnst244));
    const double C5358 = -(((C4478 * C3847) * cnst2) + (C6471 * C6910));
    const double cnst333 = (C5358 * q) * cnst27;
    const double C4177 =
        C6916 - (((C4101 * C3847) * cnst2) + (C6471 * cnst333));
    const double cnst340 =
        ((-(((C1919 * C3844) * cnst2) + ((C4177 * C6903) * cnst27))) * de) *
        cnst1;
    const double C6590 = (C5656 - C6533) * cnst125;
    const double C3331 =
        C6590 - (((C3376 * C3847) * cnst2) + (C6471 * cnst278));
    const double C6592 = (C5657 - C6536) * cnst125;
    const double C6184 = -(((C6129 * C3847) * cnst2) + (C6471 * C6537));
    const double cnst354 = (C6184 * C3987) * cnst65;
    const double C5779 =
        C6592 - (((C5765 * C3847) * cnst2) + (C6471 * cnst354));
    const double C6534 = (C5779 * C3987) * cnst65;
    const double C3332 = -(((C3331 * C3844) * cnst2) + (C6467 * C6534));
    const double C6593 = (C6129 - C6537) * cnst125;
    const double C6428 =
        ((((zCD * C6584) * cnst1) + ((C6473 * C6585) * cnst52)) * C6519) *
        cnst3;
    const double cnst374 =
        ((-(((C6338 * C3847) * cnst2) + ((C6428 * C6504) * cnst65))) * C6504) *
        cnst65;
    const double C6198 = C6593 - (((C6184 * C3847) * cnst2) + cnst374);
    const double C6905 = C6471 * q;
    const double C5555 =
        -(((C4683 * C3847) * cnst2) + ((C4781 * C6905) * cnst27));
    const double C4534 =
        C6917 - (((C5358 * C3847) * cnst2) + ((C5555 * C6905) * cnst27));
    const double C6556 = (C4534 * C6464) * cnst105;
    const double cnst393 =
        ((C6556 - ((C5779 * C3851) * cnst2)) - ((C6198 * C6505) * cnst65)) *
        C6500;
    const double C6546 = (C4177 * C6464) * cnst105;
    const double C3407 = (C6546 - ((C3331 * C3851) * cnst2)) - (C6473 * C6534);
    const double C3949 =
        (-(((C3407 * C3844) * cnst2) + (cnst393 * cnst65))) * p;
    const double C3969 = C3949 * cnst1;
    const double C1371 = (cnst340 - ((C3332 * C3875) * cnst1)) - C3969;
    gz[5] += cnst0 * (C1371 + (yAB * C1519));
    const double C3167 = -(((C5656 * C3844) * cnst2) + (C6467 * C6533));
    const double C3961 = C3167 * cnst217;
    const double C3947 = C3332 * p;
    const double C1511 = (C3961 - (C3874 * C3940)) - (C3947 * cnst1);
    const double C3287 = -(((C3585 * C3844) * cnst2) + (C6467 * cnst312));
    const double C1556 =
        ((C3287 * cnst217) - ((C3715 * C3874) * cnst1)) - C3969;
    gz[7] += cnst0 * (C1556 + (zAB * C1511));
    const double C1580 = -(((C3287 * C3874) + C3962) * cnst1);
    gz[31] += cnst0 * (C1556 + (yAB * C1580));
    const double C3963 = C3585 * cnst217;
    const double C3952 = C3480 * cnst1;
    const double C3970 = (C3407 * p) * cnst1;
    const double C1646 = (C3963 - (C3874 * C3952)) - C3970;
    gz[10] += cnst0 * (C1556 + (xAB * C1646));
    const double C6621 = -(((C6629 * C3844) * cnst2) + (C6467 * C6904));
    const double C4004 = -(((C4035 * C3844) * cnst2) + (C6467 * C6907));
    const double cnst437 = (C4004 * q) * cnst27;
    const double C1735 =
        C6915 - (((C6621 * C3844) * cnst2) + (C6467 * cnst437));
    const double C4462 = -(((C4478 * C3844) * cnst2) + (C6467 * C6910));
    const double cnst449 = (C4462 * q) * cnst27;
    const double C3985 =
        C6916 - (((C4004 * C3844) * cnst2) + (C6467 * cnst449));
    const double cnst456 =
        ((-(((C1735 * C3847) * cnst2) + ((C3985 * C6905) * cnst27))) * de) *
        cnst1;
    const double C5658 = -(((C5657 * C3844) * cnst2) + (C6467 * C6536));
    const double cnst464 = (C5658 * C3987) * cnst65;
    const double C3150 =
        C6590 - (((C3167 * C3844) * cnst2) + (C6467 * cnst464));
    const double C6143 = -(((C6129 * C3844) * cnst2) + (C6467 * C6537));
    const double cnst476 = (C6143 * C3987) * cnst65;
    const double C5672 =
        C6592 - (((C5658 * C3844) * cnst2) + (C6467 * cnst476));
    const double cnst480 = (C5672 * C3987) * cnst65;
    const double C3197 = -(((C3150 * C3847) * cnst2) + (C6471 * cnst480));
    const double cnst492 =
        ((-(((C6338 * C3844) * cnst2) + ((C6428 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C6157 = C6593 - (((C6143 * C3844) * cnst2) + cnst492);
    const double C4705 =
        -(((C4683 * C3844) * cnst2) + ((C4781 * C6903) * cnst27));
    const double C4506 =
        C6917 - (((C4462 * C3844) * cnst2) + ((C4705 * C6903) * cnst27));
    const double C6555 = (C4506 * C6464) * cnst105;
    const double cnst511 =
        ((C6555 - ((C5672 * C3851) * cnst2)) - ((C6157 * C6505) * cnst65)) *
        C6504;
    const double C6538 = (C3985 * C6464) * cnst105;
    const double C3227 =
        (C6538 - ((C3150 * C3851) * cnst2)) - (C6473 * cnst480);
    const double C3943 =
        (-(((C3227 * C3847) * cnst2) + (cnst511 * cnst65))) * p;
    const double C3967 = C3943 * cnst1;
    const double C1321 = (cnst456 - ((C3197 * C3875) * cnst1)) - C3967;
    gz[2] += cnst0 * (C1321 + (xAB * C1519));
    const double C3960 = C3376 * cnst217;
    const double C3873 = C3844 + (de * xCD);
    const double C3937 = C3197 * p;
    const double C1503 = (C3960 - (C3873 * C3940)) - (C3937 * cnst1);
    const double C1548 =
        ((C3480 * cnst217) - ((C3715 * C3873) * cnst1)) - C3967;
    gz[6] += cnst0 * (C1548 + (zAB * C1503));
    const double C3944 = C3287 * cnst1;
    const double C3965 = (C3227 * p) * cnst1;
    const double C1572 = (C3963 - (C3873 * C3944)) - C3965;
    gz[30] += cnst0 * (C1548 + (yAB * C1572));
    const double C1638 = -(((C3480 * C3873) + C3962) * cnst1);
    gz[9] += cnst0 * (C1548 + (xAB * C1638));
    const double C4008 =
        ((((xCD * C6575) * cnst1) + ((C6467 * C6576) * cnst52)) * C6519) *
        cnst3;
    const double C4009 =
        ((((xCD * C6577) * cnst1) + ((C6467 * C6578) * cnst52)) * C6519) *
        cnst3;
    const double C6501 = (C4009 * C3987) * cnst65;
    const double C1952 = -(((C4008 * C3847) * cnst2) + (C6471 * C6501));
    const double C3888 = C1952 * cnst217;
    const double C4467 =
        ((((xCD * C6579) * cnst1) + ((C6467 * C6580) * cnst52)) * C6519) *
        cnst3;
    const double C6515 = (C4467 * C3987) * cnst65;
    const double C4105 = -(((C4009 * C3847) * cnst2) + (C6471 * C6515));
    const double cnst562 = (C4105 * C3987) * cnst65;
    const double C6542 = (C4101 * C6464) * cnst105;
    const double C1815 =
        (C6542 - ((C1952 * C3844) * cnst2)) - (C6467 * cnst562);
    const double C3855 = C1815 * cnst1;
    const double C6572 = (C4008 - C6501) * cnst125;
    const double C3993 = (C6552 - ((C4009 * C3844) * cnst2)) - (C6467 * C6515);
    const double cnst575 = (C3993 * C3987) * cnst65;
    const double C1739 = (C6541 - ((C4008 * C3844) * cnst2)) - (C6467 * C6501);
    const double cnst586 =
        (((C4004 * C6464) * cnst105) - ((C1739 * C3844) * cnst2)) -
        (C6467 * cnst575);
    const double C1722 = cnst586 + C6572;
    const double C6574 = (C4009 - C6515) * cnst125;
    const double C4687 =
        ((((xCD * C6582) * cnst1) + ((C6467 * C6583) * cnst52)) * C6519) *
        cnst3;
    const double C6525 = (C4687 * C3987) * cnst65;
    const double C4466 = (C6558 - ((C4467 * C3844) * cnst2)) - (C6467 * C6525);
    const double cnst600 = (C4466 * C3987) * cnst65;
    const double cnst607 =
        (((C4462 * C6464) * cnst105) - ((C3993 * C3844) * cnst2)) -
        (C6467 * cnst600);
    const double C3992 = cnst607 + C6574;
    const double cnst609 = (C3992 * C3987) * cnst65;
    const double C1769 = -(((C1722 * C3847) * cnst2) + (C6471 * cnst609));
    const double C3850 = C1769 * p;
    const double C651 = ((cnst248 - (C3873 * C3855)) + C3888) - (C3850 * cnst1);
    const double C2165 = -(((C4008 * C3851) * cnst2) + (C6473 * C6501));
    const double C4150 = -(((C4009 * C3851) * cnst2) + (C6473 * C6515));
    const double cnst625 = (C4150 * C3987) * cnst65;
    const double C2058 = -(((C2165 * C3847) * cnst2) + (C6471 * cnst625));
    const double C2396 = -(((C6679 * C3847) * cnst2) + (C6471 * cnst45));
    const double C4447 = -(((C4146 * C3847) * cnst2) + (C6471 * cnst135));
    const double cnst643 =
        ((-(((C2396 * C3844) * cnst2) + ((C4447 * C6903) * cnst27))) * de) *
        cnst1;
    const double C4607 = -(((C4467 * C3851) * cnst2) + (C6473 * C6525));
    const double cnst651 = (C4607 * C3987) * cnst65;
    const double cnst655 =
        ((-(((C4150 * C3847) * cnst2) + (C6471 * cnst651))) * C6500) * cnst65;
    const double C2298 =
        (((C4447 * C6464) * cnst105) - ((C2058 * C3844) * cnst2)) - cnst655;
    const double C6581 = (C4467 - C6525) * cnst125;
    const double C4785 =
        ((((xCD * C6584) * cnst1) + ((C6467 * C6585) * cnst52)) * C6519) *
        cnst3;
    const double C6560 = (C4781 * C6464) * cnst105;
    const double cnst676 =
        ((C6560 - ((C4687 * C3844) * cnst2)) - ((C4785 * C6500) * cnst65)) *
        C6500;
    const double cnst683 =
        (((C4705 * C6464) * cnst105) - ((C4466 * C3844) * cnst2)) -
        (cnst676 * cnst65);
    const double C4510 = cnst683 + C6581;
    const double cnst690 =
        ((-(((C3992 * C3851) * cnst2) + ((C4510 * C6505) * cnst65))) * C6504) *
        cnst65;
    const double C1799 = -(((C1722 * C3851) * cnst2) + (C6473 * cnst609));
    const double C3857 = (-(((C1799 * C3847) * cnst2) + cnst690)) * p;
    const double C696 =
        ((cnst643 - ((C2298 * C3873) * cnst1)) + (C2058 * cnst217)) -
        (C3857 * cnst1);
    gx[6] += cnst0 * (C696 + (zAB * C651));
    const double C3890 = C2165 * cnst217;
    const double C1861 =
        (C6544 - ((C2165 * C3844) * cnst2)) - (C6467 * cnst625);
    const double C3858 = C1861 * cnst1;
    const double C3854 = C1799 * p;
    const double C720 = ((cnst49 - (C3873 * C3858)) + C3890) - (C3854 * cnst1);
    gx[30] += cnst0 * (C696 + (yAB * C720));
    const double cnst709 = (C2396 * de) * cnst1;
    const double C3865 = C2058 * cnst1;
    const double C3872 = C2298 * p;
    const double C786 = (cnst709 - (C3873 * C3865)) - (C3872 * cnst1);
    gx[9] += cnst0 * (C696 + (xAB * C786));
    const double C3899 = C2535 * cnst1;
    const double C2624 =
        ((C6542 - ((C2669 * C3847) * cnst2)) - (C6471 * cnst210)) + C6586;
    const double C5363 = (C6558 - ((C5307 * C3847) * cnst2)) - (C6471 * C6532);
    const double cnst729 = (C5363 * C3987) * cnst65;
    const double cnst736 =
        (((C5358 * C6464) * cnst105) - ((C4942 * C3847) * cnst2)) -
        (C6471 * cnst729);
    const double C4956 = cnst736 + C6588;
    const double C6528 = (C4956 * C3987) * cnst65;
    const double C2625 = -(((C2624 * C3844) * cnst2) + (C6467 * C6528));
    const double C3906 = C2625 * p;
    const double C1085 =
        ((cnst248 - (C3874 * C3899)) + C3920) - (C3906 * cnst1);
    const double cnst751 =
        ((C6560 - ((C5518 * C3847) * cnst2)) - ((C5608 * C6504) * cnst65)) *
        C6504;
    const double cnst758 =
        (((C5555 * C6464) * cnst105) - ((C5363 * C3847) * cnst2)) -
        (cnst751 * cnst65);
    const double C5377 = cnst758 + C6589;
    const double cnst765 =
        ((-(((C4956 * C3851) * cnst2) + ((C5377 * C6505) * cnst65))) * C6500) *
        cnst65;
    const double C2700 = -(((C2624 * C3851) * cnst2) + (C6473 * C6528));
    const double C3908 = (-(((C2700 * C3844) * cnst2) + cnst765)) * p;
    const double C1130 =
        ((cnst643 - ((C3008 * C3874) * cnst1)) + (C2580 * cnst217)) -
        (C3908 * cnst1);
    gy[7] += cnst0 * (C1130 + (zAB * C1085));
    gy[31] += cnst0 * (C1130 + (yAB * C1154));
    const double C3922 = C2878 * cnst217;
    const double C3909 = C2700 * p;
    const double C1220 =
        ((cnst709 - (C3874 * C3911)) + C3922) - (C3909 * cnst1);
    gy[10] += cnst0 * (C1130 + (xAB * C1220));
    const double C4835 = -(((C4834 * C3844) * cnst2) + (C6467 * C6530));
    const double cnst788 = (C4835 * C3987) * cnst65;
    const double C2443 =
        C6586 - (((C2460 * C3844) * cnst2) + (C6467 * cnst788));
    const double C3900 = C2443 * cnst217;
    const double C5321 = -(((C5307 * C3844) * cnst2) + (C6467 * C6532));
    const double cnst798 = (C5321 * C3987) * cnst65;
    const double C4849 =
        C6588 - (((C4835 * C3844) * cnst2) + (C6467 * cnst798));
    const double cnst802 = (C4849 * C3987) * cnst65;
    const double C2490 =
        (C6538 - ((C2443 * C3847) * cnst2)) - (C6471 * cnst802);
    const double cnst811 = (C2624 - C6528) * cnst125;
    const double cnst818 =
        ((-(((C4956 * C3844) * cnst2) + ((C5377 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C3925 =
        ((cnst811 - (((C2625 * C3844) * cnst2) + cnst818)) * p) * cnst1;
    const double C887 = ((cnst456 - ((C2490 * C3874) * cnst1)) + C3900) - C3925;
    gy[1] += cnst0 * (C887 + (xAB * C1085));
    const double C3924 = (C2490 * p) * cnst1;
    const double C1077 = (C3919 - (C3873 * C3899)) - C3924;
    const double C3905 = C2624 * cnst217;
    const double C927 = (C3905 - ((C2625 * C3873) * cnst1)) - C3925;
    gy[3] += cnst0 * (C927 + (yAB * C1077));
    const double cnst839 =
        ((C6560 - ((C6338 * C3851) * cnst2)) - ((C6428 * C6505) * cnst65)) *
        C6505;
    const double cnst846 =
        (((C6401 * C6464) * cnst105) - ((C6238 * C3851) * cnst2)) -
        (cnst839 * cnst65);
    const double C6252 = cnst846 + C6593;
    const double C5822 =
        ((C6565 - ((C5808 * C3851) * cnst2)) - (C6473 * cnst300)) + C6592;
    const double C5969 =
        -(((C5822 * C3847) * cnst2) + ((C6252 * C6504) * cnst65));
    const double C3510 =
        ((C6544 - ((C3585 * C3851) * cnst2)) - (C6473 * cnst312)) + C6590;
    const double C6535 = (C5822 * C3987) * cnst65;
    const double C3555 = -(((C3510 * C3847) * cnst2) + (C6471 * C6535));
    const double C3956 =
        (-(((C3555 * C3844) * cnst2) + ((C5969 * C6500) * cnst65))) * p;
    const double C1564 =
        ((cnst643 - ((C3715 * C3875) * cnst1)) + (C3242 * cnst217)) -
        (C3956 * cnst1);
    gz[8] += cnst0 * (C1564 + (zAB * C1519));
    const double C3511 = -(((C3510 * C3844) * cnst2) + (C6467 * C6535));
    const double C3955 = C3511 * p;
    const double C1588 = ((cnst49 - (C3875 * C3944)) + C3961) - (C3955 * cnst1);
    gz[32] += cnst0 * (C1564 + (yAB * C1588));
    const double C3957 = C3555 * p;
    const double C1654 =
        ((cnst709 - (C3875 * C3952)) + C3960) - (C3957 * cnst1);
    gz[11] += cnst0 * (C1564 + (xAB * C1654));
    const double C3946 = C3331 * cnst217;
    const double cnst893 =
        ((-(((C1919 * C3851) * cnst2) + ((C4177 * C6906) * cnst27))) * de) *
        cnst1;
    const double C6591 = (C3510 - C6535) * cnst125;
    const double C3972 =
        ((C6591 - (((C3555 * C3847) * cnst2) + ((C5969 * C6504) * cnst65))) *
         p) *
        cnst1;
    const double C1420 =
        ((cnst893 - ((C3407 * C3875) * cnst1)) + C3946) - C3972;
    gz[14] += cnst0 * (C1420 + (yAB * C1654));
    const double C3954 = C3510 * cnst217;
    const double C1463 = (C3954 - ((C3555 * C3874) * cnst1)) - C3972;
    gz[16] += cnst0 * (C1463 + (zAB * C1646));
    const double C3941 = C3150 * cnst217;
    const double cnst914 =
        ((-(((C1735 * C3851) * cnst2) + ((C3985 * C6906) * cnst27))) * de) *
        cnst1;
    const double cnst925 =
        ((-(((C5822 * C3844) * cnst2) + ((C6252 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C3968 =
        ((C6591 - (((C3511 * C3844) * cnst2) + cnst925)) * p) * cnst1;
    const double C1345 =
        ((cnst914 - ((C3227 * C3875) * cnst1)) + C3941) - C3968;
    gz[29] += cnst0 * (C1345 + (xAB * C1588));
    const double C1428 = (C3954 - ((C3511 * C3873) * cnst1)) - C3968;
    gz[33] += cnst0 * (C1428 + (zAB * C1572));
    const double C4024 =
        ((C6555 - ((C3992 * C3844) * cnst2)) - ((C4510 * C6500) * cnst65)) +
        ((C3993 - cnst600) * cnst2);
    const double C1721 =
        ((C6538 - ((C1722 * C3844) * cnst2)) - (C6467 * cnst609)) +
        ((C1739 - cnst575) * cnst2);
    const double C3849 =
        (-(((C1721 * C3847) * cnst2) + ((C4024 * C6504) * cnst65))) * p;
    const double C453 =
        ((cnst456 - ((C1769 * C3873) * cnst1)) + C3855) - (C3849 * cnst1);
    gx[0] += cnst0 * (C453 + (xAB * C651));
    const double C3853 =
        (-(((C1721 * C3851) * cnst2) + ((C4024 * C6505) * cnst65))) * p;
    const double C477 =
        ((cnst914 - ((C1799 * C3873) * cnst1)) + C3858) - (C3853 * cnst1);
    gx[27] += cnst0 * (C477 + (xAB * C720));
    const double C5041 =
        ((C6556 - ((C4956 * C3847) * cnst2)) - ((C5377 * C6504) * cnst65)) +
        ((C4942 - cnst729) * cnst2);
    const double C2670 =
        ((C6546 - ((C2624 * C3847) * cnst2)) - (C6471 * C6528)) +
        ((C2669 - cnst210) * cnst2);
    const double C3907 =
        (-(((C2670 * C3844) * cnst2) + ((C5041 * C6500) * cnst65))) * p;
    const double C936 =
        ((cnst340 - ((C2625 * C3874) * cnst1)) + C3899) - (C3907 * cnst1);
    gy[4] += cnst0 * (C936 + (yAB * C1085));
    const double C3910 =
        (-(((C2670 * C3851) * cnst2) + ((C5041 * C6505) * cnst65))) * p;
    const double C986 =
        ((cnst893 - ((C2700 * C3874) * cnst1)) + C3911) - (C3910 * cnst1);
    gy[13] += cnst0 * (C986 + (yAB * C1220));
    const double C6035 =
        ((C6557 - ((C5822 * C3851) * cnst2)) - ((C6252 * C6505) * cnst65)) +
        ((C5808 - cnst300) * cnst2);
    const double C3586 =
        ((C6548 - ((C3510 * C3851) * cnst2)) - (C6473 * C6535)) +
        ((C3585 - cnst312) * cnst2);
    const double C3958 =
        (-(((C3586 * C3844) * cnst2) + ((C6035 * C6500) * cnst65))) * p;
    const double C1446 =
        ((cnst142 - ((C3511 * C3875) * cnst1)) + C3944) - (C3958 * cnst1);
    gz[35] += cnst0 * (C1446 + (zAB * C1588));
    const double cnst1040 =
        ((-(((C2102 * C3847) * cnst2) + ((C4326 * C6905) * cnst27))) * de) *
        cnst1;
    const double C3959 =
        (-(((C3586 * C3847) * cnst2) + ((C6035 * C6504) * cnst65))) * p;
    const double C1471 =
        ((cnst1040 - ((C3555 * C3875) * cnst1)) + C3952) - (C3959 * cnst1);
    gz[17] += cnst0 * (C1471 + (zAB * C1654));
    const double C3889 = C1739 * cnst217;
    const double C4166 =
        C6574 - (((C4150 * C3851) * cnst2) + (C6473 * cnst651));
    const double C6509 = (C4166 * C3987) * cnst65;
    const double C2090 =
        C6572 - (((C2165 * C3851) * cnst2) + (C6473 * cnst625));
    const double C2089 = (C6548 - ((C2090 * C3844) * cnst2)) - (C6467 * C6509);
    const double C3885 = (C2089 * p) * cnst1;
    const double C736 = (C3889 - (C3875 * C3858)) - C3885;
    const double cnst1077 =
        ((-(((C4687 * C3851) * cnst2) + ((C4785 * C6505) * cnst65))) * C6505) *
        cnst65;
    const double C4593 = C6581 - (((C4607 * C3851) * cnst2) + cnst1077);
    const double C4384 =
        ((C4150 - cnst651) * cnst2) -
        (((C4166 * C3851) * cnst2) + ((C4593 * C6505) * cnst65));
    const double C4380 =
        ((C4146 - cnst135) * cnst2) -
        (((C4326 * C3851) * cnst2) + ((C4589 * C6906) * cnst27));
    const double C6550 = (C4380 * C6464) * cnst105;
    const double C2166 = ((C2165 - cnst625) * cnst2) -
                         (((C2090 * C3851) * cnst2) + (C6473 * C6509));
    const double C3886 =
        (((C6550 - ((C2166 * C3844) * cnst2)) - ((C4384 * C6500) * cnst65)) *
         p) *
        cnst1;
    const double C594 = (C3858 - ((C2089 * C3875) * cnst1)) - C3886;
    gx[35] += cnst0 * (C594 + (zAB * C736));
    const double C2135 = -(((C2090 * C3847) * cnst2) + (C6471 * C6509));
    const double C3869 = C2135 * p;
    const double C802 = (C3888 - (C3875 * C3865)) - (C3869 * cnst1);
    const double C3871 =
        (-(((C2166 * C3847) * cnst2) + ((C4384 * C6504) * cnst65))) * p;
    const double C619 = (C3865 - ((C2135 * C3875) * cnst1)) - (C3871 * cnst1);
    gx[17] += cnst0 * (C619 + (zAB * C802));
    const double C667 = -(((C1815 * C3875) + C3872) * cnst1);
    const double C4315 =
        -(((C4166 * C3847) * cnst2) + ((C4593 * C6504) * cnst65));
    const double C6549 =
        ((-(((C4326 * C3847) * cnst2) + ((C4589 * C6905) * cnst27))) * C6464) *
        cnst105;
    const double C3868 =
        ((C6549 - ((C2135 * C3844) * cnst2)) - ((C4315 * C6500) * cnst65)) * p;
    const double C3887 = C3868 * cnst1;
    const double C712 = ((C1815 * cnst217) - ((C2298 * C3875) * cnst1)) - C3887;
    gx[8] += cnst0 * (C712 + (zAB * C667));
    gx[32] += cnst0 * (C712 + (yAB * C736));
    gx[11] += cnst0 * (C712 + (xAB * C802));
    const double C603 = (cnst1040 - ((C2135 * C3873) * cnst1)) - C3887;
    gx[15] += cnst0 * (C603 + (zAB * C786));
    const double C1907 =
        C6572 - (((C1952 * C3847) * cnst2) + (C6471 * cnst562));
    const double C4552 = -(((C4467 * C3847) * cnst2) + (C6471 * C6525));
    const double cnst1165 = (C4552 * C3987) * cnst65;
    const double C4121 =
        C6574 - (((C4105 * C3847) * cnst2) + (C6471 * cnst1165));
    const double C6507 = (C4121 * C3987) * cnst65;
    const double C1983 = -(((C1907 * C3851) * cnst2) + (C6473 * C6507));
    const double C3863 = C1983 * p;
    const double C794 = (C3890 - (C3874 * C3865)) - (C3863 * cnst1);
    const double C3884 = C2090 * cnst217;
    const double C6573 = (C2090 - C6509) * cnst125;
    const double C3883 =
        ((C6573 - (((C2135 * C3847) * cnst2) + ((C4315 * C6504) * cnst65))) *
         p) *
        cnst1;
    const double C611 = (C3884 - ((C2135 * C3874) * cnst1)) - C3883;
    gx[16] += cnst0 * (C611 + (zAB * C794));
    const double C3879 = C1907 * cnst217;
    const double C568 = (C3879 - ((C1983 * C3875) * cnst1)) - C3883;
    gx[14] += cnst0 * (C568 + (yAB * C802));
    const double C1906 = (C6546 - ((C1907 * C3844) * cnst2)) - (C6467 * C6507);
    const double C3880 = (C1906 * p) * cnst1;
    const double C659 = (C3889 - (C3874 * C3855)) - C3880;
    const double cnst1201 =
        ((-(((C4687 * C3847) * cnst2) + ((C4785 * C6504) * cnst65))) * C6504) *
        cnst65;
    const double C4538 = C6581 - (((C4552 * C3847) * cnst2) + cnst1201);
    const double cnst1211 =
        ((-(((C4121 * C3851) * cnst2) + ((C4538 * C6505) * cnst65))) * C6500) *
        cnst65;
    const double cnst1218 =
        ((-(((C4177 * C3851) * cnst2) + ((C4534 * C6906) * cnst27))) * C6464) *
        cnst105;
    const double C3862 =
        ((cnst1218 - ((C1983 * C3844) * cnst2)) - cnst1211) * p;
    const double C3882 = C3862 * cnst1;
    const double C704 = ((C1861 * cnst217) - ((C2298 * C3874) * cnst1)) - C3882;
    gx[7] += cnst0 * (C704 + (zAB * C659));
    const double C728 = -(((C1861 * C3874) + C3872) * cnst1);
    gx[31] += cnst0 * (C704 + (yAB * C728));
    gx[10] += cnst0 * (C704 + (xAB * C794));
    const double C552 = (cnst893 - ((C1983 * C3873) * cnst1)) - C3882;
    gx[12] += cnst0 * (C552 + (yAB * C786));
    const double C4208 =
        ((C4105 - cnst1165) * cnst2) -
        (((C4121 * C3847) * cnst2) + ((C4538 * C6504) * cnst65));
    const double C4204 =
        ((C4101 - cnst333) * cnst2) -
        (((C4177 * C3847) * cnst2) + ((C4534 * C6905) * cnst27));
    const double C6547 = (C4204 * C6464) * cnst105;
    const double C1953 = ((C1952 - cnst562) * cnst2) -
                         (((C1907 * C3847) * cnst2) + (C6471 * C6507));
    const double C3881 =
        (((C6547 - ((C1953 * C3844) * cnst2)) - ((C4208 * C6500) * cnst65)) *
         p) *
        cnst1;
    const double C510 = (C3855 - ((C1906 * C3874) * cnst1)) - C3881;
    gx[4] += cnst0 * (C510 + (yAB * C659));
    const double C3864 =
        (-(((C1953 * C3851) * cnst2) + ((C4208 * C6505) * cnst65))) * p;
    const double C560 = (C3865 - ((C1983 * C3874) * cnst1)) - (C3864 * cnst1);
    gx[13] += cnst0 * (C560 + (yAB * C794));
    const double C5213 =
        ((C4986 - cnst103) * cnst2) -
        (((C5000 * C3851) * cnst2) + ((C5431 * C6505) * cnst65));
    const double C2879 = ((C2878 - cnst87) * cnst2) -
                         (((C2803 * C3851) * cnst2) + (C6473 * C6529));
    const double C3917 =
        (-(((C2879 * C3844) * cnst2) + ((C5213 * C6500) * cnst65))) * p;
    const double C1020 = (C3903 - ((C2804 * C3875) * cnst1)) - (C3917 * cnst1);
    gy[35] += cnst0 * (C1020 + (zAB * C1162));
    const double C3931 =
        (((C6550 - ((C2879 * C3847) * cnst2)) - ((C5213 * C6504) * cnst65)) *
         p) *
        cnst1;
    const double C1045 = (C3911 - ((C2848 * C3875) * cnst1)) - C3931;
    gy[17] += cnst0 * (C1045 + (zAB * C1228));
    const double C2520 = -(((C2443 * C3851) * cnst2) + (C6473 * cnst802));
    const double C6587 = (C2803 - C6529) * cnst125;
    const double cnst1316 =
        ((-(((C5000 * C3844) * cnst2) + ((C5431 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C3927 =
        ((C6587 - (((C2804 * C3844) * cnst2) + cnst1316)) * p) * cnst1;
    const double C919 = (C3900 - ((C2520 * C3875) * cnst1)) - C3927;
    gy[29] += cnst0 * (C919 + (xAB * C1162));
    const double C3898 = C2520 * p;
    const double C1146 = (C3922 - (C3873 * C3903)) - (C3898 * cnst1);
    const double C3913 = C2803 * cnst217;
    const double C1002 = (C3913 - ((C2804 * C3873) * cnst1)) - C3927;
    gy[33] += cnst0 * (C1002 + (zAB * C1146));
    const double cnst1337 =
        ((-(((C5518 * C3844) * cnst2) + ((C5608 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C5335 = C6589 - (((C5321 * C3844) * cnst2) + cnst1337);
    const double cnst1347 =
        ((-(((C4849 * C3851) * cnst2) + ((C5335 * C6505) * cnst65))) * C6504) *
        cnst65;
    const double cnst1354 =
        ((-(((C3985 * C3851) * cnst2) + ((C4506 * C6906) * cnst27))) * C6464) *
        cnst105;
    const double C3902 =
        ((cnst1354 - ((C2520 * C3847) * cnst2)) - cnst1347) * p;
    const double C3926 = C3902 * cnst1;
    const double C911 = (cnst914 - ((C2520 * C3874) * cnst1)) - C3926;
    gy[28] += cnst0 * (C911 + (xAB * C1154));
    const double C1122 =
        ((C2773 * cnst217) - ((C3008 * C3873) * cnst1)) - C3926;
    gy[6] += cnst0 * (C1122 + (zAB * C1077));
    gy[30] += cnst0 * (C1122 + (yAB * C1146));
    const double C1212 = -(((C2773 * C3873) + C3921) * cnst1);
    gy[9] += cnst0 * (C1122 + (xAB * C1212));
    const double C4863 =
        ((C4835 - cnst798) * cnst2) -
        (((C4849 * C3844) * cnst2) + ((C5335 * C6500) * cnst65));
    const double C4020 =
        ((C4004 - cnst449) * cnst2) -
        (((C3985 * C3844) * cnst2) + ((C4506 * C6903) * cnst27));
    const double C6540 = (C4020 * C6464) * cnst105;
    const double C2444 = ((C2460 - cnst788) * cnst2) -
                         (((C2443 * C3844) * cnst2) + (C6467 * cnst802));
    const double C3923 =
        (((C6540 - ((C2444 * C3847) * cnst2)) - ((C4863 * C6504) * cnst65)) *
         p) *
        cnst1;
    const double C879 = (C3899 - ((C2490 * C3873) * cnst1)) - C3923;
    gy[0] += cnst0 * (C879 + (xAB * C1077));
    const double C3897 =
        (-(((C2444 * C3851) * cnst2) + ((C4863 * C6505) * cnst65))) * p;
    const double C903 = (C3903 - ((C2520 * C3873) * cnst1)) - (C3897 * cnst1);
    gy[27] += cnst0 * (C903 + (xAB * C1146));
    const double C5863 =
        ((C5765 - cnst354) * cnst2) -
        (((C5779 * C3847) * cnst2) + ((C6198 * C6504) * cnst65));
    const double C3377 = ((C3376 - cnst278) * cnst2) -
                         (((C3331 * C3847) * cnst2) + (C6471 * C6534));
    const double C3948 =
        (-(((C3377 * C3844) * cnst2) + ((C5863 * C6500) * cnst65))) * p;
    const double C1362 = (C3940 - ((C3332 * C3874) * cnst1)) - (C3948 * cnst1);
    gz[4] += cnst0 * (C1362 + (yAB * C1511));
    const double C3971 =
        (((C6547 - ((C3377 * C3851) * cnst2)) - ((C5863 * C6505) * cnst65)) *
         p) *
        cnst1;
    const double C1412 = (C3952 - ((C3407 * C3874) * cnst1)) - C3971;
    gz[13] += cnst0 * (C1412 + (yAB * C1646));
    const double cnst1443 = (C3331 - C6534) * cnst125;
    const double cnst1450 =
        ((-(((C5779 * C3844) * cnst2) + ((C6198 * C6500) * cnst65))) * C6500) *
        cnst65;
    const double C3966 =
        ((cnst1443 - (((C3332 * C3844) * cnst2) + cnst1450)) * p) * cnst1;
    const double C1313 = (C3941 - ((C3197 * C3874) * cnst1)) - C3966;
    gz[1] += cnst0 * (C1313 + (xAB * C1511));
    const double C1353 = (C3946 - ((C3332 * C3873) * cnst1)) - C3966;
    gz[3] += cnst0 * (C1353 + (yAB * C1503));
    const double C5686 =
        ((C5658 - cnst476) * cnst2) -
        (((C5672 * C3844) * cnst2) + ((C6157 * C6500) * cnst65));
    const double C3151 = ((C3167 - cnst464) * cnst2) -
                         (((C3150 * C3844) * cnst2) + (C6467 * cnst480));
    const double C3936 =
        (-(((C3151 * C3847) * cnst2) + ((C5686 * C6504) * cnst65))) * p;
    const double C1305 = (C3940 - ((C3197 * C3873) * cnst1)) - (C3936 * cnst1);
    gz[0] += cnst0 * (C1305 + (xAB * C1503));
    const double C3964 =
        (((C6540 - ((C3151 * C3851) * cnst2)) - ((C5686 * C6505) * cnst65)) *
         p) *
        cnst1;
    const double C1329 = (C3944 - ((C3227 * C3873) * cnst1)) - C3964;
    gz[27] += cnst0 * (C1329 + (xAB * C1572));
    const double C3876 = C1722 * cnst217;
    const double cnst1499 =
        ((C6557 - ((C4166 * C3844) * cnst2)) - ((C4593 * C6500) * cnst65)) *
        C6500;
    const double cnst1507 =
        ((-(((C4326 * C3844) * cnst2) + ((C4589 * C6903) * cnst27))) * C6464) *
        cnst105;
    const double C3859 =
        (((cnst1507 - ((C2089 * C3844) * cnst2)) - (cnst1499 * cnst65)) +
         C6573) *
        p;
    const double C3878 = C3859 * cnst1;
    const double C493 = (C3876 - ((C1799 * C3875) * cnst1)) - C3878;
    gx[29] += cnst0 * (C493 + (xAB * C736));
    const double C576 = ((cnst142 - ((C2089 * C3873) * cnst1)) + C3884) - C3878;
    gx[33] += cnst0 * (C576 + (zAB * C720));
    const double cnst1521 = (C1907 - C6507) * cnst125;
    const double cnst1527 =
        ((C6556 - ((C4121 * C3844) * cnst2)) - ((C4538 * C6500) * cnst65)) *
        C6500;
    const double cnst1535 =
        ((-(((C4177 * C3844) * cnst2) + ((C4534 * C6903) * cnst27))) * C6464) *
        cnst105;
    const double C1830 =
        ((cnst1535 - ((C1906 * C3844) * cnst2)) - (cnst1527 * cnst65)) +
        cnst1521;
    const double C3877 = (C1830 * p) * cnst1;
    const double C461 = (C3876 - ((C1769 * C3874) * cnst1)) - C3877;
    gx[1] += cnst0 * (C461 + (xAB * C659));
    const double C501 = ((cnst340 - ((C1906 * C3873) * cnst1)) + C3879) - C3877;
    gx[3] += cnst0 * (C501 + (yAB * C651));
    const double C1029 = -(((C2848 * C3873) + C3915) * cnst1);
    gy[15] += cnst0 * (C1029 + (zAB * C1212));
    const double C2788 =
        ((C6549 - ((C2848 * C3847) * cnst2)) - ((C5147 * C6504) * cnst65)) +
        C6587;
    const double C3928 = (C2788 * p) * cnst1;
    const double C994 = (C3905 - ((C2700 * C3875) * cnst1)) - C3928;
    gy[14] += cnst0 * (C994 + (yAB * C1228));
    const double C1037 =
        ((cnst1040 - ((C2848 * C3874) * cnst1)) + C3913) - C3928;
    gy[16] += cnst0 * (C1037 + (zAB * C1220));
    const double C1404 = -(((C3407 * C3873) + C3949) * cnst1);
    gz[12] += cnst0 * (C1404 + (yAB * C1638));
    const double C1337 = -(((C3227 * C3874) + C3943) * cnst1);
    gz[28] += cnst0 * (C1337 + (xAB * C1580));
    const double C469 = -(((C1769 * C3875) + C3857) * cnst1);
    gx[2] += cnst0 * (C469 + (xAB * C667));
    const double C485 = -(((C1799 * C3874) + C3857) * cnst1);
    gx[28] += cnst0 * (C485 + (xAB * C728));
    const double C945 = -(((C2625 * C3875) + C3908) * cnst1);
    gy[5] += cnst0 * (C945 + (yAB * C1093));
    const double C978 = -(((C2700 * C3873) + C3908) * cnst1);
    gy[12] += cnst0 * (C978 + (yAB * C1212));
    const double C1437 = -(((C3511 * C3874) + C3956) * cnst1);
    gz[34] += cnst0 * (C1437 + (zAB * C1580));
    const double C1455 = -(((C3555 * C3873) + C3956) * cnst1);
    gz[15] += cnst0 * (C1455 + (zAB * C1638));
    const double cnst1596 = 0.5 * cnst0;
    const double cnst1598 = (C1919 * de) * cnst1;
    const double C1372 = (cnst1598 - ((C3331 * C3875) * cnst1)) - C3970;
    const double C165 = C1420 + (zAB * C1372);
    const double cnst1605 = (C1735 * de) * cnst1;
    const double C1297 = (cnst1605 - ((C3150 * C3875) * cnst1)) - C3965;
    const double C102 = C1345 + (zAB * C1297);
    gz[44] += (cnst1596 * C102) - (cnst1596 * C165);
    const double C585 = -(((C2089 * C3874) + C3868) * cnst1);
    gx[34] += cnst0 * (C585 + (zAB * C728));
    const double C427 =
        ((cnst1605 - ((C1722 * C3873) * cnst1)) + (C1739 * cnst1)) -
        ((C1721 * p) * cnst1);
    const double C84 = C477 + (zAB * C427);
    const double C502 = (cnst1598 - ((C1907 * C3873) * cnst1)) - C3880;
    const double C147 = C552 + (zAB * C502);
    gx[42] += (cnst1596 * C84) - (cnst1596 * C147);
    const double C519 = -(((C1906 * C3875) + C3862) * cnst1);
    gx[5] += cnst0 * (C519 + (yAB * C667));
    const double C436 = -(((C1722 * C3874) + C3850) * cnst1);
    const double C49 = (xAB * C436) - (((C1721 * C3874) + C3849) * cnst1);
    const double C511 =
        ((C1952 * cnst1) - ((C1907 * C3874) * cnst1)) - ((C1953 * p) * cnst1);
    const double C112 = C510 + (xAB * C511);
    gx[37] += (cnst1596 * C49) - (cnst1596 * C112);
    const double C63 = C453 + (yAB * C427);
    const double C1995 =
        ((C6654 - cnst244) * cnst2) -
        (((C1919 * C3847) * cnst2) + ((C4177 * C6905) * cnst27));
    const double cnst1660 = (C1995 * de) * cnst1;
    const double C126 =
        ((cnst1660 - ((C1953 * C3873) * cnst1)) - C3881) + (yAB * C502);
    gx[39] += (cnst1596 * C63) - (cnst1596 * C126);
    const double C937 =
        ((cnst1598 - ((C2624 * C3874) * cnst1)) + (C2669 * cnst1)) -
        ((C2670 * p) * cnst1);
    const double C156 = C986 + (zAB * C937);
    const double C862 = (cnst1605 - ((C2443 * C3874) * cnst1)) - C3924;
    const double C93 = C911 + (zAB * C862);
    gy[43] += (cnst1596 * C93) - (cnst1596 * C156);
    const double C895 = -(((C2490 * C3875) + C3902) * cnst1);
    gy[2] += cnst0 * (C895 + (xAB * C1093));
    const double C928 = -(((C2624 * C3873) + C3906) * cnst1);
    const double C107 = C927 + (xAB * C928);
    const double C853 =
        ((C2460 * cnst1) - ((C2443 * C3873) * cnst1)) - ((C2444 * p) * cnst1);
    const double C2445 =
        ((3 * (C2443 - cnst802)) * cnst125) -
        (((C2444 * C3844) * cnst2) + ((C4863 * C6500) * cnst65));
    const double C44 =
        (((3 * C3900) - ((C2444 * C3873) * cnst1)) - ((C2445 * p) * cnst1)) +
        (xAB * C853);
    gy[36] += (cnst1596 * C44) - (cnst1596 * C107);
    const double C114 = C936 + (xAB * C937);
    const double C1717 =
        ((C6621 - cnst437) * cnst2) -
        (((C1735 * C3844) * cnst2) + ((C3985 * C6903) * cnst27));
    const double cnst1721 = (C1717 * de) * cnst1;
    const double C51 =
        ((cnst1721 - ((C2444 * C3874) * cnst1)) - C3923) + (xAB * C862);
    gy[37] += (cnst1596 * C51) - (cnst1596 * C114);
    const double C128 = (yAB * C928) - (((C2670 * C3873) + C3907) * cnst1);
    const double C65 = C879 + (yAB * C853);
    gy[39] += (cnst1596 * C65) - (cnst1596 * C128);
    const double C81 = C1321 + (yAB * C1297);
    const double C144 =
        ((cnst1660 - ((C3377 * C3875) * cnst1)) - C3971) + (yAB * C1372);
    gz[41] += (cnst1596 * C81) - (cnst1596 * C144);
    const double C1363 =
        ((C3376 * cnst1) - ((C3331 * C3874) * cnst1)) - ((C3377 * p) * cnst1);
    const double C3436 = (3 * cnst1443) - (((C3377 * C3847) * cnst2) +
                                           ((C5863 * C6504) * cnst65));
    const double C137 =
        (((3 * C3946) - ((C3377 * C3874) * cnst1)) - ((C3436 * p) * cnst1)) +
        (yAB * C1363);
    const double C1288 = -(((C3150 * C3874) + C3937) * cnst1);
    const double C74 = C1313 + (yAB * C1288);
    gz[40] += (cnst1596 * C74) - (cnst1596 * C137);
    const double C1354 = -(((C3331 * C3873) + C3947) * cnst1);
    const double C109 = C1353 + (xAB * C1354);
    const double C1279 =
        ((C3167 * cnst1) - ((C3150 * C3873) * cnst1)) - ((C3151 * p) * cnst1);
    const double C3152 =
        ((3 * (C3150 - cnst480)) * cnst125) -
        (((C3151 * C3844) * cnst2) + ((C5686 * C6500) * cnst65));
    const double C46 =
        (((3 * C3941) - ((C3151 * C3873) * cnst1)) - ((C3152 * p) * cnst1)) +
        (xAB * C1279);
    gz[36] += (cnst1596 * C46) - (cnst1596 * C109);
    const double C116 = C1362 + (xAB * C1363);
    const double C53 = (xAB * C1288) - (((C3151 * C3874) + C3936) * cnst1);
    gz[37] += (cnst1596 * C53) - (cnst1596 * C116);
    const double C130 = (yAB * C1354) - (((C3377 * C3873) + C3948) * cnst1);
    const double C67 = C1305 + (yAB * C1279);
    gz[39] += (cnst1596 * C67) - (cnst1596 * C130);
    const double C123 = C1371 + (xAB * C1372);
    const double C60 =
        ((cnst1721 - ((C3151 * C3875) * cnst1)) - C3964) + (xAB * C1297);
    gz[38] += (cnst1596 * C60) - (cnst1596 * C123);
    const double C520 = -(((C1907 * C3875) + C3863) * cnst1);
    const double C161 = C568 + (zAB * C520);
    const double C445 = -(((C1722 * C3875) + C3854) * cnst1);
    const double C98 = C493 + (zAB * C445);
    gx[44] += (cnst1596 * C98) - (cnst1596 * C161);
    const double C2013 = (3 * cnst1521) - (((C1953 * C3847) * cnst2) +
                                           ((C4208 * C6504) * cnst65));
    const double C133 =
        (((3 * C3879) - ((C1953 * C3874) * cnst1)) - ((C2013 * p) * cnst1)) +
        (yAB * C511);
    const double C70 = C461 + (yAB * C436);
    gx[40] += (cnst1596 * C70) - (cnst1596 * C133);
    const double C871 = -(((C2443 * C3875) + C3898) * cnst1);
    const double C100 = C919 + (zAB * C871);
    const double C946 = -(((C2624 * C3875) + C3909) * cnst1);
    const double C163 = C994 + (zAB * C946);
    gy[44] += (cnst1596 * C100) - (cnst1596 * C163);
    const double C88 = C1329 + (zAB * C1279);
    const double C151 = C1404 + (zAB * C1354);
    gz[42] += (cnst1596 * C88) - (cnst1596 * C151);
    const double C158 = C1412 + (zAB * C1363);
    const double C95 = C1337 + (zAB * C1288);
    gz[43] += (cnst1596 * C95) - (cnst1596 * C158);
    const double C140 = (yAB * C520) - (((C1953 * C3875) + C3864) * cnst1);
    const double C77 = C469 + (yAB * C445);
    gx[41] += (cnst1596 * C77) - (cnst1596 * C140);
    const double C154 = C560 + (zAB * C511);
    const double C91 = C485 + (zAB * C436);
    gx[43] += (cnst1596 * C91) - (cnst1596 * C154);
    const double C58 = (xAB * C871) - (((C2444 * C3875) + C3897) * cnst1);
    const double C121 = C945 + (xAB * C946);
    gy[38] += (cnst1596 * C58) - (cnst1596 * C121);
    const double C86 = C903 + (zAB * C853);
    const double C149 = C978 + (zAB * C928);
    gy[42] += (cnst1596 * C86) - (cnst1596 * C149);
    const double C105 = C501 + (xAB * C502);
    const double C1723 =
        ((C6540 - ((C1721 * C3844) * cnst2)) - ((C4024 * C6500) * cnst65)) +
        ((3 * (C1722 - cnst609)) * cnst125);
    const double C426 = ((cnst1721 - ((C1721 * C3873) * cnst1)) + (3 * C3876)) -
                        ((C1723 * p) * cnst1);
    const double C40 = C426 + (xAB * C427);
    gx[36] += (cnst1596 * C40) - (cnst1596 * C105);
    const double C72 = C887 + (yAB * C862);
    const double C2729 =
        ((C6547 - ((C2670 * C3847) * cnst2)) - ((C5041 * C6504) * cnst65)) +
        (3 * cnst811);
    const double C962 = ((cnst1660 - ((C2670 * C3874) * cnst1)) + (3 * C3905)) -
                        ((C2729 * p) * cnst1);
    const double C135 = C962 + (yAB * C937);
    gy[40] += (cnst1596 * C72) - (cnst1596 * C135);
    const double C56 = (xAB * C445) - (((C1721 * C3875) + C3853) * cnst1);
    const double C119 = C519 + (xAB * C520);
    gx[38] += (cnst1596 * C56) - (cnst1596 * C119);
    const double C142 = (yAB * C946) - (((C2670 * C3875) + C3910) * cnst1);
    const double C79 = C895 + (yAB * C871);
    gy[41] += (cnst1596 * C79) - (cnst1596 * C142);
    const double cnst1933 = (C2102 * de) * cnst1;
    const double C1447 =
        ((cnst1933 - ((C3510 * C3875) * cnst1)) + (C3585 * cnst1)) -
        ((C3586 * p) * cnst1);
    gz[23] += ((-(0.5 * C81)) - (0.5 * C144)) + (C1471 + (yAB * C1447));
    const double C2222 =
        ((C6679 - cnst45) * cnst2) -
        (((C2102 * C3851) * cnst2) + ((C4326 * C6906) * cnst27));
    const double cnst1955 = (C2222 * de) * cnst1;
    const double C3672 =
        ((C6550 - ((C3586 * C3851) * cnst2)) - ((C6035 * C6505) * cnst65)) +
        (3 * C6591);
    const double C1495 =
        ((cnst1955 - ((C3586 * C3875) * cnst1)) + (3 * C3954)) -
        ((C3672 * p) * cnst1);
    gz[26] += ((-(0.5 * C102)) - (0.5 * C165)) + (C1495 + (zAB * C1447));
    const double C586 = -(((C2090 * C3874) + C3869) * cnst1);
    gx[19] += ((-(0.5 * C49)) - (0.5 * C112)) + (C585 + (xAB * C586));
    const double C577 = (cnst1933 - ((C2090 * C3873) * cnst1)) - C3885;
    gx[21] += ((-(0.5 * C63)) - (0.5 * C126)) + (C603 + (yAB * C577));
    gx[24] += ((-(0.5 * C84)) - (0.5 * C147)) +
              (((cnst1955 - ((C2166 * C3873) * cnst1)) - C3886) + (zAB * C577));
    const double C1012 = (cnst1933 - ((C2803 * C3874) * cnst1)) - C3930;
    gy[22] += ((-(0.5 * C72)) - (0.5 * C135)) + (C1037 + (yAB * C1012));
    const double C595 =
        ((C2165 * cnst1) - ((C2090 * C3875) * cnst1)) - ((C2166 * p) * cnst1);
    gx[20] += ((-(0.5 * C56)) - (0.5 * C119)) + (C594 + (xAB * C595));
    const double C1021 =
        ((C2878 * cnst1) - ((C2803 * C3875) * cnst1)) - ((C2879 * p) * cnst1);
    const double cnst2033 = ((3 * C6587) - (((C2879 * C3851) * cnst2) +
                                            ((C5213 * C6505) * cnst65))) *
                            p;
    const double C226 =
        (((3 * C3913) - ((C2879 * C3875) * cnst1)) - (cnst2033 * cnst1)) +
        (zAB * C1021);
    gy[26] += ((-(0.5 * C100)) - (0.5 * C163)) + C226;
    gy[25] +=
        ((-(0.5 * C93)) - (0.5 * C156)) +
        (((cnst1955 - ((C2879 * C3874) * cnst1)) - C3931) + (zAB * C1012));
    const double C1003 = -(((C2803 * C3873) + C3914) * cnst1);
    gy[18] += ((-(0.5 * C44)) - (0.5 * C107)) + (C1002 + (xAB * C1003));
    gy[19] += ((-(0.5 * C51)) - (0.5 * C114)) + (C1011 + (xAB * C1012));
    gy[21] += ((-(0.5 * C65)) - (0.5 * C128)) + (C1029 + (yAB * C1003));
    gy[20] += ((-(0.5 * C58)) - (0.5 * C121)) + (C1020 + (xAB * C1021));
    gy[24] += ((-(0.5 * C86)) - (0.5 * C149)) +
              ((zAB * C1003) - (((C2879 * C3873) + C3917) * cnst1));
    const double C1438 = -(((C3510 * C3874) + C3957) * cnst1);
    gz[22] += ((-(0.5 * C74)) - (0.5 * C137)) + (C1463 + (yAB * C1438));
    const double C1429 = -(((C3510 * C3873) + C3955) * cnst1);
    gz[18] += ((-(0.5 * C46)) - (0.5 * C109)) + (C1428 + (xAB * C1429));
    gz[19] += ((-(0.5 * C53)) - (0.5 * C116)) + (C1437 + (xAB * C1438));
    gz[21] += ((-(0.5 * C67)) - (0.5 * C130)) + (C1455 + (yAB * C1429));
    gz[20] += ((-(0.5 * C60)) - (0.5 * C123)) + (C1446 + (xAB * C1447));
    gz[24] += ((-(0.5 * C88)) - (0.5 * C151)) +
              ((zAB * C1429) - (((C3586 * C3873) + C3958) * cnst1));
    const double cnst2128 = ((3 * C6573) - (((C2166 * C3851) * cnst2) +
                                            ((C4384 * C6505) * cnst65))) *
                            p;
    const double C224 =
        (((3 * C3884) - ((C2166 * C3875) * cnst1)) - (cnst2128 * cnst1)) +
        (zAB * C595);
    gx[26] += ((-(0.5 * C98)) - (0.5 * C161)) + C224;
    gx[22] += ((-(0.5 * C70)) - (0.5 * C133)) + (C611 + (yAB * C586));
    gz[25] += ((-(0.5 * C95)) - (0.5 * C158)) +
              ((zAB * C1438) - (((C3586 * C3874) + C3959) * cnst1));
    gx[23] += ((-(0.5 * C77)) - (0.5 * C140)) + (C619 + (yAB * C595));
    gx[25] += ((-(0.5 * C91)) - (0.5 * C154)) +
              ((zAB * C586) - (((C2166 * C3874) + C3871) * cnst1));
    gx[18] += ((-(0.5 * C40)) - (0.5 * C105)) + (C576 + (xAB * C577));
    gy[23] += ((-(0.5 * C79)) - (0.5 * C142)) + (C1045 + (yAB * C1021));
}
