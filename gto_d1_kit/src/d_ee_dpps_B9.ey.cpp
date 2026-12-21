/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2011_2(const double ae,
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
    const double zCD = zC - zD;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C30792 = be * yAB;
    const double C30998 = p * q;
    const double C30999 = p + q;
    const double cnst3 = 1 / (C30998 * (std::sqrt(C30999)));
    const double C33667 = std::pow(Pi, 2.5);
    const double C33717 = 4 * C33667;
    const double xAB = xA - xB;
    const double C33665 = bs[0];
    const double cnst5 = 1 / q;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst11 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst11);
    const double C33666 = ae * be;
    const double zAB = zA - zB;
    const double kab = std::exp(
        (-((C33666 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C33763 = kcd * (kab * C33666);
    const double C33791 = C33665 * C33763;
    const double C33664 = C30999 * p;
    const double cnst20 = 1 / C33664;
    const double C33649 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst5);
    const double C33662 = bs[1];
    const double C33647 = C30998 * be;
    const double C33762 = kcd * (kab * C33647);
    const double C33790 = C33662 * C33762;
    const double cnst31 =
        ((((C33649 * C33790) * cnst20) - ((xAB * C33791) * cnst2)) * C33717) *
        cnst3;
    const double C27701 = -cnst31;
    const double C33655 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst5);
    const double C33794 = C33662 * C33763;
    const double C33676 = bs[2];
    const double C33793 = C33676 * C33762;
    const double cnst46 =
        ((((C33649 * C33793) * cnst20) - ((xAB * C33794) * cnst2)) * C33717) *
        cnst3;
    const double C31004 = -cnst46;
    const double C33700 = (C31004 * C30998) * cnst20;
    const double C27076 = -(((C27701 * C30792) * cnst2) + (C33655 * C33700));
    const double C30813 = C27076 * cnst1;
    const double C30797 = be * zAB;
    const double C30844 = C30797 + (de * zCD);
    const double C33657 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst5);
    const double C27264 = -(((C27701 * C30797) * cnst2) + (C33657 * C33700));
    const double C33797 = C33676 * C33763;
    const double C33681 = bs[3];
    const double C33796 = C33681 * C33762;
    const double cnst69 =
        ((((C33649 * C33796) * cnst20) - ((xAB * C33797) * cnst2)) * C33717) *
        cnst3;
    const double C31518 = -cnst69;
    const double C33731 = (C31518 * C30998) * cnst20;
    const double C31152 = -(((C31004 * C30797) * cnst2) + (C33657 * C33731));
    const double cnst73 = (C31152 * C30998) * cnst20;
    const double C27569 = -(((C27264 * C30792) * cnst2) + (C33655 * cnst73));
    const double C30840 = C27569 * cnst5;
    const double C33651 = 2 * p;
    const double cnst78 = 1 / C33651;
    const double C33789 = (C27701 - C33700) * cnst78;
    const double C27155 =
        C33789 - (((C27264 * C30797) * cnst2) + (C33657 * cnst73));
    const double C33795 = (C31004 - C33731) * cnst78;
    const double C33800 = C33681 * C33763;
    const double C33684 = bs[4];
    const double C33799 = C33684 * C33762;
    const double cnst95 =
        ((((C33649 * C33799) * cnst20) - ((xAB * C33800) * cnst2)) * C33717) *
        cnst3;
    const double C31754 = -cnst95;
    const double C33740 = (C31754 * C30998) * cnst20;
    const double C31599 = -(((C31518 * C30797) * cnst2) + (C33657 * C33740));
    const double cnst99 = (C31599 * C30998) * cnst20;
    const double C31168 =
        C33795 - (((C31152 * C30797) * cnst2) + (C33657 * cnst99));
    const double C33722 = (C31168 * C30998) * cnst20;
    const double C27219 = -(((C27155 * C30792) * cnst2) + (C33655 * C33722));
    const double C30810 = C27219 * p;
    const double C26001 = (C30813 - (C30844 * C30840)) - (C30810 * cnst5);
    const double C30824 = C27569 * cnst1;
    const double C30835 = C27569 * p;
    const double C27108 = -(((C27076 * C30844) + C30835) * cnst5);
    const double C30814 = C27108 * cnst1;
    const double C33705 = C33655 * C30998;
    const double C33706 = C33657 * C30998;
    const double C33798 = (C31518 - C33740) * cnst78;
    const double C33802 = C33684 * C33763;
    const double C33801 = (bs[5]) * C33762;
    const double cnst124 =
        ((((C33649 * C33801) * cnst20) - ((xAB * C33802) * cnst2)) * C33717) *
        cnst3;
    const double C31851 = -cnst124;
    const double cnst130 =
        (-(((C31754 * C30797) * cnst2) + ((C31851 * C33706) * cnst20))) *
        C33706;
    const double C31675 =
        C33798 - (((C31599 * C30797) * cnst2) + (cnst130 * cnst20));
    const double C31474 =
        ((C31152 - cnst99) * cnst2) -
        (((C31168 * C30797) * cnst2) + ((C31675 * C33706) * cnst20));
    const double C27265 = ((C27264 - cnst73) * cnst2) -
                          (((C27155 * C30797) * cnst2) + (C33657 * C33722));
    const double cnst152 =
        ((-(((C27265 * C30792) * cnst2) + ((C31474 * C33705) * cnst20))) * p) *
        cnst5;
    const double C30811 =
        ((C30840 - ((C27219 * C30844) * cnst5)) - cnst152) * p;
    const double C25269 =
        (((C30814 - ((C26001 * C30844) * cnst5)) + C30824) - (C30811 * cnst5)) +
        (zCD * C26001);
    gx[17] += cnst0 * C25269;
    const double C30820 = C27264 * cnst1;
    const double C30842 = C30792 + (de * yCD);
    const double C31079 = -(((C31004 * C30792) * cnst2) + (C33655 * C33731));
    const double cnst163 = (C31079 * C30998) * cnst20;
    const double C27012 =
        C33789 - (((C27076 * C30792) * cnst2) + (C33655 * cnst163));
    const double C31570 = -(((C31518 * C30792) * cnst2) + (C33655 * C33740));
    const double cnst175 = (C31570 * C30998) * cnst20;
    const double C31095 =
        C33795 - (((C31079 * C30792) * cnst2) + (C33655 * cnst175));
    const double C33721 = (C31095 * C30998) * cnst20;
    const double C27124 = -(((C27012 * C30797) * cnst2) + (C33657 * C33721));
    const double C30805 = C27124 * p;
    const double C25978 = (C30820 - (C30842 * C30840)) - (C30805 * cnst5);
    const double C30825 = C27701 * cnst1;
    const double cnst182 = C27264 * cnst5;
    const double C30807 = C27155 * cnst1;
    const double C27280 = (C30825 - (C30844 * cnst182)) - (C33651 * C30807);
    const double C30822 = C27280 * cnst1;
    const double C30801 = C27012 * cnst1;
    const double C33792 = (C27155 - C33722) * cnst78;
    const double C31443 =
        -(((C31168 * C30792) * cnst2) + ((C31675 * C33705) * cnst20));
    const double C30837 = (C33792 - (((C27219 * C30792) * cnst2) +
                                     ((C31443 * C33705) * cnst20))) *
                          p;
    const double C30856 = C30837 * cnst5;
    const double C30849 =
        (((C30801 - ((C27124 * C30844) * cnst5)) - C30856) * p) * cnst5;
    const double C25993 = (C30822 - ((C26001 * C30842) * cnst5)) - C30849;
    gx[14] += cnst0 * (C25993 + (zCD * C25978));
    gx[16] += cnst0 * (C25993 + (yCD * C26001));
    const double C30821 = (-(((C27264 * C30842) + C30835) * cnst5)) * cnst1;
    const double cnst221 =
        (-(((C31754 * C30792) * cnst2) + ((C31851 * C33705) * cnst20))) *
        C33705;
    const double C31645 =
        C33798 - (((C31570 * C30792) * cnst2) + (cnst221 * cnst20));
    const double C31384 =
        ((C31079 - cnst175) * cnst2) -
        (((C31095 * C30792) * cnst2) + ((C31645 * C33705) * cnst20));
    const double C27077 = ((C27076 - cnst163) * cnst2) -
                          (((C27012 * C30792) * cnst2) + (C33655 * C33721));
    const double C30836 =
        (-(((C27077 * C30797) * cnst2) + ((C31384 * C33706) * cnst20))) * p;
    const double cnst244 =
        (((C30840 - ((C27124 * C30842) * cnst5)) - (C30836 * cnst5)) * p) *
        cnst5;
    const double C23933 =
        (((C30821 - ((C25978 * C30842) * cnst5)) + C30824) - cnst244) +
        (yCD * C25978);
    gx[13] += cnst0 * C23933;
    const double C30789 = be * xAB;
    const double cnst251 =
        ((((C33655 * C33790) * cnst20) - ((yAB * C33791) * cnst2)) * C33717) *
        cnst3;
    const double C29008 = -cnst251;
    const double cnst260 =
        ((((C33655 * C33793) * cnst20) - ((yAB * C33794) * cnst2)) * C33717) *
        cnst3;
    const double C31902 = -cnst260;
    const double C33743 = (C31902 * C30998) * cnst20;
    const double C28217 = -(((C29008 * C30789) * cnst2) + (C33649 * C33743));
    const double C30881 = C28217 * cnst1;
    const double C28585 = -(((C29008 * C30797) * cnst2) + (C33657 * C33743));
    const double cnst277 =
        ((((C33655 * C33796) * cnst20) - ((yAB * C33797) * cnst2)) * C33717) *
        cnst3;
    const double C32409 = -cnst277;
    const double C33746 = (C32409 * C30998) * cnst20;
    const double C32047 = -(((C31902 * C30797) * cnst2) + (C33657 * C33746));
    const double cnst281 = (C32047 * C30998) * cnst20;
    const double C28749 = -(((C28585 * C30789) * cnst2) + (C33649 * cnst281));
    const double C30905 = C28749 * cnst5;
    const double C33803 = (C29008 - C33743) * cnst78;
    const double C28479 =
        C33803 - (((C28585 * C30797) * cnst2) + (C33657 * cnst281));
    const double C33805 = (C31902 - C33746) * cnst78;
    const double cnst302 =
        ((((C33655 * C33799) * cnst20) - ((yAB * C33800) * cnst2)) * C33717) *
        cnst3;
    const double C32635 = -cnst302;
    const double C33749 = (C32635 * C30998) * cnst20;
    const double C32483 = -(((C32409 * C30797) * cnst2) + (C33657 * C33749));
    const double cnst306 = (C32483 * C30998) * cnst20;
    const double C32062 =
        C33805 - (((C32047 * C30797) * cnst2) + (C33657 * cnst306));
    const double C33745 = (C32062 * C30998) * cnst20;
    const double C28495 = -(((C28479 * C30789) * cnst2) + (C33649 * C33745));
    const double C30874 = C28495 * p;
    const double C26346 = (C30881 - (C30844 * C30905)) - (C30874 * cnst5);
    const double C30885 = C28749 * cnst1;
    const double C30894 = C28749 * p;
    const double C28249 = -(((C28217 * C30844) + C30894) * cnst5);
    const double C30882 = C28249 * cnst1;
    const double C33699 = C33649 * C30998;
    const double C33806 = (C32409 - C33749) * cnst78;
    const double cnst331 =
        ((((C33655 * C33801) * cnst20) - ((yAB * C33802) * cnst2)) * C33717) *
        cnst3;
    const double C32731 = -cnst331;
    const double cnst337 =
        (-(((C32635 * C30797) * cnst2) + ((C32731 * C33706) * cnst20))) *
        C33706;
    const double C32557 =
        C33806 - (((C32483 * C30797) * cnst2) + (cnst337 * cnst20));
    const double C32359 =
        ((C32047 - cnst306) * cnst2) -
        (((C32062 * C30797) * cnst2) + ((C32557 * C33706) * cnst20));
    const double C28586 = ((C28585 - cnst281) * cnst2) -
                          (((C28479 * C30797) * cnst2) + (C33657 * C33745));
    const double cnst359 =
        ((-(((C28586 * C30789) * cnst2) + ((C32359 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30875 =
        ((C30905 - ((C28495 * C30844) * cnst5)) - cnst359) * p;
    const double C22374 =
        (((C30882 - ((C26346 * C30844) * cnst5)) + C30885) - (C30875 * cnst5)) +
        (zCD * C26346);
    gy[35] += cnst0 * C22374;
    const double C30886 = C28585 * cnst1;
    const double C30841 = C30789 + (de * xCD);
    const double C31903 = -(((C31902 * C30789) * cnst2) + (C33649 * C33746));
    const double cnst370 = (C31903 * C30998) * cnst20;
    const double C28201 =
        C33803 - (((C28217 * C30789) * cnst2) + (C33649 * cnst370));
    const double C32424 = -(((C32409 * C30789) * cnst2) + (C33649 * C33749));
    const double cnst382 = (C32424 * C30998) * cnst20;
    const double C31932 =
        C33805 - (((C31903 * C30789) * cnst2) + (C33649 * cnst382));
    const double cnst386 = (C31932 * C30998) * cnst20;
    const double C28310 = -(((C28201 * C30797) * cnst2) + (C33657 * cnst386));
    const double C30865 = C28310 * p;
    const double C26299 = (C30886 - (C30841 * C30905)) - (C30865 * cnst5);
    const double C30891 = C29008 * cnst1;
    const double cnst391 = C28585 * cnst5;
    const double C30873 = C28479 * cnst1;
    const double C28601 = (C30891 - (C30844 * cnst391)) - (C33651 * C30873);
    const double C30888 = C28601 * cnst1;
    const double C30861 = C28201 * cnst1;
    const double C33804 = (C28479 - C33745) * cnst78;
    const double cnst406 =
        (-(((C32062 * C30789) * cnst2) + ((C32557 * C33699) * cnst20))) *
        C33699;
    const double C30917 =
        ((C33804 - (((C28495 * C30789) * cnst2) + (cnst406 * cnst20))) * p) *
        cnst5;
    const double C30910 =
        (((C30861 - ((C28310 * C30844) * cnst5)) - C30917) * p) * cnst5;
    const double C26315 = (C30888 - ((C26346 * C30841) * cnst5)) - C30910;
    gy[29] += cnst0 * (C26315 + (zCD * C26299));
    gy[33] += cnst0 * (C26315 + (xCD * C26346));
    const double cnst419 = ((-(((C28585 * C30841) + C30894) * cnst5)) * cnst1) -
                           ((C26299 * C30841) * cnst5);
    const double cnst431 =
        (-(((C32635 * C30789) * cnst2) + ((C32731 * C33699) * cnst20))) *
        C33699;
    const double C32513 =
        C33806 - (((C32424 * C30789) * cnst2) + (cnst431 * cnst20));
    const double C32183 =
        ((C31903 - cnst382) * cnst2) -
        (((C31932 * C30789) * cnst2) + ((C32513 * C33699) * cnst20));
    const double C28218 = ((C28217 - cnst370) * cnst2) -
                          (((C28201 * C30789) * cnst2) + (C33649 * cnst386));
    const double C30895 =
        (-(((C28218 * C30797) * cnst2) + ((C32183 * C33706) * cnst20))) * p;
    const double cnst454 =
        (((C30905 - ((C28310 * C30841) * cnst5)) - (C30895 * cnst5)) * p) *
        cnst5;
    gy[27] += cnst0 * (((cnst419 + C30885) - cnst454) + (xCD * C26299));
    const double cnst461 =
        ((((C33657 * C33790) * cnst20) - ((zAB * C33791) * cnst2)) * C33717) *
        cnst3;
    const double C30310 = -cnst461;
    const double cnst470 =
        ((((C33657 * C33793) * cnst20) - ((zAB * C33794) * cnst2)) * C33717) *
        cnst3;
    const double C32782 = -cnst470;
    const double C33750 = (C32782 * C30998) * cnst20;
    const double C29519 = -(((C30310 * C30789) * cnst2) + (C33649 * C33750));
    const double C30945 = C29519 * cnst1;
    const double C29703 = -(((C30310 * C30792) * cnst2) + (C33655 * C33750));
    const double cnst487 =
        ((((C33657 * C33796) * cnst20) - ((zAB * C33797) * cnst2)) * C33717) *
        cnst3;
    const double C33288 = -cnst487;
    const double C33753 = (C33288 * C30998) * cnst20;
    const double C32855 = -(((C32782 * C30792) * cnst2) + (C33655 * C33753));
    const double cnst491 = (C32855 * C30998) * cnst20;
    const double C29920 = -(((C29703 * C30789) * cnst2) + (C33649 * cnst491));
    const double C30963 = C29920 * cnst5;
    const double C33807 = (C30310 - C33750) * cnst78;
    const double C29642 =
        C33807 - (((C29703 * C30792) * cnst2) + (C33655 * cnst491));
    const double C33809 = (C32782 - C33753) * cnst78;
    const double cnst512 =
        ((((C33657 * C33799) * cnst20) - ((zAB * C33800) * cnst2)) * C33717) *
        cnst3;
    const double C33512 = -cnst512;
    const double C33754 = (C33512 * C30998) * cnst20;
    const double C33332 = -(((C33288 * C30792) * cnst2) + (C33655 * C33754));
    const double cnst516 = (C33332 * C30998) * cnst20;
    const double C32870 =
        C33809 - (((C32855 * C30792) * cnst2) + (C33655 * cnst516));
    const double C33751 = (C32870 * C30998) * cnst20;
    const double C29658 = -(((C29642 * C30789) * cnst2) + (C33649 * C33751));
    const double C30932 = C29658 * p;
    const double C26668 = (C30945 - (C30842 * C30963)) - (C30932 * cnst5);
    const double C30942 = C29920 * cnst1;
    const double C30956 = C29920 * p;
    const double C29535 = -(((C29519 * C30842) + C30956) * cnst5);
    const double C33810 = (C33288 - C33754) * cnst78;
    const double cnst542 =
        ((((C33657 * C33801) * cnst20) - ((zAB * C33802) * cnst2)) * C33717) *
        cnst3;
    const double C33608 = -cnst542;
    const double cnst548 =
        (-(((C33512 * C30792) * cnst2) + ((C33608 * C33705) * cnst20))) *
        C33705;
    const double C33405 =
        C33810 - (((C33332 * C30792) * cnst2) + (cnst548 * cnst20));
    const double C33151 =
        ((C32855 - cnst516) * cnst2) -
        (((C32870 * C30792) * cnst2) + ((C33405 * C33705) * cnst20));
    const double C29704 = ((C29703 - cnst491) * cnst2) -
                          (((C29642 * C30792) * cnst2) + (C33655 * C33751));
    const double cnst570 =
        ((-(((C29704 * C30789) * cnst2) + ((C33151 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30933 =
        ((C30963 - ((C29658 * C30842) * cnst5)) - cnst570) * p;
    const double C26675 =
        (((C29535 * cnst1) - ((C26668 * C30842) * cnst5)) + C30942) -
        (C30933 * cnst5);
    gz[4] += cnst0 * (C26675 + (yCD * C26668));
    const double C30943 = C29703 * cnst1;
    const double C32783 = -(((C32782 * C30789) * cnst2) + (C33649 * C33753));
    const double cnst581 = (C32783 * C30998) * cnst20;
    const double C29503 =
        C33807 - (((C29519 * C30789) * cnst2) + (C33649 * cnst581));
    const double C33303 = -(((C33288 * C30789) * cnst2) + (C33649 * C33754));
    const double cnst593 = (C33303 * C30998) * cnst20;
    const double C32812 =
        C33809 - (((C32783 * C30789) * cnst2) + (C33649 * cnst593));
    const double cnst597 = (C32812 * C30998) * cnst20;
    const double C29567 = -(((C29503 * C30792) * cnst2) + (C33655 * cnst597));
    const double C30926 = C29567 * p;
    const double C26644 = (C30943 - (C30841 * C30963)) - (C30926 * cnst5);
    const double C30955 = C30310 * cnst1;
    const double cnst602 = C29703 * cnst5;
    const double C30931 = C29642 * cnst1;
    const double C29719 = (C30955 - (C30842 * cnst602)) - (C33651 * C30931);
    const double C30925 = C29503 * cnst1;
    const double cnst613 = (C29642 - C33751) * cnst78;
    const double cnst619 =
        (-(((C32870 * C30789) * cnst2) + ((C33405 * C33699) * cnst20))) *
        C33699;
    const double C30977 =
        ((cnst613 - (((C29658 * C30789) * cnst2) + (cnst619 * cnst20))) * p) *
        cnst5;
    const double C30971 =
        (((C30925 - ((C29567 * C30842) * cnst5)) - C30977) * p) * cnst5;
    const double C26652 =
        ((C29719 * cnst1) - ((C26668 * C30841) * cnst5)) - C30971;
    gz[1] += cnst0 * (C26652 + (yCD * C26644));
    gz[3] += cnst0 * (C26652 + (xCD * C26668));
    const double cnst632 = ((-(((C29703 * C30841) + C30956) * cnst5)) * cnst1) -
                           ((C26644 * C30841) * cnst5);
    const double cnst644 =
        (-(((C33512 * C30789) * cnst2) + ((C33608 * C33699) * cnst20))) *
        C33699;
    const double C33390 =
        C33810 - (((C33303 * C30789) * cnst2) + (cnst644 * cnst20));
    const double C33063 =
        ((C32783 - cnst593) * cnst2) -
        (((C32812 * C30789) * cnst2) + ((C33390 * C33699) * cnst20));
    const double C29520 = ((C29519 - cnst581) * cnst2) -
                          (((C29503 * C30789) * cnst2) + (C33649 * cnst597));
    const double C30957 =
        (-(((C29520 * C30792) * cnst2) + ((C33063 * C33705) * cnst20))) * p;
    const double cnst667 =
        (((C30963 - ((C29567 * C30841) * cnst5)) - (C30957 * cnst5)) * p) *
        cnst5;
    gz[0] += cnst0 * (((cnst632 + C30942) - cnst667) + (xCD * C26644));
    const double cnst669 = 1 / (p * C33664);
    const double cnst670 = 2 * ((C33667 * kab) * kcd);
    const double C31017 = (cnst670 * C33662) * cnst3;
    const double C33756 = (C31017 * C33647) * cnst669;
    const double C31016 = (cnst670 * C33665) * cnst3;
    const double C33701 = (C31016 * be) * cnst2;
    const double C28401 =
        ((C33701 - ((C29008 * C30792) * cnst2)) - C33756) - (C33655 * C33743);
    const double C31514 = (cnst670 * C33676) * cnst3;
    const double C33770 = (C31514 * C33647) * cnst669;
    const double C33729 = (C31017 * be) * cnst2;
    const double C31975 =
        ((C33729 - ((C31902 * C30792) * cnst2)) - C33770) - (C33655 * C33746);
    const double cnst686 = (C31975 * C30998) * cnst20;
    const double C28618 = -(((C28401 * C30789) * cnst2) + (C33649 * cnst686));
    const double C33738 = (C31514 * be) * cnst2;
    const double cnst692 = 1 / C30999;
    const double C31750 = (cnst670 * C33681) * cnst3;
    const double C34286 = (C31750 * q) * cnst692;
    const double C32494 = -((zAB * C33738) + (C33657 * C34286));
    const double C33782 = (C32494 * C33647) * cnst669;
    const double C34285 = (C31514 * q) * cnst692;
    const double C31253 = -((zAB * C33729) + (C33657 * C34285));
    const double C33747 = (C31253 * be) * cnst2;
    const double cnst703 = (((C33747 - ((C32047 * C30792) * cnst2)) - C33782) -
                            (C33655 * cnst306)) *
                           C33699;
    const double C33761 = (C31253 * C33647) * cnst669;
    const double C34279 = (C31017 * q) * cnst692;
    const double C28095 = -((zAB * C33701) + (C33657 * C34279));
    const double C33661 = C28095 * be;
    const double C33713 = C33661 * cnst2;
    const double C28880 =
        ((C33713 - ((C28585 * C30792) * cnst2)) - C33761) - (C33655 * cnst281);
    const double C28718 = -(((C28880 * C30789) * cnst2) + (cnst703 * cnst20));
    const double C30883 = C28718 * p;
    const double C26277 = -(((C28618 * C30844) + C30883) * cnst5);
    const double C30878 = C28618 * cnst1;
    const double C34293 = (C31514 - C34286) * cnst78;
    const double C34282 = C33657 * q;
    const double C31847 = (cnst670 * C33684) * cnst3;
    const double C33741 = (C31750 * be) * cnst2;
    const double C33580 = -((zAB * C33741) + ((C31847 * C34282) * cnst692));
    const double cnst735 = (C32494 * be) * cnst2;
    const double C31671 =
        C34293 - ((zAB * cnst735) + ((C33580 * C34282) * cnst692));
    const double C33774 = (C31671 * C33647) * cnst669;
    const double C34292 = (C31017 - C34285) * cnst78;
    const double cnst740 = (C32494 * q) * cnst692;
    const double C31164 = C34292 - ((zAB * C33747) + (C33657 * cnst740));
    const double C33736 = (C31164 * be) * cnst2;
    const double C32330 = ((C33736 - ((C32062 * C30792) * cnst2)) - C33774) -
                          ((C32557 * C33705) * cnst20);
    const double C33759 = (C31164 * C33647) * cnst669;
    const double C34291 = (C31016 - C34279) * cnst78;
    const double cnst752 = (C31253 * q) * cnst692;
    const double C27168 = C34291 - ((zAB * C33713) + (C33657 * cnst752));
    const double C33659 = C27168 * be;
    const double C33709 = C33659 * cnst2;
    const double C28540 =
        ((C33709 - ((C28479 * C30792) * cnst2)) - C33759) - (C33655 * C33745);
    const double C30919 =
        ((-(((C28540 * C30789) * cnst2) + ((C32330 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30884 = ((C30878 - ((C28718 * C30844) * cnst5)) - C30919) * p;
    const double C30914 = C30884 * cnst5;
    gy[8] += cnst0 * (((C30878 - ((C26277 * C30844) * cnst5)) - C30914) +
                      (zCD * C26277));
    const double C27447 = -((xAB * C33713) + (C33649 * cnst752));
    const double cnst766 = (C27447 * be) * cnst5;
    const double C26323 = (cnst766 - (C30842 * C30905)) - (C30883 * cnst5);
    const double C27697 = -((xAB * C33701) + (C33649 * C34279));
    const double C33992 = C27697 * cnst1;
    const double C34280 = C33649 * q;
    const double C27949 = -((xAB * C33709) + ((C31164 * C34280) * cnst692));
    const double C33984 = C27949 * p;
    const double cnst783 =
        (((C33992 - ((C27447 * C30844) * cnst5)) - (C33984 * cnst5)) * be) *
        cnst5;
    const double C26338 = (cnst783 - ((C26346 * C30842) * cnst5)) - C30914;
    gy[32] += cnst0 * (C26338 + (zCD * C26323));
    gy[34] += cnst0 * (C26338 + (yCD * C26346));
    const double cnst789 = C27697 * be;
    const double cnst790 = cnst789 * cnst5;
    const double cnst791 = C29519 * cnst5;
    const double C29887 =
        ((C33701 - ((C30310 * C30797) * cnst2)) - C33756) - (C33657 * C33750);
    const double C32927 =
        ((C33729 - ((C32782 * C30797) * cnst2)) - C33770) - (C33657 * C33753);
    const double cnst807 = (C32927 * C30998) * cnst20;
    const double C30051 = -(((C29887 * C30789) * cnst2) + (C33649 * cnst807));
    const double C30958 = C30051 * p;
    const double C29551 = (cnst790 - (C30844 * cnst791)) - (C30958 * cnst5);
    const double C30946 = C29551 * cnst1;
    const double C28051 = -((yAB * C33701) + (C33655 * C34279));
    const double C33660 = C28051 * be;
    const double C33711 = C33660 * cnst2;
    const double C31222 = -((yAB * C33729) + (C33655 * C34285));
    const double cnst819 = (C31222 * q) * cnst692;
    const double C27312 = -((xAB * C33711) + (C33649 * cnst819));
    const double cnst823 = (C27312 * be) * cnst5;
    const double C33775 = (C31750 * C33647) * cnst669;
    const double C33361 =
        ((C33738 - ((C33288 * C30797) * cnst2)) - C33775) - (C33657 * C33754);
    const double cnst834 = (C33361 * C30998) * cnst20;
    const double cnst838 =
        ((-(((C32927 * C30792) * cnst2) + (C33655 * cnst834))) * C33699) *
        cnst20;
    const double C30182 = -(((C29887 * C30792) * cnst2) + (C33655 * cnst807));
    const double C30020 = -(((C30182 * C30789) * cnst2) + cnst838);
    const double C30947 = C30020 * p;
    const double C26691 = (cnst823 - (C30844 * C30963)) - (C30947 * cnst5);
    const double cnst851 = (C31222 * be) * cnst2;
    const double C32449 = -((yAB * C33738) + (C33655 * C34286));
    const double cnst857 = (C32449 * q) * cnst692;
    const double C31091 = C34292 - ((yAB * cnst851) + (C33655 * cnst857));
    const double C27025 = C34291 - ((yAB * C33711) + (C33655 * cnst819));
    const double C33658 = C27025 * be;
    const double C33707 = C33658 * cnst2;
    const double C27832 = -((xAB * C33707) + ((C31091 * C34280) * cnst692));
    const double cnst867 = C27832 * be;
    const double cnst868 = cnst867 * cnst5;
    const double C34281 = C33655 * q;
    const double C32689 = -((yAB * C33741) + ((C31847 * C34281) * cnst692));
    const double cnst881 = (C32449 * be) * cnst2;
    const double C31641 =
        C34293 - ((yAB * cnst881) + ((C32689 * C34281) * cnst692));
    const double C33773 = (C31641 * C33647) * cnst669;
    const double C33734 = (C31091 * be) * cnst2;
    const double C33166 = ((C33734 - ((C32870 * C30797) * cnst2)) - C33773) -
                          ((C33405 * C33706) * cnst20);
    const double C33758 = (C31091 * C33647) * cnst669;
    const double C29751 =
        ((C33707 - ((C29642 * C30797) * cnst2)) - C33758) - (C33657 * C33751);
    const double C30980 =
        ((-(((C29751 * C30789) * cnst2) + ((C33166 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30934 =
        ((cnst868 - ((C29658 * C30844) * cnst5)) - C30980) * p;
    const double C26683 =
        (C30946 - ((C26691 * C30842) * cnst5)) - (C30934 * cnst5);
    gz[5] += cnst0 * (C26683 + (zCD * C26668));
    gz[7] += cnst0 * (C26683 + (yCD * C26691));
    const double C26737 = -(((C30051 * C30842) + C30947) * cnst5);
    const double C30949 = C30051 * cnst1;
    const double C30953 = ((C30949 - ((C30020 * C30842) * cnst5)) - C30980) * p;
    const double C21149 =
        ((C30949 - ((C26737 * C30842) * cnst5)) - (C30953 * cnst5)) +
        (yCD * C26737);
    gz[31] += cnst0 * C21149;
    const double cnst912 = C33660 * cnst5;
    const double C30965 = C30182 * p;
    const double C29735 = (cnst912 - (C30844 * cnst602)) - (C30965 * cnst5);
    const double C30944 = C29735 * cnst1;
    const double C30996 = -((xAB * C33729) + (C33649 * C34285));
    const double cnst923 = (C30996 * be) * cnst2;
    const double C31537 = -((xAB * C33738) + (C33649 * C34286));
    const double cnst929 = (C31537 * q) * cnst692;
    const double C31032 = C34292 - ((xAB * cnst923) + (C33649 * cnst929));
    const double cnst934 = cnst789 * cnst2;
    const double cnst937 = (C30996 * q) * cnst692;
    const double C26882 = C34291 - ((xAB * cnst934) + (C33649 * cnst937));
    const double C33653 = C26882 * be;
    const double C33703 = C33653 * cnst2;
    const double C28066 = -((yAB * C33703) + ((C31032 * C34281) * cnst692));
    const double cnst943 = (C28066 * be) * cnst5;
    const double C31794 = -((xAB * C33741) + ((C31847 * C34280) * cnst692));
    const double cnst956 = (C31537 * be) * cnst2;
    const double C31625 =
        C34293 - ((xAB * cnst956) + ((C31794 * C34280) * cnst692));
    const double C33772 = (C31625 * C33647) * cnst669;
    const double C33732 = (C31032 * be) * cnst2;
    const double C33121 = ((C33732 - ((C32812 * C30797) * cnst2)) - C33772) -
                          ((C33390 * C33706) * cnst20);
    const double C33757 = (C31032 * C33647) * cnst669;
    const double C29612 =
        ((C33703 - ((C29503 * C30797) * cnst2)) - C33757) - (C33657 * cnst597);
    const double C30961 =
        (-(((C29612 * C30792) * cnst2) + ((C33121 * C33705) * cnst20))) * p;
    const double C30978 = C30961 * cnst5;
    const double C30928 =
        ((cnst943 - ((C29567 * C30844) * cnst5)) - C30978) * p;
    const double C26660 =
        (C30944 - ((C26691 * C30841) * cnst5)) - (C30928 * cnst5);
    gz[2] += cnst0 * (C26660 + (zCD * C26644));
    gz[6] += cnst0 * (C26660 + (xCD * C26691));
    const double C26782 = -(((C30182 * C30841) + C30947) * cnst5);
    const double C30954 = C30182 * cnst1;
    const double C26781 =
        (C30954 - ((C26782 * C30841) * cnst5)) -
        ((((C30954 - ((C30020 * C30841) * cnst5)) - C30978) * p) * cnst5);
    gz[9] += cnst0 * (C26781 + (xCD * C26782));
    const double C26886 =
        ((C33701 - ((C27701 * C30789) * cnst2)) - C33756) - (C33649 * C33700);
    const double C30815 = C26886 * cnst1;
    const double C27434 =
        ((C33713 - ((C27264 * C30789) * cnst2)) - C33761) - (C33649 * cnst73);
    const double C30839 = C27434 * cnst5;
    const double C27172 =
        ((C33709 - ((C27155 * C30789) * cnst2)) - C33759) - (C33649 * C33722);
    const double C30850 = (C27172 * p) * cnst5;
    const double C25932 = (C30815 - (C30844 * C30839)) - C30850;
    const double C30819 = C27434 * cnst1;
    const double C30828 = C27434 * p;
    const double C26920 = -(((C26886 * C30844) + C30828) * cnst5);
    const double C30816 = C26920 * cnst1;
    const double C31470 = ((C31253 - cnst740) * cnst2) -
                          ((zAB * C33736) + ((C31671 * C34282) * cnst692));
    const double C33769 = (C31470 * C33647) * cnst669;
    const double C30640 = ((C28095 - cnst752) * cnst2) -
                          ((zAB * C33709) + ((C31164 * C34282) * cnst692));
    const double C33674 = C30640 * be;
    const double C33727 = C33674 * cnst2;
    const double C27982 = ((C33727 - ((C27265 * C30789) * cnst2)) - C33769) -
                          ((C31474 * C33699) * cnst20);
    const double C30851 =
        (((C30839 - ((C27172 * C30844) * cnst5)) - ((C27982 * p) * cnst5)) *
         p) *
        cnst5;
    const double C22263 =
        (((C30816 - ((C25932 * C30844) * cnst5)) + C30819) - C30851) +
        (zCD * C25932);
    gx[35] += cnst0 * C22263;
    const double C33760 = (C31222 * C33647) * cnst669;
    const double C27299 =
        ((C33711 - ((C27076 * C30789) * cnst2)) - C33760) - (C33649 * cnst163);
    const double cnst1046 =
        ((-(((C31152 * C30792) * cnst2) + (C33655 * cnst99))) * C33699) *
        cnst20;
    const double C31237 = -((yAB * C33747) + (C33655 * cnst740));
    const double C27582 = -((yAB * C33713) + (C33655 * cnst752));
    const double cnst1055 = C27582 * be;
    const double cnst1056 = cnst1055 * cnst2;
    const double C27402 = ((cnst1056 - ((C27569 * C30789) * cnst2)) -
                           ((C31237 * C33647) * cnst669)) -
                          cnst1046;
    const double C30817 = C27402 * p;
    const double C25863 = -(((C27299 * C30844) + C30817) * cnst5);
    const double C30812 = C27299 * cnst1;
    const double C33768 =
        ((-((yAB * C33736) + ((C31671 * C34281) * cnst692))) * C33647) *
        cnst669;
    const double C29298 = -((yAB * C33709) + ((C31164 * C34281) * cnst692));
    const double C33673 = C29298 * be;
    const double C33725 = C33673 * cnst2;
    const double C27967 = ((C33725 - ((C27219 * C30789) * cnst2)) - C33768) -
                          ((C31443 * C33699) * cnst20);
    const double C30838 = C27967 * p;
    const double C30818 =
        ((C30812 - ((C27402 * C30844) * cnst5)) - (C30838 * cnst5)) * p;
    const double C30852 = C30818 * cnst5;
    gx[8] += cnst0 * (((C30812 - ((C25863 * C30844) * cnst5)) - C30852) +
                      (zCD * C25863));
    const double cnst1085 = cnst1055 * cnst5;
    const double C25954 = (cnst1085 - (C30841 * C30840)) - (C30817 * cnst5);
    const double C33991 = C28051 * cnst1;
    const double C33985 = C29298 * p;
    const double cnst1095 =
        (((C33991 - ((C27582 * C30844) * cnst5)) - (C33985 * cnst5)) * be) *
        cnst5;
    const double C25970 = (cnst1095 - ((C26001 * C30841) * cnst5)) - C30852;
    gx[11] += cnst0 * (C25970 + (zCD * C25954));
    gx[15] += cnst0 * (C25970 + (xCD * C26001));
    const double C25909 = -(((C27434 * C30842) + C30817) * cnst5);
    const double cnst1115 =
        (-(((C31095 * C30797) * cnst2) + ((C31645 * C33706) * cnst20))) *
        C33699;
    const double cnst1122 =
        ((-((zAB * C33734) + ((C31641 * C34282) * cnst692))) * C33647) *
        cnst669;
    const double C29482 = -((zAB * C33707) + ((C31091 * C34282) * cnst692));
    const double cnst1127 = C29482 * be;
    const double C27865 =
        (((cnst1127 * cnst2) - ((C27124 * C30789) * cnst2)) - cnst1122) -
        (cnst1115 * cnst20);
    const double C30834 = C27865 * p;
    const double C30853 =
        (((C30819 - ((C27402 * C30842) * cnst5)) - (C30834 * cnst5)) * p) *
        cnst5;
    gx[31] += cnst0 * (((C30819 - ((C25909 * C30842) * cnst5)) - C30853) +
                       (yCD * C25909));
    const double C33993 = C28095 * cnst1;
    const double C33983 = C29482 * p;
    const double cnst1140 =
        (((C33993 - ((C27582 * C30842) * cnst5)) - (C33983 * cnst5)) * be) *
        cnst5;
    const double C25962 = (cnst1140 - ((C25978 * C30841) * cnst5)) - C30853;
    gx[10] += cnst0 * (C25962 + (yCD * C25954));
    gx[12] += cnst0 * (C25962 + (xCD * C25978));
    const double C30833 = C27299 * cnst5;
    const double C27029 =
        ((C33707 - ((C27012 * C30789) * cnst2)) - C33758) - (C33649 * C33721);
    const double C30846 = (C27029 * p) * cnst5;
    const double C25840 = (C30815 - (C30842 * C30833)) - C30846;
    const double C30826 = C27299 * p;
    const double C26903 = -(((C26886 * C30842) + C30826) * cnst5);
    const double C31380 = ((C31222 - cnst857) * cnst2) -
                          ((yAB * C33734) + ((C31641 * C34281) * cnst692));
    const double C33767 = (C31380 * C33647) * cnst669;
    const double C29194 = ((C28051 - cnst819) * cnst2) -
                          ((yAB * C33707) + ((C31091 * C34281) * cnst692));
    const double C33672 = C29194 * be;
    const double C33723 = C33672 * cnst2;
    const double C27850 = ((C33723 - ((C27077 * C30789) * cnst2)) - C33767) -
                          ((C31384 * C33699) * cnst20);
    const double C30847 =
        (((C30833 - ((C27029 * C30842) * cnst5)) - ((C27850 * p) * cnst5)) *
         p) *
        cnst5;
    const double C17921 =
        ((((C26903 * cnst1) - ((C25840 * C30842) * cnst5)) + C30812) - C30847) +
        (yCD * C25840);
    gx[4] += cnst0 * C17921;
    const double C30879 = C28401 * cnst1;
    const double C30906 = C28880 * cnst5;
    const double C30912 = (C28540 * p) * cnst5;
    const double C26415 = (C30879 - (C30844 * C30906)) - C30912;
    const double C30890 = C28880 * cnst1;
    const double C30901 = C28880 * p;
    const double C28433 = -(((C28401 * C30844) + C30901) * cnst5);
    const double C30880 = C28433 * cnst1;
    const double C29317 = ((C33727 - ((C28586 * C30792) * cnst2)) - C33769) -
                          ((C32359 * C33705) * cnst20);
    const double C30913 =
        (((C30906 - ((C28540 * C30844) * cnst5)) - ((C29317 * p) * cnst5)) *
         p) *
        cnst5;
    const double C25380 =
        (((C30880 - ((C26415 * C30844) * cnst5)) + C30890) - C30913) +
        (zCD * C26415);
    gy[17] += cnst0 * C25380;
    const double cnst1206 = C33661 * cnst5;
    const double C30887 =
        ((cnst1206 - (C30842 * cnst391)) - (C30901 * cnst5)) * cnst1;
    const double C28110 = -((zAB * C33703) + ((C31032 * C34282) * cnst692));
    const double cnst1217 = C28110 * be;
    const double cnst1218 = cnst1217 * cnst5;
    const double cnst1227 =
        (-(((C31932 * C30797) * cnst2) + ((C32513 * C33706) * cnst20))) *
        C33705;
    const double cnst1234 =
        ((-((zAB * C33732) + ((C31625 * C34282) * cnst692))) * C33647) *
        cnst669;
    const double C29111 =
        (((cnst1217 * cnst2) - ((C28310 * C30792) * cnst2)) - cnst1234) -
        (cnst1227 * cnst20);
    const double C30897 = C29111 * p;
    const double C30920 = C30897 * cnst5;
    const double C26307 =
        (C30887 - ((C26323 * C30841) * cnst5)) -
        ((((cnst1218 - ((C28310 * C30842) * cnst5)) - C30920) * p) * cnst5);
    gy[28] += cnst0 * (C26307 + (yCD * C26299));
    gy[30] += cnst0 * (C26307 + (xCD * C26323));
    const double C26368 = -(((C28880 * C30841) + C30883) * cnst5);
    const double C26367 =
        (C30890 - ((C26368 * C30841) * cnst5)) -
        ((((C30890 - ((C28718 * C30841) * cnst5)) - C30920) * p) * cnst5);
    gy[9] += cnst0 * (C26367 + (xCD * C26368));
    const double C30899 = C28618 * cnst5;
    const double C28265 =
        ((C33703 - ((C28201 * C30792) * cnst2)) - C33757) - (C33655 * cnst386);
    const double C30907 = (C28265 * p) * cnst5;
    const double C26230 = (C30879 - (C30841 * C30899)) - C30907;
    const double C30892 = C28618 * p;
    const double cnst1269 =
        ((-(((C28401 * C30841) + C30892) * cnst5)) * cnst1) -
        ((C26230 * C30841) * cnst5);
    const double C31289 = ((C30996 - cnst929) * cnst2) -
                          ((xAB * C33732) + ((C31625 * C34280) * cnst692));
    const double C33764 = (C31289 * C33647) * cnst669;
    const double C27713 = ((C27697 - cnst937) * cnst2) -
                          ((xAB * C33703) + ((C31032 * C34280) * cnst692));
    const double C33669 = C27713 * be;
    const double C33719 = C33669 * cnst2;
    const double C29052 = ((C33719 - ((C28218 * C30792) * cnst2)) - C33764) -
                          ((C32183 * C33705) * cnst20);
    const double C30915 = (C29052 * p) * cnst5;
    const double C26229 =
        (cnst1269 + C30878) -
        ((((C30899 - ((C28265 * C30841) * cnst5)) - C30915) * p) * cnst5);
    gy[0] += cnst0 * (C26229 + (xCD * C26230));
    const double C30950 = C29887 * cnst1;
    const double C30970 = C30182 * cnst5;
    const double C30974 = (C29751 * p) * cnst5;
    const double C26806 = (C30950 - (C30842 * C30970)) - C30974;
    const double C30951 = (-(((C29887 * C30842) + C30965) * cnst5)) * cnst1;
    const double C30529 = ((C33723 - ((C29704 * C30797) * cnst2)) - C33767) -
                          ((C33151 * C33706) * cnst20);
    const double C30981 = (C30529 * p) * cnst5;
    const double C26813 =
        ((C30951 - ((C26806 * C30842) * cnst5)) + C30954) -
        ((((C30970 - ((C29751 * C30842) * cnst5)) - C30981) * p) * cnst5);
    gz[13] += cnst0 * (C26813 + (yCD * C26806));
    const double cnst1315 = 0.5 * cnst0;
    const double C26530 =
        (cnst602 - ((C29642 * C30842) * cnst5)) - ((C29704 * p) * cnst5);
    const double C30500 = (3 * cnst613) - (((C29704 * C30792) * cnst2) +
                                           ((C33151 * C33705) * cnst20));
    const double cnst1339 = (((3 * C30931) - ((C29704 * C30842) * cnst5)) -
                             ((C30500 * p) * cnst5)) *
                            p;
    const double C26537 =
        (((C29719 * cnst5) - ((C26530 * C30842) * cnst5)) + C30931) -
        (cnst1339 * cnst5);
    const double C12131 = C26537 + (yCD * C26530);
    const double C26461 = -(((C29503 * C30842) + C30926) * cnst5);
    const double C9125 =
        ((C30925 - ((C26461 * C30842) * cnst5)) - C30971) + (yCD * C26461);
    gz[40] += (cnst1315 * C9125) - (cnst1315 * C12131);
    const double C26506 = -(((C29642 * C30841) + C30932) * cnst5);
    const double C26505 =
        (C30931 - ((C26506 * C30841) * cnst5)) -
        ((((C30931 - ((C29658 * C30841) * cnst5)) - C30977) * p) * cnst5);
    const double C10795 = C26505 + (xCD * C26506);
    const double C26437 =
        (cnst791 - ((C29503 * C30841) * cnst5)) - ((C29520 * p) * cnst5);
    const double cnst1375 =
        (((C30955 - (C30841 * cnst791)) - (C33651 * C30925)) * cnst5) -
        ((C26437 * C30841) * cnst5);
    const double C30325 =
        ((3 * (C29503 - cnst597)) * cnst78) -
        (((C29520 * C30789) * cnst2) + ((C33063 * C33699) * cnst20));
    const double cnst1391 = (((3 * C30925) - ((C29520 * C30841) * cnst5)) -
                             ((C30325 * p) * cnst5)) *
                            p;
    const double C7789 =
        ((cnst1375 + C30925) - (cnst1391 * cnst5)) + (xCD * C26437);
    gz[36] += (cnst1315 * C7789) - (cnst1315 * C10795);
    const double C30969 = C30051 * cnst5;
    const double C30972 = (C29612 * p) * cnst5;
    const double C26713 = (C30950 - (C30841 * C30969)) - C30972;
    const double cnst1403 =
        ((-(((C29887 * C30841) + C30958) * cnst5)) * cnst1) -
        ((C26713 * C30841) * cnst5);
    const double C30383 = ((C33719 - ((C29520 * C30797) * cnst2)) - C33764) -
                          ((C33063 * C33706) * cnst20);
    const double C30976 = (C30383 * p) * cnst5;
    const double C26712 =
        (cnst1403 + C30949) -
        ((((C30969 - ((C29612 * C30841) * cnst5)) - C30976) * p) * cnst5);
    gz[27] += cnst0 * (C26712 + (xCD * C26713));
    const double C26384 = -(((C26415 * C30841) + C30884) * cnst5);
    gy[11] += cnst0 * (C26384 + (zCD * C26368));
    gy[15] += cnst0 * (C26384 + (xCD * C26415));
    const double C26790 = -(((C26806 * C30841) + C30953) * cnst5);
    gz[10] += cnst0 * (C26790 + (yCD * C26782));
    gz[12] += cnst0 * (C26790 + (xCD * C26806));
    const double C26721 =
        (C30951 - ((C26737 * C30841) * cnst5)) -
        (((-(((C29612 * C30842) + C30961) * cnst5)) * p) * cnst5);
    gz[28] += cnst0 * (C26721 + (yCD * C26713));
    gz[30] += cnst0 * (C26721 + (xCD * C26737));
    const double C28167 = -((xAB * cnst1056) + ((C31237 * C34280) * cnst692));
    const double C33987 = C28167 * p;
    const double cnst1448 =
        (((-(((C27582 * C30841) + C33987) * cnst5)) * be) * cnst5) -
        ((C25954 * C30841) * cnst5);
    const double cnst1451 = (C28167 * be) * cnst5;
    const double C33777 = (C31847 * C33647) * cnst669;
    const double C31798 = ((C33741 - ((C31754 * C30789) * cnst2)) - C33777) -
                          ((C31851 * C33699) * cnst20);
    const double C31541 =
        ((C33738 - ((C31518 * C30789) * cnst2)) - C33775) - (C33649 * C33740);
    const double cnst1475 = ((cnst956 - ((C31541 * C30789) * cnst2)) -
                             ((C31794 * C33647) * cnst669)) -
                            ((C31798 * C33699) * cnst20);
    const double C31629 = cnst1475 + C33798;
    const double cnst1479 = (C31541 * C30998) * cnst20;
    const double C31003 =
        ((C33729 - ((C31004 * C30789) * cnst2)) - C33770) - (C33649 * C33731);
    const double cnst1492 = ((cnst923 - ((C31003 * C30789) * cnst2)) -
                             ((C31537 * C33647) * cnst669)) -
                            (C33649 * cnst1479);
    const double C31036 = cnst1492 + C33795;
    const double cnst1496 =
        (-(((C31036 * C30797) * cnst2) + ((C31629 * C33706) * cnst20))) *
        C33705;
    const double cnst1499 = (C31003 * C30998) * cnst20;
    const double cnst1507 = ((cnst934 - ((C26886 * C30789) * cnst2)) -
                             ((C30996 * C33647) * cnst669)) -
                            (C33649 * cnst1499);
    const double C26869 = cnst1507 + C33789;
    const double cnst1511 = (C31036 * C30998) * cnst20;
    const double C26981 = -(((C26869 * C30797) * cnst2) + (C33657 * cnst1511));
    const double C30831 =
        (-(((C26981 * C30792) * cnst2) + (cnst1496 * cnst20))) * p;
    const double cnst1518 =
        (((cnst1451 - ((C27402 * C30841) * cnst5)) + C30824) -
         (C30831 * cnst5)) *
        p;
    gx[9] +=
        cnst0 * (((cnst1448 + C30824) - (cnst1518 * cnst5)) + (xCD * C25954));
    const double cnst1525 =
        ((-(((C27447 * C30842) + C33987) * cnst5)) * be) * cnst5;
    const double C32694 = ((C33741 - ((C32635 * C30792) * cnst2)) - C33777) -
                          ((C32731 * C33705) * cnst20);
    const double C32454 =
        ((C33738 - ((C32409 * C30792) * cnst2)) - C33775) - (C33655 * C33749);
    const double cnst1553 = ((cnst881 - ((C32454 * C30792) * cnst2)) -
                             ((C32689 * C33647) * cnst669)) -
                            ((C32694 * C33705) * cnst20);
    const double C32528 = cnst1553 + C33806;
    const double cnst1557 = (C32454 * C30998) * cnst20;
    const double cnst1565 = ((cnst851 - ((C31975 * C30792) * cnst2)) -
                             ((C32449 * C33647) * cnst669)) -
                            (C33655 * cnst1557);
    const double C31990 = cnst1565 + C33805;
    const double cnst1569 =
        (-(((C31990 * C30797) * cnst2) + ((C32528 * C33706) * cnst20))) *
        C33699;
    const double C28340 = (((C33711 - ((C28401 * C30792) * cnst2)) - C33760) -
                           (C33655 * cnst686)) +
                          C33803;
    const double C33744 = (C31990 * C30998) * cnst20;
    const double C28449 = -(((C28340 * C30797) * cnst2) + (C33657 * C33744));
    const double C30900 =
        (-(((C28449 * C30789) * cnst2) + (cnst1569 * cnst20))) * p;
    const double C30889 = (((cnst1451 - ((C28718 * C30842) * cnst5)) + C30885) -
                           (C30900 * cnst5)) *
                          p;
    const double C21038 = (((cnst1525 - ((C26323 * C30842) * cnst5)) + C30885) -
                           (C30889 * cnst5)) +
                          (yCD * C26323);
    gy[31] += cnst0 * C21038;
    const double cnst1587 = C28401 * cnst5;
    const double C30867 = C28340 * cnst1;
    const double C28417 =
        ((cnst912 - (C30842 * cnst1587)) + C30891) - (C33651 * C30867);
    const double C28356 = -(((C28340 * C30789) * cnst2) + (C33649 * C33744));
    const double C30868 = C28356 * p;
    const double C26254 =
        ((cnst823 - (C30842 * C30899)) + C30881) - (C30868 * cnst5);
    const double cnst1608 = (C28340 - C33744) * cnst78;
    const double cnst1614 =
        (-(((C31990 * C30789) * cnst2) + ((C32528 * C33699) * cnst20))) *
        C33699;
    const double C30916 =
        ((cnst1608 - (((C28356 * C30789) * cnst2) + (cnst1614 * cnst20))) * p) *
        cnst5;
    const double C30908 =
        ((((cnst943 - ((C28265 * C30842) * cnst5)) + C30861) - C30916) * p) *
        cnst5;
    const double C26238 =
        ((C28417 * cnst1) - ((C26254 * C30841) * cnst5)) - C30908;
    gy[1] += cnst0 * (C26238 + (yCD * C26230));
    gy[3] += cnst0 * (C26238 + (xCD * C26254));
    const double cnst1625 =
        ((-(((C27312 * C30844) + C33987) * cnst5)) * be) * cnst5;
    const double C33586 = ((C33741 - ((C33512 * C30797) * cnst2)) - C33777) -
                          ((C33608 * C33706) * cnst20);
    const double cnst1648 = ((cnst735 - ((C33361 * C30797) * cnst2)) -
                             ((C33580 * C33647) * cnst669)) -
                            ((C33586 * C33706) * cnst20);
    const double C33434 = cnst1648 + C33810;
    const double C32942 = (((C33747 - ((C32927 * C30797) * cnst2)) - C33782) -
                           (C33657 * cnst834)) +
                          C33809;
    const double C33209 =
        -(((C32942 * C30792) * cnst2) + ((C33434 * C33705) * cnst20));
    const double C29781 = (((C33713 - ((C29887 * C30797) * cnst2)) - C33761) -
                           (C33657 * cnst807)) +
                          C33807;
    const double C33752 = (C32942 * C30998) * cnst20;
    const double C29842 = -(((C29781 * C30792) * cnst2) + (C33655 * C33752));
    const double C30968 =
        (-(((C29842 * C30789) * cnst2) + ((C33209 * C33699) * cnst20))) * p;
    const double C30948 = (((cnst1451 - ((C30020 * C30844) * cnst5)) + C30942) -
                           (C30968 * cnst5)) *
                          p;
    const double C19479 = (((cnst1625 - ((C26691 * C30844) * cnst5)) + C30942) -
                           (C30948 * cnst5)) +
                          (zCD * C26691);
    gz[8] += cnst0 * C19479;
    const double cnst1678 = C29887 * cnst5;
    const double C30937 = C29781 * cnst1;
    const double C29903 =
        ((cnst1206 - (C30844 * cnst1678)) + C30955) - (C33651 * C30937);
    const double C30952 = C29903 * cnst1;
    const double C30940 = C29842 * p;
    const double C26829 =
        ((cnst1085 - (C30844 * C30970)) + C30943) - (C30940 * cnst5);
    const double cnst1690 = cnst1127 * cnst5;
    const double C33808 = (C29781 - C33752) * cnst78;
    const double C30967 = (C33808 - (((C29842 * C30792) * cnst2) +
                                     ((C33209 * C33705) * cnst20))) *
                          p;
    const double C30982 = C30967 * cnst5;
    const double C30975 =
        ((((cnst1690 - ((C29751 * C30844) * cnst5)) + C30931) - C30982) * p) *
        cnst5;
    const double C26821 = (C30952 - ((C26829 * C30842) * cnst5)) - C30975;
    gz[14] += cnst0 * (C26821 + (zCD * C26806));
    gz[16] += cnst0 * (C26821 + (yCD * C26829));
    const double C29797 = -(((C29781 * C30789) * cnst2) + (C33649 * C33752));
    const double C30938 = C29797 * p;
    const double C26760 =
        ((cnst766 - (C30844 * C30969)) + C30945) - (C30938 * cnst5);
    const double cnst1722 =
        (-(((C32942 * C30789) * cnst2) + ((C33434 * C33699) * cnst20))) *
        C33699;
    const double C30979 =
        ((C33808 - (((C29797 * C30789) * cnst2) + (cnst1722 * cnst20))) * p) *
        cnst5;
    const double C30973 =
        ((((cnst1218 - ((C29612 * C30844) * cnst5)) + C30925) - C30979) * p) *
        cnst5;
    const double C26729 = (C30952 - ((C26760 * C30841) * cnst5)) - C30973;
    gz[29] += cnst0 * (C26729 + (zCD * C26713));
    gz[33] += cnst0 * (C26729 + (xCD * C26760));
    const double C25924 = -(((C25932 * C30842) + C30818) * cnst5);
    gx[32] += cnst0 * (C25924 + (zCD * C25909));
    gx[34] += cnst0 * (C25924 + (yCD * C25932));
    const double C30848 =
        ((-(((C27029 * C30844) + C30834) * cnst5)) * p) * cnst5;
    const double C25855 = (C30816 - ((C25863 * C30842) * cnst5)) - C30848;
    gx[5] += cnst0 * (C25855 + (zCD * C25840));
    gx[7] += cnst0 * (C25855 + (yCD * C25863));
    const double C30909 =
        ((-(((C28265 * C30844) + C30897) * cnst5)) * p) * cnst5;
    const double C26246 = (C30880 - ((C26277 * C30841) * cnst5)) - C30909;
    gy[2] += cnst0 * (C26246 + (zCD * C26230));
    gy[6] += cnst0 * (C26246 + (xCD * C26277));
    const double C26514 = -(((C26530 * C30841) + C30933) * cnst5);
    const double C11129 = C26514 + (yCD * C26506);
    const double C26445 =
        ((C29535 * cnst5) - ((C26461 * C30841) * cnst5)) -
        (((-(((C29520 * C30842) + C30957) * cnst5)) * p) * cnst5);
    const double C8123 = C26445 + (yCD * C26437);
    gz[37] += (cnst1315 * C8123) - (cnst1315 * C11129);
    const double C11797 = C26514 + (xCD * C26530);
    const double C8791 = C26445 + (xCD * C26461);
    gz[39] += (cnst1315 * C8791) - (cnst1315 * C11797);
    const double C30799 = C26981 * p;
    const double C25885 =
        ((cnst766 - (C30841 * C30839)) + C30820) - (C30799 * cnst5);
    const double C30791 = C26869 * cnst1;
    const double C31368 = ((C33736 - ((C31168 * C30789) * cnst2)) - C33774) -
                          ((C31675 * C33699) * cnst20);
    const double cnst1794 =
        ((-((xAB * C33736) + ((C31671 * C34280) * cnst692))) * C33647) *
        cnst669;
    const double cnst1795 = C27949 * be;
    const double cnst1801 =
        (((cnst1795 * cnst2) - ((C27172 * C30789) * cnst2)) - cnst1794) -
        ((C31368 * C33699) * cnst20);
    const double C30855 = ((cnst1801 + C33792) * p) * cnst5;
    const double C30845 =
        (((C30791 - ((C26981 * C30844) * cnst5)) - C30855) * p) * cnst5;
    const double C25901 =
        ((cnst783 - ((C25932 * C30841) * cnst5)) + C30822) - C30845;
    gx[29] += cnst0 * (C25901 + (zCD * C25885));
    gx[33] += cnst0 * (C25901 + (xCD * C25932));
    const double C26936 = -(((C26869 * C30792) * cnst2) + (C33655 * cnst1511));
    const double C30794 = C26936 * p;
    const double C25816 =
        ((cnst823 - (C30841 * C30833)) + C30813) - (C30794 * cnst5);
    const double cnst1812 = C27076 * cnst5;
    const double C27092 = (C30825 - (C30842 * cnst1812)) - (C33651 * C30801);
    const double C33982 = C27832 * p;
    const double cnst1822 =
        (((C33992 - ((C27312 * C30842) * cnst5)) - (C33982 * cnst5)) * be) *
        cnst5;
    const double cnst1830 = (C27012 - C33721) * cnst78;
    const double C31337 = ((C33734 - ((C31095 * C30789) * cnst2)) - C33773) -
                          ((C31645 * C33699) * cnst20);
    const double cnst1844 =
        ((-((xAB * C33734) + ((C31641 * C34280) * cnst692))) * C33647) *
        cnst669;
    const double cnst1850 =
        (((cnst867 * cnst2) - ((C27029 * C30789) * cnst2)) - cnst1844) -
        ((C31337 * C33699) * cnst20);
    const double C30854 = ((cnst1850 + cnst1830) * p) * cnst5;
    const double C30843 =
        (((C30791 - ((C26936 * C30842) * cnst5)) - C30854) * p) * cnst5;
    const double C25824 =
        ((cnst1822 - ((C25840 * C30841) * cnst5)) + (C27092 * cnst1)) - C30843;
    gx[1] += cnst0 * (C25824 + (yCD * C25816));
    gx[3] += cnst0 * (C25824 + (xCD * C25840));
    const double C30871 = C28449 * p;
    const double C26392 =
        ((cnst1085 - (C30842 * C30906)) + C30886) - (C30871 * cnst5);
    const double cnst1870 = ((C33725 - ((C28540 * C30792) * cnst2)) - C33768) -
                            ((C32330 * C33705) * cnst20);
    const double C30918 = ((cnst1870 + C33804) * p) * cnst5;
    const double C30911 =
        (((C30867 - ((C28449 * C30844) * cnst5)) - C30918) * p) * cnst5;
    const double C26407 =
        ((cnst1095 - ((C26415 * C30842) * cnst5)) + C30888) - C30911;
    gy[14] += cnst0 * (C26407 + (zCD * C26392));
    gy[16] += cnst0 * (C26407 + (yCD * C26415));
    const double cnst1874 = C33653 * cnst5;
    const double C26484 = (cnst1874 - ((C29503 * C30844) * cnst5)) - C30972;
    const double cnst1881 = C33669 * cnst5;
    const double C26453 =
        ((C29551 * cnst5) - ((C26484 * C30841) * cnst5)) -
        ((((cnst1881 - ((C29520 * C30844) * cnst5)) - C30976) * p) * cnst5);
    const double C8457 = C26453 + (zCD * C26437);
    const double cnst1889 = C33658 * cnst5;
    const double C26553 = (cnst1889 - ((C29642 * C30844) * cnst5)) - C30974;
    const double C26522 = -(((C26553 * C30841) + C30934) * cnst5);
    const double C11463 = C26522 + (zCD * C26506);
    gz[38] += (cnst1315 * C8457) - (cnst1315 * C11463);
    const double C9793 = C26453 + (xCD * C26484);
    const double C12799 = C26522 + (xCD * C26553);
    gz[42] += (cnst1315 * C9793) - (cnst1315 * C12799);
    const double cnst1906 = C33672 * cnst5;
    const double C26545 =
        ((C29735 * cnst5) - ((C26553 * C30842) * cnst5)) -
        ((((cnst1906 - ((C29704 * C30844) * cnst5)) - C30981) * p) * cnst5);
    const double C12465 = C26545 + (zCD * C26530);
    const double C26476 = -(((C26484 * C30842) + C30928) * cnst5);
    const double C9459 = C26476 + (zCD * C26461);
    gz[41] += (cnst1315 * C9459) - (cnst1315 * C12465);
    const double C13133 = C26545 + (yCD * C26553);
    const double C10127 = C26476 + (yCD * C26484);
    gz[43] += (cnst1315 * C10127) - (cnst1315 * C13133);
    const double C30796 = (-(((C26936 * C30844) + C30831) * cnst5)) * p;
    const double C25832 =
        ((cnst1625 - ((C25863 * C30841) * cnst5)) + C30814) - (C30796 * cnst5);
    gx[2] += cnst0 * (C25832 + (zCD * C25816));
    gx[6] += cnst0 * (C25832 + (xCD * C25863));
    const double C25893 =
        ((cnst1525 - ((C25909 * C30841) * cnst5)) + C30821) -
        (((-(((C26981 * C30842) + C30831) * cnst5)) * p) * cnst5);
    gx[28] += cnst0 * (C25893 + (yCD * C25885));
    gx[30] += cnst0 * (C25893 + (xCD * C25909));
    const double C30870 = (-(((C28356 * C30844) + C30900) * cnst5)) * p;
    const double C26269 =
        ((cnst1625 - ((C26277 * C30842) * cnst5)) + C30882) - (C30870 * cnst5);
    gy[5] += cnst0 * (C26269 + (zCD * C26254));
    gy[7] += cnst0 * (C26269 + (yCD * C26277));
    const double C26376 = -(((C26392 * C30841) + C30889) * cnst5);
    gy[10] += cnst0 * (C26376 + (yCD * C26368));
    gy[12] += cnst0 * (C26376 + (xCD * C26392));
    const double cnst1958 = C28217 * cnst5;
    const double C26023 =
        (cnst1958 - ((C28201 * C30841) * cnst5)) - ((C28218 * p) * cnst5);
    const double cnst1971 =
        (((C30891 - (C30841 * cnst1958)) - (C33651 * C30861)) * cnst5) -
        ((C26023 * C30841) * cnst5);
    const double C29023 =
        ((3 * (C28201 - cnst386)) * cnst78) -
        (((C28218 * C30789) * cnst2) + ((C32183 * C33699) * cnst20));
    const double cnst1987 = (((3 * C30861) - ((C28218 * C30841) * cnst5)) -
                             ((C29023 * p) * cnst5)) *
                            p;
    const double C7678 =
        ((cnst1971 + C30861) - (cnst1987 * cnst5)) + (xCD * C26023);
    const double C26092 = -(((C28340 * C30841) + C30868) * cnst5);
    const double C26091 =
        (C30867 - ((C26092 * C30841) * cnst5)) -
        ((((C30867 - ((C28356 * C30841) * cnst5)) - C30916) * p) * cnst5);
    const double C10684 = C26091 + (xCD * C26092);
    gy[36] += (cnst1315 * C7678) - (cnst1315 * C10684);
    const double C26752 = -(((C26760 * C30842) + C30948) * cnst5);
    gz[32] += cnst0 * (C26752 + (zCD * C26737));
    gz[34] += cnst0 * (C26752 + (yCD * C26760));
    const double C26798 = -(((C26829 * C30841) + C30948) * cnst5);
    gz[11] += cnst0 * (C26798 + (zCD * C26782));
    gz[15] += cnst0 * (C26798 + (xCD * C26829));
    const double cnst2018 =
        ((-(((C27025 * C30844) + C33983) * cnst5)) * be) * cnst5;
    const double C13467 =
        (((cnst2018 - ((C26553 * C30844) * cnst5)) + C30931) - C30975) +
        (zCD * C26553);
    const double C33981 = C28110 * p;
    const double cnst2029 =
        ((-(((C26882 * C30844) + C33981) * cnst5)) * be) * cnst5;
    const double C10461 =
        (((cnst2029 - ((C26484 * C30844) * cnst5)) + C30925) - C30973) +
        (zCD * C26484);
    gz[44] += (cnst1315 * C10461) - (cnst1315 * C13467);
    const double C33978 = C28066 * p;
    const double cnst2045 =
        (((C33991 - ((C27312 * C30841) * cnst5)) - (C33978 * cnst5)) * be) *
        cnst5;
    const double cnst2049 =
        (cnst2045 - ((C25816 * C30841) * cnst5)) +
        (((cnst912 - (C30841 * cnst1812)) - (C30826 * cnst5)) * cnst1);
    const double cnst2063 = ((C33732 - ((C31036 * C30789) * cnst2)) - C33772) -
                            ((C31629 * C33699) * cnst20);
    const double C31293 = cnst2063 + ((C31003 - cnst1479) * cnst2);
    const double C26887 = (((C33703 - ((C26869 * C30789) * cnst2)) - C33757) -
                           (C33649 * cnst1511)) +
                          ((C26886 - cnst1499) * cnst2);
    const double C30827 =
        (-(((C26887 * C30792) * cnst2) + ((C31293 * C33705) * cnst20))) * p;
    const double cnst2078 =
        (((cnst943 - ((C26936 * C30841) * cnst5)) + C30833) -
         (C30827 * cnst5)) *
        p;
    gx[0] +=
        cnst0 * (((cnst2049 + C30812) - (cnst2078 * cnst5)) + (xCD * C25816));
    const double cnst2090 =
        (((C33993 - ((C27447 * C30841) * cnst5)) - (C33981 * cnst5)) * be) *
        cnst5;
    const double cnst2094 =
        (cnst2090 - ((C25885 * C30841) * cnst5)) +
        (((cnst1206 - (C30841 * cnst182)) - (C30828 * cnst5)) * cnst1);
    const double C30829 =
        (-(((C26887 * C30797) * cnst2) + ((C31293 * C33706) * cnst20))) * p;
    const double cnst2106 =
        (((cnst1218 - ((C26981 * C30841) * cnst5)) + C30839) -
         (C30829 * cnst5)) *
        p;
    gx[27] +=
        cnst0 * (((cnst2094 + C30819) - (cnst2106 * cnst5)) + (xCD * C25885));
    const double C28233 = (cnst790 - (C30842 * cnst1958)) - (C30892 * cnst5);
    const double cnst2130 = ((C33734 - ((C31990 * C30792) * cnst2)) - C33773) -
                            ((C32528 * C33705) * cnst20);
    const double C32272 = cnst2130 + ((C31975 - cnst1557) * cnst2);
    const double C28402 = (((C33707 - ((C28340 * C30792) * cnst2)) - C33758) -
                           (C33655 * C33744)) +
                          ((C28401 - cnst686) * cnst2);
    const double cnst2145 =
        ((-(((C28402 * C30789) * cnst2) + ((C32272 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30869 =
        (((cnst868 - ((C28356 * C30842) * cnst5)) + C30899) - cnst2145) * p;
    const double C26261 =
        (((cnst1822 - ((C26254 * C30842) * cnst5)) + (C28233 * cnst1)) +
         C30878) -
        (C30869 * cnst5);
    gy[4] += cnst0 * (C26261 + (yCD * C26254));
    const double C30902 =
        (-(((C28402 * C30797) * cnst2) + ((C32272 * C33706) * cnst20))) * p;
    const double cnst2163 =
        (((cnst1690 - ((C28449 * C30842) * cnst5)) + C30906) -
         (C30902 * cnst5)) *
        p;
    const double C26399 =
        (((cnst1140 - ((C26392 * C30842) * cnst5)) + C30887) + C30890) -
        (cnst2163 * cnst5);
    gy[13] += cnst0 * (C26399 + (yCD * C26392));
    const double cnst2171 = cnst1795 * cnst5;
    const double cnst2184 = ((C33736 - ((C32942 * C30797) * cnst2)) - C33774) -
                            ((C33434 * C33706) * cnst20);
    const double C33238 = cnst2184 + ((C32927 - cnst834) * cnst2);
    const double C29888 = (((C33709 - ((C29781 * C30797) * cnst2)) - C33759) -
                           (C33657 * C33752)) +
                          ((C29887 - cnst807) * cnst2);
    const double cnst2199 =
        ((-(((C29888 * C30789) * cnst2) + ((C33238 * C33699) * cnst20))) * p) *
        cnst5;
    const double C30939 =
        (((cnst2171 - ((C29797 * C30844) * cnst5)) + C30969) - cnst2199) * p;
    const double C26774 =
        (((cnst783 - ((C26760 * C30844) * cnst5)) + C30946) + C30949) -
        (C30939 * cnst5);
    gz[35] += cnst0 * (C26774 + (zCD * C26760));
    const double cnst2207 = C33673 * cnst5;
    const double cnst2218 =
        ((-(((C29888 * C30792) * cnst2) + ((C33238 * C33705) * cnst20))) * p) *
        cnst5;
    const double C30941 =
        (((cnst2207 - ((C29842 * C30844) * cnst5)) + C30970) - cnst2218) * p;
    const double C26843 =
        (((cnst1095 - ((C26829 * C30844) * cnst5)) + C30944) + C30954) -
        (C30941 * cnst5);
    gz[17] += cnst0 * (C26843 + (zCD * C26829));
    const double C26599 = -(((C29781 * C30842) + C30940) * cnst5);
    const double C26606 =
        (C30937 - ((C26599 * C30842) * cnst5)) -
        ((((C30937 - ((C29842 * C30842) * cnst5)) - C30982) * p) * cnst5);
    gz[22] += ((-(0.5 * C9125)) - (0.5 * C12131)) + (C26606 + (yCD * C26599));
    const double C26575 = -(((C29781 * C30841) + C30938) * cnst5);
    const double C26574 =
        (C30937 - ((C26575 * C30841) * cnst5)) -
        ((((C30937 - ((C29797 * C30841) * cnst5)) - C30979) * p) * cnst5);
    gz[18] += ((-(0.5 * C7789)) - (0.5 * C10795)) + (C26574 + (xCD * C26575));
    const double C25725 = -(((C27012 * C30844) + C30805) * cnst5);
    const double C13245 =
        ((C30801 - ((C25725 * C30844) * cnst5)) - C30849) + (zCD * C25725);
    const double C25656 = -(((C26869 * C30844) + C30799) * cnst5);
    const double C10239 =
        ((C30791 - ((C25656 * C30844) * cnst5)) - C30845) + (zCD * C25656);
    gx[44] += (cnst1315 * C10239) - (cnst1315 * C13245);
    const double C25702 =
        (cnst1812 - ((C27012 * C30842) * cnst5)) - ((C27077 * p) * cnst5);
    const double C27893 = (3 * cnst1830) - (((C27077 * C30792) * cnst2) +
                                            ((C31384 * C33705) * cnst20));
    const double cnst2291 = (((3 * C30801) - ((C27077 * C30842) * cnst5)) -
                             ((C27893 * p) * cnst5)) *
                            p;
    const double C25709 =
        (((C27092 * cnst5) - ((C25702 * C30842) * cnst5)) + C30801) -
        (cnst2291 * cnst5);
    const double C11909 = C25709 + (yCD * C25702);
    const double C25633 = -(((C26869 * C30842) + C30794) * cnst5);
    const double C8903 =
        ((C30791 - ((C25633 * C30842) * cnst5)) - C30843) + (yCD * C25633);
    gx[40] += (cnst1315 * C8903) - (cnst1315 * C11909);
    const double C26070 = -(((C28201 * C30844) + C30865) * cnst5);
    const double C10350 =
        ((C30861 - ((C26070 * C30844) * cnst5)) - C30910) + (zCD * C26070);
    const double C26139 = -(((C28340 * C30844) + C30871) * cnst5);
    const double C13356 =
        ((C30867 - ((C26139 * C30844) * cnst5)) - C30911) + (zCD * C26139);
    gy[44] += (cnst1315 * C10350) - (cnst1315 * C13356);
    const double C26161 = -(((C28479 * C30841) + C30874) * cnst5);
    const double C26160 =
        (C30873 - ((C26161 * C30841) * cnst5)) -
        ((((C30873 - ((C28495 * C30841) * cnst5)) - C30917) * p) * cnst5);
    gy[18] += ((-(0.5 * C7678)) - (0.5 * C10684)) + (C26160 + (xCD * C26161));
    const double cnst2341 =
        ((C26599 * C30841) + ((-(((C29797 * C30842) + C30968) * cnst5)) * p)) *
        cnst5;
    const double C26583 = -cnst2341;
    gz[19] += ((-(0.5 * C8123)) - (0.5 * C11129)) + (C26583 + (yCD * C26575));
    gz[21] += ((-(0.5 * C8791)) - (0.5 * C11797)) + (C26583 + (xCD * C26599));
    const double cnst2352 = C33659 * cnst5;
    const double C26622 =
        ((cnst2352 - ((C29781 * C30844) * cnst5)) + cnst1678) -
        ((C29888 * p) * cnst5);
    const double C26591 = -(((C26622 * C30841) + C30939) * cnst5);
    gz[20] += ((-(0.5 * C8457)) - (0.5 * C11463)) + (C26591 + (zCD * C26575));
    gz[24] += ((-(0.5 * C9793)) - (0.5 * C12799)) + (C26591 + (xCD * C26622));
    const double C26208 =
        (cnst391 - ((C28479 * C30844) * cnst5)) - ((C28586 * p) * cnst5);
    const double C29345 = (3 * C33804) - (((C28586 * C30797) * cnst2) +
                                          ((C32359 * C33706) * cnst20));
    const double cnst2394 = (((3 * C30873) - ((C28586 * C30844) * cnst5)) -
                             ((C29345 * p) * cnst5)) *
                            p;
    const double C26222 =
        (((C28601 * cnst5) - ((C26208 * C30844) * cnst5)) + C30873) -
        (cnst2394 * cnst5);
    gy[26] += ((-(0.5 * C10350)) - (0.5 * C13356)) + (C26222 + (zCD * C26208));
    const double C26614 = -(((C26622 * C30842) + C30941) * cnst5);
    gz[23] += ((-(0.5 * C9459)) - (0.5 * C12465)) + (C26614 + (zCD * C26599));
    gz[25] += ((-(0.5 * C10127)) - (0.5 * C13133)) + (C26614 + (yCD * C26622));
    const double C25717 =
        ((C27108 * cnst5) - ((C25725 * C30842) * cnst5)) -
        (((-(((C27077 * C30844) + C30836) * cnst5)) * p) * cnst5);
    const double C12243 = C25717 + (zCD * C25702);
    const double C25648 = -(((C25656 * C30842) + C30796) * cnst5);
    const double C9237 = C25648 + (zCD * C25633);
    gx[41] += (cnst1315 * C9237) - (cnst1315 * C12243);
    const double C12911 = C25717 + (yCD * C25725);
    const double C9905 = C25648 + (yCD * C25656);
    gx[43] += (cnst1315 * C9905) - (cnst1315 * C12911);
    const double C26039 =
        ((C28249 * cnst5) - ((C26070 * C30841) * cnst5)) -
        (((-(((C28218 * C30844) + C30895) * cnst5)) * p) * cnst5);
    const double C8346 = C26039 + (zCD * C26023);
    const double C26108 = -(((C26139 * C30841) + C30870) * cnst5);
    const double C11352 = C26108 + (zCD * C26092);
    gy[38] += (cnst1315 * C8346) - (cnst1315 * C11352);
    const double C9682 = C26039 + (xCD * C26070);
    const double C12688 = C26108 + (xCD * C26139);
    gy[42] += (cnst1315 * C9682) - (cnst1315 * C12688);
    const double C25678 = (cnst1889 - ((C27012 * C30841) * cnst5)) - C30846;
    const double C27041 = ((C28051 * cnst5) - ((C27025 * C30842) * cnst5)) -
                          ((C29194 * p) * cnst5);
    const double cnst2464 = (C27041 * be) * cnst5;
    const double C25686 = (cnst2464 - ((C25702 * C30841) * cnst5)) - C30847;
    const double C10907 = C25686 + (yCD * C25678);
    const double cnst2469 = C26886 * cnst5;
    const double C25609 =
        ((cnst1874 - ((C26869 * C30841) * cnst5)) + cnst2469) -
        ((C26887 * p) * cnst5);
    const double cnst2482 =
        ((-(((C26882 * C30842) + C33978) * cnst5)) * be) * cnst5;
    const double C25617 =
        ((cnst2482 - ((C25633 * C30841) * cnst5)) + (C26903 * cnst5)) -
        (((-(((C26887 * C30842) + C30827) * cnst5)) * p) * cnst5);
    const double C7901 = C25617 + (yCD * C25609);
    gx[37] += (cnst1315 * C7901) - (cnst1315 * C10907);
    const double C11575 = C25686 + (xCD * C25702);
    const double C8569 = C25617 + (xCD * C25633);
    gx[39] += (cnst1315 * C8569) - (cnst1315 * C11575);
    const double C25694 = (cnst2018 - ((C25725 * C30841) * cnst5)) - C30848;
    const double C11241 = C25694 + (zCD * C25678);
    const double C25625 =
        ((cnst2029 - ((C25656 * C30841) * cnst5)) + (C26920 * cnst5)) -
        (((-(((C26887 * C30844) + C30829) * cnst5)) * p) * cnst5);
    const double C8235 = C25625 + (zCD * C25609);
    gx[38] += (cnst1315 * C8235) - (cnst1315 * C11241);
    const double C12577 = C25694 + (xCD * C25725);
    const double C9571 = C25625 + (xCD * C25656);
    gx[42] += (cnst1315 * C9571) - (cnst1315 * C12577);
    const double C26047 = (cnst1874 - ((C28201 * C30842) * cnst5)) - C30907;
    const double C26031 =
        ((C28233 * cnst5) - ((C26047 * C30841) * cnst5)) -
        ((((cnst1881 - ((C28218 * C30842) * cnst5)) - C30915) * p) * cnst5);
    const double C8012 = C26031 + (yCD * C26023);
    const double C26116 =
        ((cnst1889 - ((C28340 * C30842) * cnst5)) + cnst1587) -
        ((C28402 * p) * cnst5);
    const double C26100 = -(((C26116 * C30841) + C30869) * cnst5);
    const double C11018 = C26100 + (yCD * C26092);
    gy[37] += (cnst1315 * C8012) - (cnst1315 * C11018);
    const double C8680 = C26031 + (xCD * C26047);
    const double C11686 = C26100 + (xCD * C26116);
    gy[39] += (cnst1315 * C8680) - (cnst1315 * C11686);
    const double C26062 = (cnst2029 - ((C26070 * C30842) * cnst5)) - C30909;
    const double C9348 = C26062 + (zCD * C26047);
    const double C26131 =
        ((cnst2018 - ((C26139 * C30842) * cnst5)) + (C28433 * cnst5)) -
        (((-(((C28402 * C30844) + C30902) * cnst5)) * p) * cnst5);
    const double C12354 = C26131 + (zCD * C26116);
    gy[41] += (cnst1315 * C9348) - (cnst1315 * C12354);
    const double C10016 = C26062 + (yCD * C26070);
    const double C13022 = C26131 + (yCD * C26139);
    gy[43] += (cnst1315 * C10016) - (cnst1315 * C13022);
    const double C27200 = ((C28095 * cnst5) - ((C27168 * C30844) * cnst5)) -
                          ((C30640 * p) * cnst5);
    const double cnst2581 = (C27200 * be) * cnst5;
    const double cnst2600 = ((C33727 - ((C29888 * C30797) * cnst2)) - C33769) -
                            ((C33238 * C33706) * cnst20);
    const double C29904 =
        (((C33674 * cnst5) - ((C29888 * C30844) * cnst5)) + (3 * C30937)) -
        (((cnst2600 + (3 * C33808)) * p) * cnst5);
    const double C26636 =
        (((cnst2581 - ((C26622 * C30844) * cnst5)) + (C29903 * cnst5)) +
         C30937) -
        ((C29904 * p) * cnst5);
    gz[26] += ((-(0.5 * C10461)) - (0.5 * C13467)) + (C26636 + (zCD * C26622));
    const double C25794 =
        (cnst182 - ((C27155 * C30844) * cnst5)) - ((C27265 * p) * cnst5);
    const double C28039 = (3 * C33792) - (((C27265 * C30797) * cnst2) +
                                          ((C31474 * C33706) * cnst20));
    const double cnst2628 = (((3 * C30807) - ((C27265 * C30844) * cnst5)) -
                             ((C28039 * p) * cnst5)) *
                            p;
    const double C25808 =
        (((C27280 * cnst5) - ((C25794 * C30844) * cnst5)) + C30807) -
        (cnst2628 * cnst5);
    gx[26] += ((-(0.5 * C10239)) - (0.5 * C13245)) + (C25808 + (zCD * C25794));
    const double C25771 = -(((C27155 * C30842) + C30810) * cnst5);
    const double C25778 =
        (C30807 - ((C25771 * C30842) * cnst5)) -
        ((((C30807 - ((C27219 * C30842) * cnst5)) - C30856) * p) * cnst5);
    gx[22] += ((-(0.5 * C8903)) - (0.5 * C11909)) + (C25778 + (yCD * C25771));
    const double C26177 = -(((C26208 * C30841) + C30875) * cnst5);
    gy[20] += ((-(0.5 * C8346)) - (0.5 * C11352)) + (C26177 + (zCD * C26161));
    gy[24] += ((-(0.5 * C9682)) - (0.5 * C12688)) + (C26177 + (xCD * C26208));
    const double cnst2671 =
        (((-(((C27025 * C30841) + C33982) * cnst5)) * be) * cnst5) -
        ((C25678 * C30841) * cnst5);
    const double cnst2678 =
        ((((cnst868 - ((C27029 * C30841) * cnst5)) + C30801) - C30854) * p) *
        cnst5;
    const double C10573 = ((cnst2671 + C30801) - cnst2678) + (xCD * C25678);
    const double C26864 = ((C27697 * cnst5) - ((C26882 * C30841) * cnst5)) -
                          ((C27713 * p) * cnst5);
    const double cnst2697 =
        (((C26864 * be) * cnst5) - ((C25609 * C30841) * cnst5)) +
        ((((cnst790 - (C30841 * cnst2469)) + C30825) - (C33651 * C30791)) *
         cnst5);
    const double cnst2713 = ((C33719 - ((C26887 * C30789) * cnst2)) - C33764) -
                            ((C31293 * C33699) * cnst20);
    const double C26870 =
        ((cnst1881 - ((C26887 * C30841) * cnst5)) + (3 * C30791)) -
        (((cnst2713 + ((3 * (C26869 - cnst1511)) * cnst78)) * p) * cnst5);
    const double C7568 =
        ((cnst2697 + C30791) - ((C26870 * p) * cnst5)) + (xCD * C25609);
    gx[36] += (cnst1315 * C7568) - (cnst1315 * C10573);
    const double C26185 = (cnst2352 - ((C28479 * C30842) * cnst5)) - C30912;
    const double cnst2728 =
        (C26185 * C30841) +
        (((cnst2171 - ((C28495 * C30842) * cnst5)) - C30919) * p);
    const double C26169 = -(cnst2728 * cnst5);
    gy[19] += ((-(0.5 * C8012)) - (0.5 * C11018)) + (C26169 + (yCD * C26161));
    gy[21] += ((-(0.5 * C8680)) - (0.5 * C11686)) + (C26169 + (xCD * C26185));
    const double C26200 = (cnst2581 - ((C26208 * C30842) * cnst5)) - C30913;
    gy[23] += ((-(0.5 * C9348)) - (0.5 * C12354)) + (C26200 + (zCD * C26185));
    gy[25] += ((-(0.5 * C10016)) - (0.5 * C13022)) + (C26200 + (yCD * C26208));
    const double C9014 =
        (((cnst2482 - ((C26047 * C30842) * cnst5)) + C30861) - C30908) +
        (yCD * C26047);
    const double cnst2777 = ((C33723 - ((C28402 * C30792) * cnst2)) - C33767) -
                            ((C32272 * C33705) * cnst20);
    const double C28418 =
        ((cnst1906 - ((C28402 * C30842) * cnst5)) + (3 * C30867)) -
        (((cnst2777 + (3 * cnst1608)) * p) * cnst5);
    const double C26123 =
        (((cnst2464 - ((C26116 * C30842) * cnst5)) + (C28417 * cnst5)) +
         C30867) -
        ((C28418 * p) * cnst5);
    const double C12020 = C26123 + (yCD * C26116);
    gy[40] += (cnst1315 * C9014) - (cnst1315 * C12020);
    const double C25786 = -(((C25794 * C30842) + C30811) * cnst5);
    gx[23] += ((-(0.5 * C9237)) - (0.5 * C12243)) + (C25786 + (zCD * C25771));
    gx[25] += ((-(0.5 * C9905)) - (0.5 * C12911)) + (C25786 + (yCD * C25794));
    const double C25747 = (cnst2352 - ((C27155 * C30841) * cnst5)) - C30850;
    const double cnst2804 =
        ((-(((C27168 * C30842) + C33985) * cnst5)) * be) * cnst5;
    const double C25755 =
        (cnst2804 - ((C25771 * C30841) * cnst5)) -
        (((-(((C27172 * C30842) + C30838) * cnst5)) * p) * cnst5);
    gx[19] += ((-(0.5 * C7901)) - (0.5 * C10907)) + (C25755 + (yCD * C25747));
    gx[21] += ((-(0.5 * C8569)) - (0.5 * C11575)) + (C25755 + (xCD * C25771));
    const double C25763 = (cnst2581 - ((C25794 * C30841) * cnst5)) - C30851;
    gx[20] += ((-(0.5 * C8235)) - (0.5 * C11241)) + (C25763 + (zCD * C25747));
    gx[24] += ((-(0.5 * C9571)) - (0.5 * C12577)) + (C25763 + (xCD * C25794));
    const double cnst2845 =
        ((((cnst2207 - ((C28540 * C30842) * cnst5)) + C30873) - C30918) * p) *
        cnst5;
    const double C15026 =
        (((cnst2804 - ((C26185 * C30842) * cnst5)) + C30873) - cnst2845) +
        (yCD * C26185);
    gy[22] += ((-(0.5 * C9014)) - (0.5 * C12020)) + C15026;
    const double cnst2858 =
        (((-(((C27168 * C30841) + C33984) * cnst5)) * be) * cnst5) -
        ((C25747 * C30841) * cnst5);
    const double cnst2865 =
        ((((cnst2171 - ((C27172 * C30841) * cnst5)) + C30807) - C30855) * p) *
        cnst5;
    gx[18] += ((-(0.5 * C7568)) - (0.5 * C10573)) +
              (((cnst2858 + C30807) - cnst2865) + (xCD * C25747));
}
