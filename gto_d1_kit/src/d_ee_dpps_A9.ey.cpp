/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2011_1(const double ae,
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
    const double C30949 = p + q;
    const double C33611 = C30949 * p;
    const double cnst2 = 1 / C33611;
    const double C30948 = p * q;
    const double cnst3 = 1 / p;
    const double cnst7 = 1 / q;
    const double C33604 =
        (((ae * yA) + (be * yB)) * cnst3) - (((ce * yC) + (de * yD)) * cnst7);
    const double C33638 = C33604 * C30948;
    const double cnst11 = 1 / (C30948 * (std::sqrt(C30949)));
    const double C33612 = std::pow(Pi, 2.5);
    const double C33646 = 4 * C33612;
    const double xAB = xA - xB;
    const double C33609 = bs[1];
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst18 =
        -(((ce * de) * cnst7) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst18);
    const double C33608 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C33608 * cnst3) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C33686 = kcd * (kab * C33608);
    const double C33732 = C33609 * C33686;
    const double C33600 =
        (((ae * xA) + (be * xB)) * cnst3) - (((ce * xC) + (de * xD)) * cnst7);
    const double C33616 = bs[2];
    const double C33645 = kcd * (kab * C30948);
    const double C33733 = (C33616 * C33645) * ae;
    const double cnst37 =
        ((((xAB * C33732) * cnst3) + ((C33600 * C33733) * cnst2)) * C33646) *
        cnst11;
    const double C30954 = -cnst37;
    const double C30763 = be * yAB;
    const double C33607 = bs[0];
    const double C33729 = C33607 * C33686;
    const double C33730 = (C33609 * C33645) * ae;
    const double cnst46 =
        ((((xAB * C33729) * cnst3) + ((C33600 * C33730) * cnst2)) * C33646) *
        cnst11;
    const double C27672 = -cnst46;
    const double C28188 =
        -(((C27672 * C30763) * cnst3) + ((C30954 * C33638) * cnst2));
    const double C30845 = C28188 * cnst1;
    const double C30768 = be * zAB;
    const double C30815 = C30768 + (de * zCD);
    const double C33606 =
        (((ae * zA) + (be * zB)) * cnst3) - (((ce * zC) + (de * zD)) * cnst7);
    const double C33639 = C33606 * C30948;
    const double C29490 =
        -(((C27672 * C30768) * cnst3) + ((C30954 * C33639) * cnst2));
    const double C33735 = C33616 * C33686;
    const double C33618 = bs[3];
    const double C33736 = (C33618 * C33645) * ae;
    const double cnst69 =
        ((((xAB * C33735) * cnst3) + ((C33600 * C33736) * cnst2)) * C33646) *
        cnst11;
    const double C31468 = -cnst69;
    const double C32733 =
        -(((C30954 * C30768) * cnst3) + ((C31468 * C33639) * cnst2));
    const double cnst76 = (C32733 * C30948) * cnst2;
    const double C29891 = -(((C29490 * C30763) * cnst3) + (C33604 * cnst76));
    const double C30919 = C29891 * cnst7;
    const double C30760 = be * xAB;
    const double cnst81 = 2 * ((C33612 * kab) * kcd);
    const double C30966 = (cnst81 * C33607) * cnst11;
    const double cnst85 = 1 / C30949;
    const double C30967 = (cnst81 * C33609) * cnst11;
    const double C34218 = (C30967 * q) * cnst85;
    const double cnst88 = ((C30966 * C30760) * cnst3) + (C33600 * C34218);
    const double C27668 = -cnst88;
    const double C31464 = (cnst81 * C33616) * cnst11;
    const double C34224 = (C31464 * q) * cnst85;
    const double C30946 = -(((C30967 * C30760) * cnst3) + (C33600 * C34224));
    const double cnst95 = (C30946 * q) * cnst85;
    const double cnst97 = (C27668 - cnst95) * cnst3;
    const double C33728 = ae * cnst97;
    const double C27126 =
        C33728 - (((C29490 * C30768) * cnst3) + (C33606 * cnst76));
    const double C33602 = 2 * p;
    const double cnst104 = 1 / (p * C33611);
    const double C33598 = ae * C30948;
    const double C34219 = C33600 * q;
    const double cnst105 = 1 / C33602;
    const double C31700 = (cnst81 * C33618) * cnst11;
    const double C34225 = (C31700 * q) * cnst85;
    const double C34232 = (C31464 - C34225) * cnst105;
    const double C34221 = C33606 * q;
    const double C33620 = bs[4];
    const double C31797 = (cnst81 * C33620) * cnst11;
    const double C33530 =
        -(((C31700 * C30768) * cnst3) + ((C31797 * C34221) * cnst85));
    const double C32444 = -(((C31464 * C30768) * cnst3) + (C33606 * C34225));
    const double C31621 =
        C34232 - (((C32444 * C30768) * cnst3) + ((C33530 * C34221) * cnst85));
    const double C34231 = (C30967 - C34224) * cnst105;
    const double C31203 = -(((C30967 * C30768) * cnst3) + (C33606 * C34224));
    const double cnst131 = (C32444 * q) * cnst85;
    const double C31114 =
        C34231 - (((C31203 * C30768) * cnst3) + (C33606 * cnst131));
    const double cnst137 =
        (-(((C31114 * C30760) * cnst3) + ((C31621 * C34219) * cnst85))) *
        C33598;
    const double cnst138 = cnst137 * cnst104;
    const double C33650 = C33602 * cnst138;
    const double C28466 = -(((C27126 * C30763) * cnst3) + (C33604 * C33650));
    const double C30838 = C28466 * p;
    const double C26317 = (C30845 - (C30815 * C30919)) - (C30838 * cnst7);
    const double C30898 = C29891 * cnst1;
    const double C30912 = C29891 * p;
    const double C28220 = -(((C28188 * C30815) + C30912) * cnst7);
    const double C30846 = C28220 * cnst1;
    const double C31744 =
        -(((C31700 * C30760) * cnst3) + ((C31797 * C34219) * cnst85));
    const double cnst161 = (C31744 * C33598) * cnst104;
    const double C33660 = C33602 * cnst161;
    const double C33253 = -(((C31468 * C30768) * cnst3) + (C33606 * C33660));
    const double cnst165 = (C33253 * C30948) * cnst2;
    const double cnst167 = (C32733 - cnst165) * cnst3;
    const double C33737 = (C31468 - C33660) * cnst105;
    const double C33740 = C33620 * C33686;
    const double C33741 = ((bs[5]) * C33645) * ae;
    const double cnst174 =
        ((((xAB * C33740) * cnst3) + ((C33600 * C33741) * cnst2)) * C33646) *
        cnst11;
    const double C31801 = -cnst174;
    const double C33738 = C33618 * C33686;
    const double C33739 = (C33620 * C33645) * ae;
    const double cnst183 =
        ((((xAB * C33738) * cnst3) + ((C33600 * C33739) * cnst2)) * C33646) *
        cnst11;
    const double C31704 = -cnst183;
    const double C33505 =
        -(((C31704 * C30768) * cnst3) + ((C31801 * C33639) * cnst2));
    const double C31625 =
        C33737 - (((C33253 * C30768) * cnst3) + ((C33505 * C33639) * cnst2));
    const double C31487 = -(((C31464 * C30760) * cnst3) + (C33600 * C34225));
    const double cnst199 = (C31487 * q) * cnst85;
    const double cnst201 = (C30946 - cnst199) * cnst3;
    const double C33734 = ae * cnst201;
    const double C31118 =
        C33734 - (((C32733 * C30768) * cnst3) + (C33606 * cnst165));
    const double C31424 =
        cnst167 - (((C31118 * C30768) * cnst3) + ((C31625 * C33639) * cnst2));
    const double cnst212 = (C29490 - cnst76) * cnst3;
    const double C27236 =
        cnst212 - (((C27126 * C30768) * cnst3) + (C33606 * C33650));
    const double cnst221 =
        ((-(((C27236 * C30763) * cnst3) + ((C31424 * C33638) * cnst2))) * p) *
        cnst7;
    const double C28496 = (C30919 - ((C28466 * C30815) * cnst7)) - cnst221;
    const double C30839 = C28496 * p;
    const double C22345 =
        (((C30846 - ((C26317 * C30815) * cnst7)) + C30898) - (C30839 * cnst7)) +
        (zCD * C26317);
    const double res0 = cnst0 * C22345;
    gx[17] += res0;
    gy[35] += res0;
    gz[8] += cnst0 * C22345;
    const double cnst229 =
        ((((yAB * C33732) * cnst3) + ((C33604 * C33733) * cnst2)) * C33646) *
        cnst11;
    const double C31852 = -cnst229;
    const double cnst238 =
        ((((yAB * C33729) * cnst3) + ((C33604 * C33730) * cnst2)) * C33646) *
        cnst11;
    const double C28979 = -cnst238;
    const double C29674 =
        -(((C28979 * C30768) * cnst3) + ((C31852 * C33639) * cnst2));
    const double C30899 = C29674 * cnst1;
    const double C30812 = C30760 + (de * xCD);
    const double cnst247 = ((C30966 * C30763) * cnst3) + (C33604 * C34218);
    const double C28022 = -cnst247;
    const double C31172 = -(((C30967 * C30763) * cnst3) + (C33604 * C34224));
    const double cnst253 = (C31172 * q) * cnst85;
    const double cnst255 = (C28022 - cnst253) * cnst3;
    const double C33742 = ae * cnst255;
    const double C31853 =
        -(((C30954 * C30763) * cnst3) + ((C31468 * C33638) * cnst2));
    const double cnst264 = (C31853 * C30948) * cnst2;
    const double C28172 =
        C33742 - (((C28188 * C30760) * cnst3) + (C33600 * cnst264));
    const double C32399 = -(((C31464 * C30763) * cnst3) + (C33604 * C34225));
    const double cnst274 = (C32399 * q) * cnst85;
    const double cnst276 = (C31172 - cnst274) * cnst3;
    const double C33744 = ae * cnst276;
    const double C32374 = -(((C31468 * C30763) * cnst3) + (C33604 * C33660));
    const double cnst284 = (C32374 * C30948) * cnst2;
    const double C31882 =
        C33744 - (((C31853 * C30760) * cnst3) + (C33600 * cnst284));
    const double cnst288 = (C31882 * C30948) * cnst2;
    const double C29538 = -(((C28172 * C30768) * cnst3) + (C33606 * cnst288));
    const double C30882 = C29538 * p;
    const double C26615 = (C30899 - (C30812 * C30919)) - (C30882 * cnst7);
    const double C30855 = C28979 * cnst1;
    const double cnst293 = C29674 * cnst7;
    const double cnst304 =
        ((((yAB * C33735) * cnst3) + ((C33604 * C33736) * cnst2)) * C33646) *
        cnst11;
    const double C32359 = -cnst304;
    const double C32805 =
        -(((C31852 * C30768) * cnst3) + ((C32359 * C33639) * cnst2));
    const double cnst311 = (C32805 * C30948) * cnst2;
    const double C28450 =
        C33742 - (((C29674 * C30768) * cnst3) + (C33606 * cnst311));
    const double C30837 = C28450 * cnst1;
    const double C28572 = (C30855 - (C30815 * cnst293)) - (C33602 * C30837);
    const double C30852 = C28572 * cnst1;
    const double C30825 = C28172 * cnst1;
    const double C34220 = C33604 * q;
    const double C33652 =
        (-(((C31114 * C30763) * cnst3) + ((C31621 * C34220) * cnst85))) *
        C33598;
    const double C33695 = C33652 * cnst104;
    const double C33664 = C33602 * C33695;
    const double C33743 = (C28450 - C33664) * cnst105;
    const double C33634 = C33600 * C30948;
    const double C32207 =
        -(((C31118 * C30763) * cnst3) + ((C31625 * C33638) * cnst2));
    const double C30862 =
        (C33743 - (((C28466 * C30760) * cnst3) + ((C32207 * C33634) * cnst2))) *
        p;
    const double C30875 = C30862 * cnst7;
    const double C28296 = (C30825 - ((C29538 * C30815) * cnst7)) - C30875;
    const double C30830 = C28296 * p;
    const double C30872 = C30830 * cnst7;
    const double C26286 = (C30852 - ((C26317 * C30812) * cnst7)) - C30872;
    const double C20341 = C26286 + (zCD * C26615);
    gy[29] += cnst0 * C20341;
    gx[11] += cnst0 * C20341;
    gz[2] += cnst0 * C20341;
    const double C21677 = C26286 + (xCD * C26317);
    gy[33] += cnst0 * C21677;
    gx[15] += cnst0 * C21677;
    gz[6] += cnst0 * C21677;
    const double C30901 = C29490 * cnst1;
    const double C30813 = C30763 + (de * yCD);
    const double C26983 =
        C33728 - (((C28188 * C30763) * cnst3) + (C33604 * cnst264));
    const double C32639 =
        -(((C31700 * C30763) * cnst3) + ((C31797 * C34220) * cnst85));
    const double C31591 =
        C34232 - (((C32399 * C30763) * cnst3) + ((C32639 * C34220) * cnst85));
    const double C31041 =
        C34231 - (((C31172 * C30763) * cnst3) + (C33604 * cnst274));
    const double cnst364 =
        (-(((C31041 * C30760) * cnst3) + ((C31591 * C34219) * cnst85))) *
        C33598;
    const double cnst365 = cnst364 * cnst104;
    const double C33649 = C33602 * cnst365;
    const double C29629 = -(((C26983 * C30768) * cnst3) + (C33606 * C33649));
    const double C30888 = C29629 * p;
    const double C26639 = (C30901 - (C30813 * C30919)) - (C30888 * cnst7);
    const double C30796 = C27672 * cnst1;
    const double cnst370 = C29490 * cnst7;
    const double C30778 = C27126 * cnst1;
    const double C27251 = (C30796 - (C30815 * cnst370)) - (C33602 * C30778);
    const double C30793 = C27251 * cnst1;
    const double C30772 = C26983 * cnst1;
    const double C33731 = (C27126 - C33650) * cnst105;
    const double C30808 =
        (C33731 - (((C28466 * C30763) * cnst3) + ((C32207 * C33638) * cnst2))) *
        p;
    const double C30820 = C30808 * cnst7;
    const double C27110 = (C30772 - ((C29629 * C30815) * cnst7)) - C30820;
    const double C30777 = C27110 * p;
    const double C30817 = C30777 * cnst7;
    const double C25964 = (C30793 - ((C26317 * C30813) * cnst7)) - C30817;
    const double C24238 = C25964 + (zCD * C26639);
    gx[14] += cnst0 * C24238;
    gy[32] += cnst0 * C24238;
    gz[5] += cnst0 * C24238;
    const double C24906 = C25964 + (yCD * C26317);
    gx[16] += cnst0 * C24906;
    gy[34] += cnst0 * C24906;
    gz[7] += cnst0 * C24906;
    const double cnst393 =
        ((((zAB * C33729) * cnst3) + ((C33606 * C33730) * cnst2)) * C33646) *
        cnst11;
    const double C30281 = -cnst393;
    const double C30911 = C30281 * cnst1;
    const double cnst399 = ((C30966 * C30768) * cnst3) + (C33606 * C34218);
    const double C28066 = -cnst399;
    const double cnst401 = (C31203 * q) * cnst85;
    const double cnst403 = (C28066 - cnst401) * cnst3;
    const double C33746 = ae * cnst403;
    const double C29613 =
        C33746 - (((C29674 * C30763) * cnst3) + (C33604 * cnst311));
    const double C30887 = C29613 * cnst1;
    const double C29690 = (C30911 - (C30813 * cnst293)) - (C33602 * C30887);
    const double cnst409 = C29690 * cnst1;
    const double C29474 =
        C33746 - (((C29490 * C30760) * cnst3) + (C33600 * cnst76));
    const double C30881 = C29474 * cnst1;
    const double cnst421 = (C31203 - cnst131) * cnst3;
    const double C33748 = ae * cnst421;
    const double cnst427 = (C32639 * C33598) * cnst104;
    const double C33667 = C33602 * cnst427;
    const double C33282 = -(((C32359 * C30768) * cnst3) + (C33606 * C33667));
    const double cnst431 = (C33282 * C30948) * cnst2;
    const double C32820 =
        C33748 - (((C32805 * C30763) * cnst3) + (C33604 * cnst431));
    const double C33669 = (C32820 * C30948) * cnst2;
    const double cnst434 = (C29613 - C33669) * cnst105;
    const double C32628 =
        -(((C31704 * C30763) * cnst3) + ((C31801 * C33638) * cnst2));
    const double C31595 =
        C33737 - (((C32374 * C30763) * cnst3) + ((C32628 * C33638) * cnst2));
    const double C31045 =
        C33734 - (((C31853 * C30763) * cnst3) + (C33604 * cnst284));
    const double cnst454 =
        (-(((C31045 * C30768) * cnst3) + ((C31595 * C33639) * cnst2))) * C33634;
    const double C30916 =
        (cnst434 - (((C29629 * C30760) * cnst3) + (cnst454 * cnst2))) * p;
    const double C30930 = C30916 * cnst7;
    const double C29553 = (C30881 - ((C29538 * C30813) * cnst7)) - C30930;
    const double C30927 = (C29553 * p) * cnst7;
    const double C26623 = (cnst409 - ((C26639 * C30812) * cnst7)) - C30927;
    const double C17112 = C26623 + (yCD * C26615);
    gz[1] += cnst0 * C17112;
    gx[10] += cnst0 * C17112;
    gy[28] += cnst0 * C17112;
    const double C17780 = C26623 + (xCD * C26639);
    gz[3] += cnst0 * C17780;
    gx[12] += cnst0 * C17780;
    gy[30] += cnst0 * C17780;
    const double C29506 = -(((C29490 * C30813) + C30912) * cnst7);
    const double cnst464 = C29506 * cnst1;
    const double cnst473 = (C31853 - cnst284) * cnst3;
    const double C31334 =
        cnst473 - (((C31045 * C30763) * cnst3) + ((C31595 * C33638) * cnst2));
    const double cnst482 = (C28188 - cnst264) * cnst3;
    const double C27048 =
        cnst482 - (((C26983 * C30763) * cnst3) + (C33604 * C33649));
    const double cnst490 =
        (-(((C27048 * C30768) * cnst3) + ((C31334 * C33639) * cnst2))) * p;
    const double C29644 =
        (C30919 - ((C29629 * C30813) * cnst7)) - (cnst490 * cnst7);
    const double C30889 = C29644 * p;
    const double C18114 = (((cnst464 - ((C26639 * C30813) * cnst7)) + C30898) -
                           (C30889 * cnst7)) +
                          (yCD * C26639);
    const double res1 = cnst0 * C18114;
    gx[13] += res1;
    gz[4] += res1;
    gy[31] += cnst0 * C18114;
    const double cnst500 = ((-(((C29674 * C30812) + C30912) * cnst7)) * cnst1) -
                           ((C26615 * C30812) * cnst7);
    const double C33745 = (C32359 - C33667) * cnst105;
    const double cnst510 =
        (C33745 - (((C32374 * C30760) * cnst3) + ((C32628 * C33634) * cnst2))) *
        C33634;
    const double C32133 =
        cnst473 - (((C31882 * C30760) * cnst3) + (cnst510 * cnst2));
    const double C28189 =
        cnst482 - (((C28172 * C30760) * cnst3) + (C33600 * cnst288));
    const double C30913 =
        (-(((C28189 * C30768) * cnst3) + ((C32133 * C33639) * cnst2))) * p;
    const double cnst526 =
        (((C30919 - ((C29538 * C30812) * cnst7)) - (C30913 * cnst7)) * p) *
        cnst7;
    const double C16778 = ((cnst500 + C30898) - cnst526) + (xCD * C26615);
    const double res2 = cnst0 * C16778;
    gy[27] += res2;
    gz[0] += res2;
    gx[9] += cnst0 * C16778;
    const double C33596 = ae * cnst3;
    const double C33675 = C33596 * C34218;
    const double C33632 = C33596 - 1;
    const double C33674 = C33632 * C30966;
    const double C26857 = ((C33674 - ((C27672 * C30760) * cnst3)) - C33675) -
                          ((C30954 * C33634) * cnst2);
    const double C30786 = C26857 * cnst1;
    const double C27405 = cnst399 + C29474;
    const double C30810 = C27405 * cnst7;
    const double C33681 = (C31114 * C33598) * cnst104;
    const double C34230 = (C30966 - C34218) * cnst105;
    const double C27139 =
        C34230 - (((C28066 * C30768) * cnst3) + (C33606 * cnst401));
    const double C33680 = C33632 * C27139;
    const double C27143 =
        ((C33680 - ((C27126 * C30760) * cnst3)) - C33681) - (C33600 * C33650);
    const double C30779 = C27143 * p;
    const double C25903 = (C30786 - (C30815 * C30810)) - (C30779 * cnst7);
    const double C30790 = C27405 * cnst1;
    const double C26891 = -(((C26857 * C30815) + (C27405 * p)) * cnst7);
    const double C30787 = C26891 * cnst1;
    const double C33653 = (cnst421 - (((C31114 * C30768) * cnst3) +
                                      ((C31621 * C34221) * cnst85))) *
                          C33598;
    const double C33697 = C33653 * cnst104;
    const double C30611 =
        cnst403 - (((C27139 * C30768) * cnst3) + ((C31114 * C34221) * cnst85));
    const double C33696 = C33632 * C30611;
    const double C27953 = ((C33696 - ((C27236 * C30760) * cnst3)) - C33697) -
                          ((C31424 * C33634) * cnst2);
    const double C30780 =
        ((C30810 - ((C27143 * C30815) * cnst7)) - ((C27953 * p) * cnst7)) * p;
    const double C22234 =
        (((C30787 - ((C25903 * C30815) * cnst7)) + C30790) - (C30780 * cnst7)) +
        (zCD * C25903);
    gx[35] += cnst0 * C22234;
    const double C27270 = cnst247 + C28172;
    const double cnst579 = ((C28066 * C30763) * cnst3) + (C33604 * cnst401);
    const double C30788 = (cnst579 + C29538) * p;
    const double C25834 = -(((C27270 * C30815) + C30788) * cnst7);
    const double C30783 = C27270 * cnst1;
    const double C33930 = C28022 * cnst1;
    const double C27553 = -cnst579;
    const double C29269 =
        -(((C27139 * C30763) * cnst3) + ((C31114 * C34220) * cnst85));
    const double C33924 = C29269 * p;
    const double C27583 =
        (C33930 - ((C27553 * C30815) * cnst7)) - (C33924 * cnst7);
    const double C30789 = (C28296 - C27583) * p;
    const double C19228 =
        ((C30783 - ((C25834 * C30815) * cnst7)) - (C30789 * cnst7)) +
        (zCD * C25834);
    gx[8] += cnst0 * C19228;
    const double C30153 = cnst247 + C28450;
    const double cnst600 = ((C28022 * C30760) * cnst3) + (C33600 * cnst253);
    const double C30903 = (cnst600 + C28466) * p;
    const double C26753 = -(((C30153 * C30812) + C30903) * cnst7);
    const double C30910 = C30153 * cnst1;
    const double C27283 = -cnst600;
    const double C26853 =
        C34230 - (((C27668 * C30760) * cnst3) + (C33600 * cnst95));
    const double C30982 =
        C34231 - (((C30946 * C30760) * cnst3) + (C33600 * cnst199));
    const double C28037 =
        -(((C26853 * C30763) * cnst3) + ((C30982 * C34220) * cnst85));
    const double C33917 = C28037 * p;
    const double C27264 =
        (C33930 - ((C27283 * C30812) * cnst7)) - (C33917 * cnst7);
    const double C28451 = (C30837 - ((C28466 * C30812) * cnst7)) - C30875;
    const double C26752 = (C30910 - ((C26753 * C30812) * cnst7)) -
                          (((C28451 - C27264) * p) * cnst7);
    gz[9] += cnst0 * (C26752 + (xCD * C26753));
    const double C28589 = cnst88 + C26983;
    const double cnst633 = ((C28066 * C30760) * cnst3) + (C33600 * cnst401);
    const double C30847 = (cnst633 + C29629) * p;
    const double C26248 = -(((C28589 * C30815) + C30847) * cnst7);
    const double C30842 = C28589 * cnst1;
    const double C33931 = C27668 * cnst1;
    const double C27418 = -cnst633;
    const double C27920 =
        -(((C27139 * C30760) * cnst3) + ((C31114 * C34219) * cnst85));
    const double C33923 = C27920 * p;
    const double C27450 =
        (C33931 - ((C27418 * C30815) * cnst7)) - (C33923 * cnst7);
    const double C30848 = (C27110 - C27450) * p;
    const double C19339 =
        ((C30842 - ((C26248 * C30815) * cnst7)) - (C30848 * cnst7)) +
        (zCD * C26248);
    gy[8] += cnst0 * C19339;
    const double C30022 = cnst88 + C27126;
    const double C26708 = -(((C30022 * C30813) + C30903) * cnst7);
    const double C30905 = C30022 * cnst1;
    const double C26996 =
        C34230 - (((C28022 * C30763) * cnst3) + (C33604 * cnst253));
    const double C27803 =
        -(((C26996 * C30760) * cnst3) + ((C31041 * C34219) * cnst85));
    const double C33921 = C27803 * p;
    const double C27298 =
        (C33931 - ((C27283 * C30813) * cnst7)) - (C33921 * cnst7);
    const double C27205 = (C30778 - ((C28466 * C30813) * cnst7)) - C30820;
    const double C30909 = (C27205 - C27298) * p;
    const double C21120 =
        ((C30905 - ((C26708 * C30813) * cnst7)) - (C30909 * cnst7)) +
        (yCD * C26708);
    gz[31] += cnst0 * C21120;
    const double C28372 = ((C33674 - ((C28979 * C30763) * cnst3)) - C33675) -
                          ((C31852 * C33638) * cnst2);
    const double C30843 = C28372 * cnst1;
    const double C28851 = cnst399 + C29613;
    const double C30870 = C28851 * cnst7;
    const double C28511 =
        ((C33680 - ((C28450 * C30763) * cnst3)) - C33681) - (C33604 * C33664);
    const double C30840 = C28511 * p;
    const double C26386 = (C30843 - (C30815 * C30870)) - (C30840 * cnst7);
    const double C30854 = C28851 * cnst1;
    const double C28404 = -(((C28372 * C30815) + (C28851 * p)) * cnst7);
    const double C30844 = C28404 * cnst1;
    const double cnst700 = (C32805 - cnst431) * cnst3;
    const double cnst707 =
        ((((yAB * C33740) * cnst3) + ((C33604 * C33741) * cnst2)) * C33646) *
        cnst11;
    const double C32681 = -cnst707;
    const double cnst716 =
        ((((yAB * C33738) * cnst3) + ((C33604 * C33739) * cnst2)) * C33646) *
        cnst11;
    const double C32585 = -cnst716;
    const double C33520 =
        -(((C32585 * C30768) * cnst3) + ((C32681 * C33639) * cnst2));
    const double C32507 =
        C33745 - (((C33282 * C30768) * cnst3) + ((C33520 * C33639) * cnst2));
    const double C32012 =
        C33744 - (((C32805 * C30768) * cnst3) + (C33606 * cnst431));
    const double C32309 =
        cnst700 - (((C32012 * C30768) * cnst3) + ((C32507 * C33639) * cnst2));
    const double cnst737 = (C29674 - cnst311) * cnst3;
    const double C28557 =
        cnst737 - (((C28450 * C30768) * cnst3) + (C33606 * C33664));
    const double C29288 = ((C33696 - ((C28557 * C30763) * cnst3)) - C33697) -
                          ((C32309 * C33638) * cnst2);
    const double C30841 =
        ((C30870 - ((C28511 * C30815) * cnst7)) - ((C29288 * p) * cnst7)) * p;
    const double C25351 =
        (((C30844 - ((C26386 * C30815) * cnst7)) + C30854) - (C30841 * cnst7)) +
        (zCD * C26386);
    gy[17] += cnst0 * C25351;
    const double C25880 = -(((C27405 * C30813) + C30788) * cnst7);
    const double C33932 = C28066 * cnst1;
    const double C29453 =
        -(((C26996 * C30768) * cnst3) + ((C31041 * C34221) * cnst85));
    const double C33922 = C29453 * p;
    const double C27568 =
        (C33932 - ((C27553 * C30813) * cnst7)) - (C33922 * cnst7);
    const double C25887 = (C30790 - ((C25880 * C30813) * cnst7)) -
                          (((C29553 - C27568) * p) * cnst7);
    gx[31] += cnst0 * (C25887 + (yCD * C25880));
    const double C26339 = -(((C28851 * C30812) + C30847) * cnst7);
    const double C28081 =
        -(((C26853 * C30768) * cnst3) + ((C30982 * C34221) * cnst85));
    const double C33920 = C28081 * p;
    const double C27400 =
        (C33932 - ((C27418 * C30812) * cnst7)) - (C33920 * cnst7);
    const double C29614 = (C30887 - ((C29629 * C30812) * cnst7)) - C30930;
    const double C26338 = (C30854 - ((C26339 * C30812) * cnst7)) -
                          (((C29614 - C27400) * p) * cnst7);
    gy[9] += cnst0 * (C26338 + (xCD * C26339));
    const double C30804 = C27270 * cnst7;
    const double C33679 = (C31041 * C33598) * cnst104;
    const double C33678 = C33632 * C26996;
    const double C27000 =
        ((C33678 - ((C26983 * C30760) * cnst3)) - C33679) - (C33600 * C33649);
    const double C30773 = C27000 * p;
    const double C25811 = (C30786 - (C30813 * C30804)) - (C30773 * cnst7);
    const double C26874 = -(((C26857 * C30813) + (C27270 * p)) * cnst7);
    const double C33651 = (cnst276 - (((C31041 * C30763) * cnst3) +
                                      ((C31591 * C34220) * cnst85))) *
                          C33598;
    const double C33693 = C33651 * cnst104;
    const double C29165 =
        cnst255 - (((C26996 * C30763) * cnst3) + ((C31041 * C34220) * cnst85));
    const double C33692 = C33632 * C29165;
    const double C27821 = ((C33692 - ((C27048 * C30760) * cnst3)) - C33693) -
                          ((C31334 * C33634) * cnst2);
    const double C30774 =
        ((C30804 - ((C27000 * C30813) * cnst7)) - ((C27821 * p) * cnst7)) * p;
    const double C25818 =
        (((C26874 * cnst1) - ((C25811 * C30813) * cnst7)) + C30783) -
        (C30774 * cnst7);
    gx[4] += cnst0 * (C25818 + (yCD * C25811));
    const double cnst826 = 0.5 * cnst0;
    const double C26477 = -(((C29613 * C30812) + C30888) * cnst7);
    const double C10766 =
        ((C30887 - ((C26477 * C30812) * cnst7)) - ((C29614 * p) * cnst7)) +
        (xCD * C26477);
    const double C32762 =
        C33748 - (((C32733 * C30760) * cnst3) + (C33600 * cnst165));
    const double cnst847 = (C32762 * C30948) * cnst2;
    const double C29491 =
        cnst212 - (((C29474 * C30760) * cnst3) + (C33600 * cnst847));
    const double C26408 =
        (cnst370 - ((C29474 * C30812) * cnst7)) - ((C29491 * p) * cnst7);
    const double cnst856 =
        ((C30911 - (C30812 * cnst370)) - (C33602 * C30881)) * cnst7;
    const double cnst874 =
        ((((zAB * C33735) * cnst3) + ((C33606 * C33736) * cnst2)) * C33646) *
        cnst11;
    const double C33238 = -cnst874;
    const double cnst876 = (C33530 * C33598) * cnst104;
    const double C33672 = C33602 * cnst876;
    const double C33749 = (C33238 - C33672) * cnst105;
    const double cnst882 =
        (C33749 - (((C33253 * C30760) * cnst3) + ((C33505 * C33634) * cnst2))) *
        C33634;
    const double C33013 =
        cnst167 - (((C32762 * C30760) * cnst3) + (cnst882 * cnst2));
    const double C30296 =
        ((3 * (C29474 - cnst847)) * cnst105) -
        (((C29491 * C30760) * cnst3) + ((C33013 * C33634) * cnst2));
    const double cnst894 = (((3 * C30881) - ((C29491 * C30812) * cnst7)) -
                            ((C30296 * p) * cnst7)) *
                           p;
    const double C7760 = (((cnst856 - ((C26408 * C30812) * cnst7)) + C30881) -
                          (cnst894 * cnst7)) +
                         (xCD * C26408);
    gz[36] += (cnst826 * C7760) - (cnst826 * C10766);
    const double cnst903 =
        ((((zAB * C33732) * cnst3) + ((C33606 * C33733) * cnst2)) * C33646) *
        cnst11;
    const double C32732 = -cnst903;
    const double C29858 = ((C33674 - ((C30281 * C30768) * cnst3)) - C33675) -
                          ((C32732 * C33639) * cnst2);
    const double C30906 = C29858 * cnst1;
    const double C30925 = C30022 * cnst7;
    const double C33677 = (C30982 * C33598) * cnst104;
    const double C33676 = C33632 * C26853;
    const double C29583 =
        ((C33676 - ((C29474 * C30768) * cnst3)) - C33677) - (C33606 * cnst847);
    const double C30885 = C29583 * p;
    const double C26684 = (C30906 - (C30812 * C30925)) - (C30885 * cnst7);
    const double cnst925 =
        ((-(((C29858 * C30812) + (C30022 * p)) * cnst7)) * cnst1) -
        ((C26684 * C30812) * cnst7);
    const double C31575 =
        C34232 - (((C31487 * C30760) * cnst3) + ((C31744 * C34219) * cnst85));
    const double C33648 = (cnst201 - (((C30982 * C30760) * cnst3) +
                                      ((C31575 * C34219) * cnst85))) *
                          C33598;
    const double C33689 = C33648 * cnst104;
    const double C27684 =
        cnst97 - (((C26853 * C30760) * cnst3) + ((C30982 * C34219) * cnst85));
    const double C33688 = C33632 * C27684;
    const double C30354 = ((C33688 - ((C29491 * C30768) * cnst3)) - C33689) -
                          ((C33013 * C33639) * cnst2);
    const double C30915 = C30354 * p;
    const double cnst953 =
        (((C30925 - ((C29583 * C30812) * cnst7)) - (C30915 * cnst7)) * p) *
        cnst7;
    gz[27] += cnst0 * (((cnst925 + C30905) - cnst953) + (xCD * C26684));
    const double C30863 = C28589 * cnst7;
    const double C28236 =
        ((C33676 - ((C28172 * C30763) * cnst3)) - C33677) - (C33604 * cnst288);
    const double C30826 = C28236 * p;
    const double C26201 = (C30843 - (C30812 * C30863)) - (C30826 * cnst7);
    const double cnst969 =
        ((-(((C28372 * C30812) + (C28589 * p)) * cnst7)) * cnst1) -
        ((C26201 * C30812) * cnst7);
    const double C29023 = ((C33688 - ((C28189 * C30763) * cnst3)) - C33689) -
                          ((C32133 * C33638) * cnst2);
    const double C30857 = C29023 * p;
    const double cnst982 =
        (((C30863 - ((C28236 * C30812) * cnst7)) - (C30857 * cnst7)) * p) *
        cnst7;
    gy[0] += cnst0 * (((cnst969 + C30842) - cnst982) + (xCD * C26201));
    const double C30926 = C30153 * cnst7;
    const double C29722 =
        ((C33678 - ((C29613 * C30768) * cnst3)) - C33679) - (C33606 * C33669);
    const double C30891 = C29722 * p;
    const double C26777 = (C30906 - (C30813 * C30926)) - (C30891 * cnst7);
    const double C30907 =
        (-(((C29858 * C30813) + (C30153 * p)) * cnst7)) * cnst1;
    const double cnst1007 =
        (C33749 - (((C33282 * C30763) * cnst3) + ((C33520 * C33638) * cnst2))) *
        C33638;
    const double C33101 =
        cnst700 - (((C32820 * C30763) * cnst3) + (cnst1007 * cnst2));
    const double C29675 =
        cnst737 - (((C29613 * C30763) * cnst3) + (C33604 * C33669));
    const double C30500 = ((C33692 - ((C29675 * C30768) * cnst3)) - C33693) -
                          ((C33101 * C33639) * cnst2);
    const double C30922 = C30500 * p;
    const double cnst1024 =
        (((C30926 - ((C29722 * C30813) * cnst7)) - (C30922 * cnst7)) * p) *
        cnst7;
    const double C24126 =
        (((C30907 - ((C26777 * C30813) * cnst7)) + C30910) - cnst1024) +
        (yCD * C26777);
    gz[13] += cnst0 * C24126;
    const double C26432 = -(((C29474 * C30813) + C30882) * cnst7);
    const double C9096 =
        ((C30881 - ((C26432 * C30813) * cnst7)) - C30927) + (yCD * C26432);
    const double C26501 =
        (cnst293 - ((C29613 * C30813) * cnst7)) - ((C29675 * p) * cnst7);
    const double C30471 = (3 * cnst434) - (((C29675 * C30763) * cnst3) +
                                           ((C33101 * C33638) * cnst2));
    const double cnst1056 = (((3 * C30887) - ((C29675 * C30813) * cnst7)) -
                             ((C30471 * p) * cnst7)) *
                            p;
    const double C26508 =
        (((C29690 * cnst7) - ((C26501 * C30813) * cnst7)) + C30887) -
        (cnst1056 * cnst7);
    const double C12102 = C26508 + (yCD * C26501);
    gz[40] += (cnst826 * C9096) - (cnst826 * C12102);
    const double cnst1059 = C27283 * be;
    const double C33699 = C33596 * C34224;
    const double C33698 = C33632 * C30967;
    const double C30953 = ((C33698 - ((C30954 * C30760) * cnst3)) - C33699) -
                          ((C31468 * C33634) * cnst2);
    const double cnst1071 = (C30953 * C30948) * cnst2;
    const double cnst1079 = (((C33632 * C27668) - ((C26857 * C30760) * cnst3)) -
                             (C33596 * cnst95)) -
                            (C33600 * cnst1071);
    const double C26840 = cnst1079 + C33728;
    const double C33710 = C33596 * C34225;
    const double C33709 = C33632 * C31464;
    const double C31491 =
        ((C33709 - ((C31468 * C30760) * cnst3)) - C33710) - (C33600 * C33660);
    const double cnst1088 = (C31491 * C30948) * cnst2;
    const double cnst1096 = (((C33632 * C30946) - ((C30953 * C30760) * cnst3)) -
                             (C33596 * cnst199)) -
                            (C33600 * cnst1088);
    const double C30986 = cnst1096 + C33734;
    const double cnst1098 = (C30986 * C30948) * cnst2;
    const double C26907 = -(((C26840 * C30763) * cnst3) + (C33604 * cnst1098));
    const double C30765 = C26907 * p;
    const double C25787 =
        (C30845 - ((cnst1059 + (C27270 * C30812)) * cnst7)) - (C30765 * cnst7);
    const double cnst1103 = C28188 * cnst7;
    const double C27063 = (C30796 - (C30813 * cnst1103)) - (C33602 * C30772);
    const double cnst1107 = C27063 * cnst1;
    const double cnst1108 = C27298 * be;
    const double C30762 = C26840 * cnst1;
    const double cnst1116 = (C26983 - C33649) * cnst105;
    const double C33705 = (C31591 * C33598) * cnst104;
    const double C33704 = C33632 * C31041;
    const double C31287 = ((C33704 - ((C31045 * C30760) * cnst3)) - C33705) -
                          ((C31595 * C33634) * cnst2);
    const double cnst1130 =
        (((C33632 * C27803) - ((C27000 * C30760) * cnst3)) - cnst365) -
        ((C31287 * C33634) * cnst2);
    const double C30818 = ((cnst1130 + cnst1116) * p) * cnst7;
    const double C30814 =
        (((C30762 - ((C26907 * C30813) * cnst7)) - C30818) * p) * cnst7;
    const double C25795 =
        (cnst1107 - ((cnst1108 + (C25811 * C30812)) * cnst7)) - C30814;
    gx[1] += cnst0 * (C25795 + (yCD * C25787));
    gx[3] += cnst0 * (C25795 + (xCD * C25811));
    const double cnst1132 = C27418 * be;
    const double C26952 = -(((C26840 * C30768) * cnst3) + (C33606 * cnst1098));
    const double C30770 = C26952 * p;
    const double C25856 =
        (C30901 - ((cnst1132 + (C27405 * C30812)) * cnst7)) - (C30770 * cnst7);
    const double cnst1143 = C27450 * be;
    const double C33707 = (C31621 * C33598) * cnst104;
    const double C33706 = C33632 * C31114;
    const double C31318 = ((C33706 - ((C31118 * C30760) * cnst3)) - C33707) -
                          ((C31625 * C33634) * cnst2);
    const double cnst1164 =
        (((C33632 * C27920) - ((C27143 * C30760) * cnst3)) - cnst138) -
        ((C31318 * C33634) * cnst2);
    const double C30819 = ((cnst1164 + C33731) * p) * cnst7;
    const double C30816 =
        (((C30762 - ((C26952 * C30815) * cnst7)) - C30819) * p) * cnst7;
    const double C25872 =
        (C30793 - ((cnst1143 + (C25903 * C30812)) * cnst7)) - C30816;
    gx[29] += cnst0 * (C25872 + (zCD * C25856));
    gx[33] += cnst0 * (C25872 + (xCD * C25903));
    const double C31925 = ((C33698 - ((C31852 * C30763) * cnst3)) - C33699) -
                          ((C32359 * C33638) * cnst2);
    const double cnst1179 = (C31925 * C30948) * cnst2;
    const double cnst1185 = (((C33632 * C28022) - ((C28372 * C30763) * cnst3)) -
                             (C33596 * cnst253)) -
                            (C33604 * cnst1179);
    const double C28311 = cnst1185 + C33742;
    const double C30831 = C28311 * cnst1;
    const double C28388 =
        (C30855 - (((C28022 * be) + (C28372 * C30813)) * cnst7)) -
        (C33602 * C30831);
    const double C32404 =
        ((C33709 - ((C32359 * C30763) * cnst3)) - C33710) - (C33604 * C33667);
    const double cnst1200 = (C32404 * C30948) * cnst2;
    const double cnst1208 = (((C33632 * C31172) - ((C31925 * C30763) * cnst3)) -
                             (C33596 * cnst274)) -
                            (C33604 * cnst1200);
    const double C31940 = cnst1208 + C33744;
    const double C33663 = (C31940 * C30948) * cnst2;
    const double C28327 = -(((C28311 * C30760) * cnst3) + (C33600 * C33663));
    const double C30832 = C28327 * p;
    const double C26225 =
        (C30845 - ((cnst1059 + (C28589 * C30813)) * cnst7)) - (C30832 * cnst7);
    const double cnst1215 = C28037 * be;
    const double cnst1220 = (C28311 - C33663) * cnst105;
    const double C33714 = (C31797 * C33598) * cnst104;
    const double C33713 = C33632 * C31700;
    const double C32644 = ((C33713 - ((C32585 * C30763) * cnst3)) - C33714) -
                          ((C32681 * C33638) * cnst2);
    const double cnst1234 =
        (((C33632 * C32399) - ((C32404 * C30763) * cnst3)) - cnst427) -
        ((C32644 * C33638) * cnst2);
    const double C32478 = cnst1234 + C33745;
    const double cnst1240 =
        (-(((C31940 * C30760) * cnst3) + ((C32478 * C33634) * cnst2))) * C33634;
    const double C30874 =
        ((cnst1220 - (((C28327 * C30760) * cnst3) + (cnst1240 * cnst2))) * p) *
        cnst7;
    const double C30871 =
        (((C30825 - ((cnst1215 + (C28236 * C30813)) * cnst7)) - C30874) * p) *
        cnst7;
    const double C26209 =
        ((C28388 * cnst1) - ((C26225 * C30812) * cnst7)) - C30871;
    gy[1] += cnst0 * (C26209 + (yCD * C26201));
    gy[3] += cnst0 * (C26209 + (xCD * C26225));
    const double cnst1246 = C27553 * be;
    const double C28420 = -(((C28311 * C30768) * cnst3) + (C33606 * C33663));
    const double C30835 = C28420 * p;
    const double C26363 =
        (C30899 - ((cnst1246 + (C28851 * C30813)) * cnst7)) - (C30835 * cnst7);
    const double cnst1257 = C27583 * be;
    const double C32280 = ((C33706 - ((C32012 * C30763) * cnst3)) - C33707) -
                          ((C32507 * C33638) * cnst2);
    const double cnst1277 =
        (((C33632 * C29269) - ((C28511 * C30763) * cnst3)) - C33695) -
        ((C32280 * C33638) * cnst2);
    const double C30876 = ((cnst1277 + C33743) * p) * cnst7;
    const double C30873 =
        (((C30831 - ((C28420 * C30815) * cnst7)) - C30876) * p) * cnst7;
    const double C26378 =
        (C30852 - ((cnst1257 + (C26386 * C30813)) * cnst7)) - C30873;
    gy[14] += cnst0 * (C26378 + (zCD * C26363));
    gy[16] += cnst0 * (C26378 + (yCD * C26386));
    const double C32877 = ((C33698 - ((C32732 * C30768) * cnst3)) - C33699) -
                          ((C33238 * C33639) * cnst2);
    const double cnst1292 = (C32877 * C30948) * cnst2;
    const double cnst1298 = (((C33632 * C28066) - ((C29858 * C30768) * cnst3)) -
                             (C33596 * cnst401)) -
                            (C33606 * cnst1292);
    const double C29752 = cnst1298 + C33746;
    const double C30893 = C29752 * cnst1;
    const double C29874 =
        (C30911 - (((C28066 * be) + (C29858 * C30815)) * cnst7)) -
        (C33602 * C30893);
    const double C30908 = C29874 * cnst1;
    const double C33311 =
        ((C33709 - ((C33238 * C30768) * cnst3)) - C33710) - (C33606 * C33672);
    const double cnst1312 = (C33311 * C30948) * cnst2;
    const double cnst1318 = (((C33632 * C31203) - ((C32877 * C30768) * cnst3)) -
                             (C33596 * cnst131)) -
                            (C33606 * cnst1312);
    const double C32892 = cnst1318 + C33748;
    const double C33670 = (C32892 * C30948) * cnst2;
    const double C29813 = -(((C29752 * C30763) * cnst3) + (C33604 * C33670));
    const double C30896 = C29813 * p;
    const double C26800 =
        (C30899 - ((cnst1246 + (C30153 * C30815)) * cnst7)) - (C30896 * cnst7);
    const double cnst1325 = C29453 * be;
    const double C33747 = (C29752 - C33670) * cnst105;
    const double cnst1336 =
        ((((zAB * C33740) * cnst3) + ((C33606 * C33741) * cnst2)) * C33646) *
        cnst11;
    const double cnst1345 =
        ((((zAB * C33738) * cnst3) + ((C33606 * C33739) * cnst2)) * C33646) *
        cnst11;
    const double C33536 =
        ((C33713 - (((-cnst1345) * C30768) * cnst3)) - C33714) -
        (((-cnst1336) * C33639) * cnst2);
    const double cnst1357 =
        (((C33632 * C32444) - ((C33311 * C30768) * cnst3)) - cnst876) -
        ((C33536 * C33639) * cnst2);
    const double C33384 = cnst1357 + C33749;
    const double C33159 =
        -(((C32892 * C30763) * cnst3) + ((C33384 * C33638) * cnst2));
    const double C30923 =
        (C33747 - (((C29813 * C30763) * cnst3) + ((C33159 * C33638) * cnst2))) *
        p;
    const double C30932 = C30923 * cnst7;
    const double C30929 =
        (((C30887 - ((cnst1325 + (C29722 * C30815)) * cnst7)) - C30932) * p) *
        cnst7;
    const double C26792 = (C30908 - ((C26800 * C30813) * cnst7)) - C30929;
    gz[14] += cnst0 * (C26792 + (zCD * C26777));
    gz[16] += cnst0 * (C26792 + (yCD * C26800));
    const double C29768 = -(((C29752 * C30760) * cnst3) + (C33600 * C33670));
    const double C30894 = C29768 * p;
    const double C26731 =
        (C30901 - ((cnst1132 + (C30022 * C30815)) * cnst7)) - (C30894 * cnst7);
    const double cnst1382 = C28081 * be;
    const double cnst1392 =
        (-(((C32892 * C30760) * cnst3) + ((C33384 * C33634) * cnst2))) * C33634;
    const double C30931 =
        ((C33747 - (((C29768 * C30760) * cnst3) + (cnst1392 * cnst2))) * p) *
        cnst7;
    const double C30928 =
        (((C30881 - ((cnst1382 + (C29583 * C30815)) * cnst7)) - C30931) * p) *
        cnst7;
    const double C26700 = (C30908 - ((C26731 * C30812) * cnst7)) - C30928;
    gz[29] += cnst0 * (C26700 + (zCD * C26684));
    gz[33] += cnst0 * (C26700 + (xCD * C26731));
    const double cnst1408 =
        ((-(((C31203 * C30763) * cnst3) + (C33604 * cnst131))) * C34219) *
        cnst85;
    const double C33926 = (-(((C27553 * C30760) * cnst3) + cnst1408)) * p;
    const double cnst1411 = ((C27283 * C30815) + C33926) * cnst7;
    const double C30904 = (cnst1411 + C28496) * p;
    const double C26723 = -(((C26731 * C30813) + C30904) * cnst7);
    gz[32] += cnst0 * (C26723 + (zCD * C26708));
    gz[34] += cnst0 * (C26723 + (yCD * C26731));
    const double C26769 = -(((C26800 * C30812) + C30904) * cnst7);
    gz[11] += cnst0 * (C26769 + (zCD * C26753));
    gz[15] += cnst0 * (C26769 + (xCD * C26800));
    const double C25895 = -(((C25903 * C30813) + C30789) * cnst7);
    gx[32] += cnst0 * (C25895 + (zCD * C25880));
    gx[34] += cnst0 * (C25895 + (yCD * C25903));
    const double C26692 =
        (C30907 - ((C26708 * C30812) * cnst7)) -
        (((-(((C29583 * C30813) + (C30862 - C33917)) * cnst7)) * p) * cnst7);
    gz[28] += cnst0 * (C26692 + (yCD * C26684));
    gz[30] += cnst0 * (C26692 + (xCD * C26708));
    const double C26355 = -(((C26386 * C30812) + C30848) * cnst7);
    gy[11] += cnst0 * (C26355 + (zCD * C26339));
    gy[15] += cnst0 * (C26355 + (xCD * C26386));
    const double C26761 = -(((C26777 * C30812) + C30909) * cnst7);
    gz[10] += cnst0 * (C26761 + (yCD * C26753));
    gz[12] += cnst0 * (C26761 + (xCD * C26777));
    const double C30775 =
        (-(((C27000 * C30815) + (C30916 - C33922)) * cnst7)) * p;
    const double C25826 =
        (C30787 - ((C25834 * C30813) * cnst7)) - (C30775 * cnst7);
    gx[5] += cnst0 * (C25826 + (zCD * C25811));
    gx[7] += cnst0 * (C25826 + (yCD * C25834));
    const double C30828 =
        (-(((C28236 * C30815) + (C30916 - C33920)) * cnst7)) * p;
    const double C26217 =
        (C30844 - ((C26248 * C30812) * cnst7)) - (C30828 * cnst7);
    gy[2] += cnst0 * (C26217 + (zCD * C26201));
    gy[6] += cnst0 * (C26217 + (xCD * C26248));
    const double cnst1467 = ((C27418 * C30813) + C33926) * cnst7;
    const double C26347 =
        -(((C26363 * C30812) + ((cnst1467 + C29644) * p)) * cnst7);
    gy[10] += cnst0 * (C26347 + (yCD * C26339));
    gy[12] += cnst0 * (C26347 + (xCD * C26363));
    const double C26485 = -(((C26501 * C30812) + C30889) * cnst7);
    const double C11100 = C26485 + (yCD * C26477);
    const double C26416 =
        ((C29506 * cnst7) - ((C26432 * C30812) * cnst7)) -
        (((-(((C29491 * C30813) + C30913) * cnst7)) * p) * cnst7);
    const double C8094 = C26416 + (yCD * C26408);
    gz[37] += (cnst826 * C8094) - (cnst826 * C11100);
    const double C11768 = C26485 + (xCD * C26501);
    const double C8762 = C26416 + (xCD * C26432);
    gz[39] += (cnst826 * C8762) - (cnst826 * C11768);
    const double cnst1492 = (-cnst1411) * be;
    const double C31748 = ((C33713 - ((C31704 * C30760) * cnst3)) - C33714) -
                          ((C31801 * C33634) * cnst2);
    const double cnst1511 =
        (((C33632 * C31487) - ((C31491 * C30760) * cnst3)) - cnst161) -
        ((C31748 * C33634) * cnst2);
    const double C31579 = cnst1511 + C33737;
    const double cnst1517 =
        (-(((C30986 * C30768) * cnst3) + ((C31579 * C33639) * cnst2))) * C33638;
    const double C30802 =
        (-(((C26952 * C30763) * cnst3) + (cnst1517 * cnst2))) * p;
    const double C30767 = (-(((C26907 * C30815) + C30802) * cnst7)) * p;
    const double C25803 =
        (C30846 - ((cnst1492 + (C25834 * C30812)) * cnst7)) - (C30767 * cnst7);
    gx[2] += cnst0 * (C25803 + (zCD * C25787));
    gx[6] += cnst0 * (C25803 + (xCD * C25834));
    const double C25864 =
        (cnst464 - ((((-cnst1467) * be) + (C25880 * C30812)) * cnst7)) -
        (((-(((C26952 * C30813) + C30802) * cnst7)) * p) * cnst7);
    gx[28] += cnst0 * (C25864 + (yCD * C25856));
    gx[30] += cnst0 * (C25864 + (xCD * C25880));
    const double C25673 =
        (cnst1103 - ((C26983 * C30813) * cnst7)) - ((C27048 * p) * cnst7);
    const double cnst1544 = C27063 * cnst7;
    const double C27864 = (3 * cnst1116) - (((C27048 * C30763) * cnst3) +
                                            ((C31334 * C33638) * cnst2));
    const double cnst1561 = (((3 * C30772) - ((C27048 * C30813) * cnst7)) -
                             ((C27864 * p) * cnst7)) *
                            p;
    const double C11880 = (((cnst1544 - ((C25673 * C30813) * cnst7)) + C30772) -
                           (cnst1561 * cnst7)) +
                          (yCD * C25673);
    const double C25604 = -(((C26840 * C30813) + C30765) * cnst7);
    const double C8874 =
        ((C30762 - ((C25604 * C30813) * cnst7)) - C30814) + (yCD * C25604);
    gx[40] += (cnst826 * C8874) - (cnst826 * C11880);
    const double C25696 = -(((C26983 * C30815) + C30888) * cnst7);
    const double C13216 =
        ((C30772 - ((C25696 * C30815) * cnst7)) - C30817) + (zCD * C25696);
    const double C25627 = -(((C26840 * C30815) + C30770) * cnst7);
    const double C10210 =
        ((C30762 - ((C25627 * C30815) * cnst7)) - C30816) + (zCD * C25627);
    gx[44] += (cnst826 * C10210) - (cnst826 * C13216);
    const double cnst1599 =
        (-(((C31940 * C30768) * cnst3) + ((C32478 * C33639) * cnst2))) * C33634;
    const double cnst1604 =
        (C28327 * C30815) +
        ((-(((C28420 * C30760) * cnst3) + (cnst1599 * cnst2))) * p);
    const double C30834 = (-(cnst1604 * cnst7)) * p;
    const double C26240 =
        (C30846 - ((cnst1492 + (C26248 * C30813)) * cnst7)) - (C30834 * cnst7);
    gy[5] += cnst0 * (C26240 + (zCD * C26225));
    gy[7] += cnst0 * (C26240 + (yCD * C26248));
    const double C25994 =
        (cnst1103 - ((C28172 * C30812) * cnst7)) - ((C28189 * p) * cnst7);
    const double cnst1617 =
        ((C30855 - (C30812 * cnst1103)) - (C33602 * C30825)) * cnst7;
    const double C28994 =
        ((3 * (C28172 - cnst288)) * cnst105) -
        (((C28189 * C30760) * cnst3) + ((C32133 * C33634) * cnst2));
    const double cnst1636 = (((3 * C30825) - ((C28189 * C30812) * cnst7)) -
                             ((C28994 * p) * cnst7)) *
                            p;
    const double C7649 = (((cnst1617 - ((C25994 * C30812) * cnst7)) + C30825) -
                          (cnst1636 * cnst7)) +
                         (xCD * C25994);
    const double C26063 = -(((C28311 * C30812) + C30832) * cnst7);
    const double C26062 =
        (C30831 - ((C26063 * C30812) * cnst7)) -
        ((((C30831 - ((C28327 * C30812) * cnst7)) - C30874) * p) * cnst7);
    const double C10655 = C26062 + (xCD * C26063);
    gy[36] += (cnst826 * C7649) - (cnst826 * C10655);
    const double C26041 = -(((C28172 * C30815) + C30882) * cnst7);
    const double C10321 =
        ((C30825 - ((C26041 * C30815) * cnst7)) - C30872) + (zCD * C26041);
    const double C26110 = -(((C28311 * C30815) + C30835) * cnst7);
    const double C13327 =
        ((C30831 - ((C26110 * C30815) * cnst7)) - C30873) + (zCD * C26110);
    gy[44] += (cnst826 * C10321) - (cnst826 * C13327);
    const double cnst1668 = C26996 * be;
    const double C26524 = -(((cnst1668 + (C29613 * C30815)) + C30891) * cnst7);
    const double cnst1677 = (-(((C26996 * C30815) + C33922) * cnst7)) * be;
    const double C13438 =
        ((C30887 - ((cnst1677 + (C26524 * C30815)) * cnst7)) - C30929) +
        (zCD * C26524);
    const double cnst1683 = C26853 * be;
    const double C26455 = -(((cnst1683 + (C29474 * C30815)) + C30885) * cnst7);
    const double cnst1692 = (-(((C26853 * C30815) + C33920) * cnst7)) * be;
    const double C10432 =
        ((C30881 - ((cnst1692 + (C26455 * C30815)) * cnst7)) - C30928) +
        (zCD * C26455);
    gz[44] += (cnst826 * C10432) - (cnst826 * C13438);
    const double cnst1705 =
        ((0.5 * cnst1617) - (((C27264 * be) + (C25787 * C30812)) * cnst7)) +
        C30783;
    const double cnst1717 = ((C33632 * C30982) - ((C30986 * C30760) * cnst3)) -
                            ((C31575 * C33598) * cnst104);
    const double C31243 = (cnst1717 - ((C31579 * C33634) * cnst2)) +
                          ((C30953 - cnst1088) * cnst3);
    const double C26858 = (((C33676 - ((C26840 * C30760) * cnst3)) - C33677) -
                           (C33600 * cnst1098)) +
                          ((C26857 - cnst1071) * cnst3);
    const double C30798 =
        (-(((C26858 * C30763) * cnst3) + ((C31243 * C33638) * cnst2))) * p;
    const double cnst1733 =
        ((C30804 - ((cnst1215 + (C26907 * C30812)) * cnst7)) -
         (C30798 * cnst7)) *
        p;
    gx[0] += cnst0 * ((cnst1705 - (cnst1733 * cnst7)) + (xCD * C25787));
    const double cnst1742 =
        ((0.5 * cnst856) - (((C27400 * be) + (C25856 * C30812)) * cnst7)) +
        C30790;
    const double C30800 =
        (-(((C26858 * C30768) * cnst3) + ((C31243 * C33639) * cnst2))) * p;
    const double cnst1753 =
        ((C30810 - ((cnst1382 + (C26952 * C30812)) * cnst7)) -
         (C30800 * cnst7)) *
        p;
    gx[27] += cnst0 * ((cnst1742 - (cnst1753 * cnst7)) + (xCD * C25856));
    const double cnst1761 = C27803 * be;
    const double cnst1774 = ((C33704 - ((C31940 * C30763) * cnst3)) - C33705) -
                            ((C32478 * C33638) * cnst2);
    const double C32222 = cnst1774 + ((C31925 - cnst1200) * cnst3);
    const double C28373 = (((C33678 - ((C28311 * C30763) * cnst3)) - C33679) -
                           (C33604 * C33663)) +
                          ((C28372 - cnst1179) * cnst3);
    const double cnst1789 =
        ((-(((C28373 * C30760) * cnst3) + ((C32222 * C33634) * cnst2))) * p) *
        cnst7;
    const double C30833 =
        ((C30863 - ((cnst1761 + (C28327 * C30813)) * cnst7)) - cnst1789) * p;
    const double C26232 =
        ((cnst1107 - ((cnst1108 + (C26225 * C30813)) * cnst7)) + C30842) -
        (C30833 * cnst7);
    gy[4] += cnst0 * (C26232 + (yCD * C26225));
    const double C30866 =
        (-(((C28373 * C30768) * cnst3) + ((C32222 * C33639) * cnst2))) * p;
    const double cnst1808 =
        ((C30870 - ((cnst1325 + (C28420 * C30813)) * cnst7)) -
         (C30866 * cnst7)) *
        p;
    const double C26370 =
        ((cnst409 - (((C27568 * be) + (C26363 * C30813)) * cnst7)) + C30854) -
        (cnst1808 * cnst7);
    gy[13] += cnst0 * (C26370 + (yCD * C26363));
    const double cnst1816 = C27920 * be;
    const double cnst1829 = ((C33706 - ((C32892 * C30768) * cnst3)) - C33707) -
                            ((C33384 * C33639) * cnst2);
    const double C33188 = cnst1829 + ((C32877 - cnst1312) * cnst3);
    const double C29859 = (((C33680 - ((C29752 * C30768) * cnst3)) - C33681) -
                           (C33606 * C33670)) +
                          ((C29858 - cnst1292) * cnst3);
    const double cnst1844 =
        ((-(((C29859 * C30760) * cnst3) + ((C33188 * C33634) * cnst2))) * p) *
        cnst7;
    const double C30895 =
        ((C30925 - ((cnst1816 + (C29768 * C30815)) * cnst7)) - cnst1844) * p;
    const double C26745 =
        ((C30793 - ((cnst1143 + (C26731 * C30815)) * cnst7)) + C30905) -
        (C30895 * cnst7);
    gz[35] += cnst0 * (C26745 + (zCD * C26731));
    const double cnst1852 = C29269 * be;
    const double cnst1863 =
        ((-(((C29859 * C30763) * cnst3) + ((C33188 * C33638) * cnst2))) * p) *
        cnst7;
    const double C30897 =
        ((C30926 - ((cnst1852 + (C29813 * C30815)) * cnst7)) - cnst1863) * p;
    const double C26814 =
        ((C30852 - ((cnst1257 + (C26800 * C30815)) * cnst7)) + C30910) -
        (C30897 * cnst7);
    gz[17] += cnst0 * (C26814 + (zCD * C26800));
    const double C26570 = -(((C29752 * C30813) + C30896) * cnst7);
    const double C26577 =
        (C30893 - ((C26570 * C30813) * cnst7)) -
        ((((C30893 - ((C29813 * C30813) * cnst7)) - C30932) * p) * cnst7);
    gz[22] += ((-(0.5 * C9096)) - (0.5 * C12102)) + (C26577 + (yCD * C26570));
    const double C26546 = -(((C29752 * C30812) + C30894) * cnst7);
    const double C26545 =
        (C30893 - ((C26546 * C30812) * cnst7)) -
        ((((C30893 - ((C29768 * C30812) * cnst7)) - C30931) * p) * cnst7);
    gz[18] += ((-(0.5 * C7760)) - (0.5 * C10766)) + (C26545 + (xCD * C26546));
    const double C26493 = -(((C26524 * C30812) + C30777) * cnst7);
    const double C11434 = C26493 + (zCD * C26477);
    const double cnst1903 = C27251 * cnst7;
    const double cnst1907 = C27684 * be;
    const double C26424 =
        (cnst1903 - ((C26455 * C30812) * cnst7)) -
        (((-(((cnst1907 + (C29491 * C30815)) + C30915) * cnst7)) * p) * cnst7);
    const double C8428 = C26424 + (zCD * C26408);
    gz[38] += (cnst826 * C8428) - (cnst826 * C11434);
    const double C12770 = C26493 + (xCD * C26524);
    const double C9764 = C26424 + (xCD * C26455);
    gz[42] += (cnst826 * C9764) - (cnst826 * C12770);
    const double C26447 = -(((C26455 * C30813) + C30830) * cnst7);
    const double C9430 = C26447 + (zCD * C26432);
    const double cnst1925 = C28572 * cnst7;
    const double cnst1929 = C29165 * be;
    const double C26516 =
        (cnst1925 - ((C26524 * C30813) * cnst7)) -
        (((-(((cnst1929 + (C29675 * C30815)) + C30922) * cnst7)) * p) * cnst7);
    const double C12436 = C26516 + (zCD * C26501);
    gz[41] += (cnst826 * C9430) - (cnst826 * C12436);
    const double C10098 = C26447 + (yCD * C26455);
    const double C13104 = C26516 + (yCD * C26524);
    gz[43] += (cnst826 * C10098) - (cnst826 * C13104);
    const double C26132 = -(((C28450 * C30812) + C30838) * cnst7);
    const double C13661 =
        ((C30837 - ((C26132 * C30812) * cnst7)) - ((C28451 * p) * cnst7)) +
        (xCD * C26132);
    gy[18] += ((-(0.5 * C7649)) - (0.5 * C10655)) + C13661;
    const double C26179 =
        (cnst293 - ((C28450 * C30815) * cnst7)) - ((C28557 * p) * cnst7);
    const double C29316 = (3 * C33743) - (((C28557 * C30768) * cnst3) +
                                          ((C32309 * C33639) * cnst2));
    const double cnst1976 = (((3 * C30837) - ((C28557 * C30815) * cnst7)) -
                             ((C29316 * p) * cnst7)) *
                            p;
    const double C16333 = (((cnst1925 - ((C26179 * C30815) * cnst7)) + C30837) -
                           (cnst1976 * cnst7)) +
                          (zCD * C26179);
    gy[26] += ((-(0.5 * C10321)) - (0.5 * C13327)) + C16333;
    const double cnst1990 =
        (C29768 * C30813) +
        ((-(((C29813 * C30760) * cnst3) + ((C33159 * C33634) * cnst2))) * p);
    const double C26554 =
        -(((C26570 * C30812) + ((-(cnst1990 * cnst7)) * p)) * cnst7);
    gz[19] += ((-(0.5 * C8094)) - (0.5 * C11100)) + (C26554 + (yCD * C26546));
    gz[21] += ((-(0.5 * C8762)) - (0.5 * C11768)) + (C26554 + (xCD * C26570));
    const double cnst2006 = C27139 * be;
    const double C26593 =
        ((C29858 * cnst7) - ((cnst2006 + (C29752 * C30815)) * cnst7)) -
        ((C29859 * p) * cnst7);
    const double C26585 = -(((C26593 * C30813) + C30897) * cnst7);
    gz[23] += ((-(0.5 * C9430)) - (0.5 * C12436)) + (C26585 + (zCD * C26570));
    gz[25] += ((-(0.5 * C10098)) - (0.5 * C13104)) + (C26585 + (yCD * C26593));
    const double cnst2026 = C28220 * cnst7;
    const double C25688 =
        (cnst2026 - ((C25696 * C30813) * cnst7)) -
        (((-(((C27048 * C30815) + cnst490) * cnst7)) * p) * cnst7);
    const double C12214 = C25688 + (zCD * C25673);
    const double C25619 = -(((C25627 * C30813) + C30767) * cnst7);
    const double C9208 = C25619 + (zCD * C25604);
    gx[41] += (cnst826 * C9208) - (cnst826 * C12214);
    const double C12882 = C25688 + (yCD * C25696);
    const double C9876 = C25619 + (yCD * C25627);
    gx[43] += (cnst826 * C9876) - (cnst826 * C12882);
    const double C25742 = -(((C27126 * C30813) + C30838) * cnst7);
    const double cnst2052 = C27205 * p;
    const double C14886 =
        ((C30778 - ((C25742 * C30813) * cnst7)) - (cnst2052 * cnst7)) +
        (yCD * C25742);
    gx[22] += ((-(0.5 * C8874)) - (0.5 * C11880)) + C14886;
    const double C25765 =
        (cnst370 - ((C27126 * C30815) * cnst7)) - ((C27236 * p) * cnst7);
    const double C28010 = (3 * C33731) - (((C27236 * C30768) * cnst3) +
                                          ((C31424 * C33639) * cnst2));
    const double cnst2080 = (((3 * C30778) - ((C27236 * C30815) * cnst7)) -
                             ((C28010 * p) * cnst7)) *
                            p;
    const double C16222 = (((cnst1903 - ((C25765 * C30815) * cnst7)) + C30778) -
                           (cnst2080 * cnst7)) +
                          (zCD * C25765);
    gx[26] += ((-(0.5 * C10210)) - (0.5 * C13216)) + C16222;
    const double C26010 =
        (cnst2026 - ((C26041 * C30812) * cnst7)) -
        (((-(((C28189 * C30815) + C30913) * cnst7)) * p) * cnst7);
    const double C8317 = C26010 + (zCD * C25994);
    const double C26079 = -(((C26110 * C30812) + C30834) * cnst7);
    const double C11323 = C26079 + (zCD * C26063);
    gy[38] += (cnst826 * C8317) - (cnst826 * C11323);
    const double C9653 = C26010 + (xCD * C26041);
    const double C12659 = C26079 + (xCD * C26110);
    gy[42] += (cnst826 * C9653) - (cnst826 * C12659);
    const double C25649 = -(((cnst1668 + (C26983 * C30812)) + C30773) * cnst7);
    const double C27012 = ((C28022 * cnst7) - ((C26996 * C30813) * cnst7)) -
                          ((C29165 * p) * cnst7);
    const double cnst2116 = C27012 * be;
    const double C25657 = -(((cnst2116 + (C25673 * C30812)) + C30774) * cnst7);
    const double C10878 = C25657 + (yCD * C25649);
    const double C25580 =
        ((C26857 * cnst7) - ((cnst1683 + (C26840 * C30812)) * cnst7)) -
        ((C26858 * p) * cnst7);
    const double cnst2134 = (-(((C26853 * C30813) + C33917) * cnst7)) * be;
    const double C25588 =
        ((C26874 * cnst7) - ((cnst2134 + (C25604 * C30812)) * cnst7)) -
        (((-(((C26858 * C30813) + C30798) * cnst7)) * p) * cnst7);
    const double C7872 = C25588 + (yCD * C25580);
    gx[37] += (cnst826 * C7872) - (cnst826 * C10878);
    const double C11546 = C25657 + (xCD * C25673);
    const double C8540 = C25588 + (xCD * C25604);
    gx[39] += (cnst826 * C8540) - (cnst826 * C11546);
    const double C25665 = -(((cnst1677 + (C25696 * C30812)) + C30775) * cnst7);
    const double C11212 = C25665 + (zCD * C25649);
    const double C25596 =
        ((C26891 * cnst7) - ((cnst1692 + (C25627 * C30812)) * cnst7)) -
        (((-(((C26858 * C30815) + C30800) * cnst7)) * p) * cnst7);
    const double C8206 = C25596 + (zCD * C25580);
    gx[38] += (cnst826 * C8206) - (cnst826 * C11212);
    const double C12548 = C25665 + (xCD * C25696);
    const double C9542 = C25596 + (xCD * C25627);
    gx[42] += (cnst826 * C9542) - (cnst826 * C12548);
    const double C26018 = -(((cnst1683 + (C28172 * C30813)) + C30826) * cnst7);
    const double C26002 =
        (cnst1544 - ((C26018 * C30812) * cnst7)) -
        (((-(((cnst1907 + (C28189 * C30813)) + C30857) * cnst7)) * p) * cnst7);
    const double C7983 = C26002 + (yCD * C25994);
    const double C26087 =
        ((C28372 * cnst7) - ((cnst1668 + (C28311 * C30813)) * cnst7)) -
        ((C28373 * p) * cnst7);
    const double C26071 = -(((C26087 * C30812) + C30833) * cnst7);
    const double C10989 = C26071 + (yCD * C26063);
    gy[37] += (cnst826 * C7983) - (cnst826 * C10989);
    const double C8651 = C26002 + (xCD * C26018);
    const double C11657 = C26071 + (xCD * C26087);
    gy[39] += (cnst826 * C8651) - (cnst826 * C11657);
    const double C26033 = -(((cnst1692 + (C26041 * C30813)) + C30828) * cnst7);
    const double C9319 = C26033 + (zCD * C26018);
    const double C26102 =
        ((C28404 * cnst7) - ((cnst1677 + (C26110 * C30813)) * cnst7)) -
        (((-(((C28373 * C30815) + C30866) * cnst7)) * p) * cnst7);
    const double C12325 = C26102 + (zCD * C26087);
    gy[41] += (cnst826 * C9319) - (cnst826 * C12325);
    const double C9987 = C26033 + (yCD * C26041);
    const double C12993 = C26102 + (yCD * C26110);
    gy[43] += (cnst826 * C9987) - (cnst826 * C12993);
    const double C27171 = ((C28066 * cnst7) - ((C27139 * C30815) * cnst7)) -
                          ((C30611 * p) * cnst7);
    const double cnst2236 = C27171 * be;
    const double cnst2255 = ((C33696 - ((C29859 * C30768) * cnst3)) - C33697) -
                            ((C33188 * C33639) * cnst2);
    const double C29875 =
        ((3 * C30893) - (((C30611 * be) + (C29859 * C30815)) * cnst7)) -
        (((cnst2255 + (3 * C33747)) * p) * cnst7);
    const double C26607 =
        (((C29874 * cnst7) - ((cnst2236 + (C26593 * C30815)) * cnst7)) +
         C30893) -
        ((C29875 * p) * cnst7);
    gz[26] += ((-(0.5 * C10432)) - (0.5 * C13438)) + (C26607 + (zCD * C26593));
    const double C26562 = -(((C26593 * C30812) + C30895) * cnst7);
    gz[20] += ((-(0.5 * C8428)) - (0.5 * C11434)) + (C26562 + (zCD * C26546));
    gz[24] += ((-(0.5 * C9764)) - (0.5 * C12770)) + (C26562 + (xCD * C26593));
    const double C26148 = -(((C26179 * C30812) + C30839) * cnst7);
    gy[20] += ((-(0.5 * C8317)) - (0.5 * C11323)) + (C26148 + (zCD * C26132));
    gy[24] += ((-(0.5 * C9653)) - (0.5 * C12659)) + (C26148 + (xCD * C26179));
    const double cnst2293 =
        (((-(((C26996 * C30812) + C33921) * cnst7)) * be) + (C25649 * C30812)) *
        cnst7;
    const double cnst2300 =
        (((C30772 - ((cnst1761 + (C27000 * C30812)) * cnst7)) - C30818) * p) *
        cnst7;
    const double C10544 = ((C30772 - cnst2293) - cnst2300) + (xCD * C25649);
    const double C26839 =
        (C30796 - (((C27668 * be) + (C26857 * C30812)) * cnst7)) -
        (C33602 * C30762);
    const double C26835 = ((C27668 * cnst7) - ((C26853 * C30812) * cnst7)) -
                          ((C27684 * p) * cnst7);
    const double cnst2321 =
        ((C26839 * cnst7) - (((C26835 * be) + (C25580 * C30812)) * cnst7)) +
        C30762;
    const double cnst2336 = ((C33688 - ((C26858 * C30760) * cnst3)) - C33689) -
                            ((C31243 * C33634) * cnst2);
    const double C26841 =
        ((3 * C30762) - ((cnst1907 + (C26858 * C30812)) * cnst7)) -
        (((cnst2336 + ((3 * (C26840 - cnst1098)) * cnst105)) * p) * cnst7);
    const double C7539 = (cnst2321 - ((C26841 * p) * cnst7)) + (xCD * C25580);
    gx[36] += (cnst826 * C7539) - (cnst826 * C10544);
    const double C26156 = -(((cnst2006 + (C28450 * C30813)) + C30840) * cnst7);
    const double C26140 = -(((C26156 * C30812) + cnst2052) * cnst7);
    gy[19] += ((-(0.5 * C7983)) - (0.5 * C10989)) + (C26140 + (yCD * C26132));
    gy[21] += ((-(0.5 * C8651)) - (0.5 * C11657)) + (C26140 + (xCD * C26156));
    const double C8985 =
        ((C30825 - ((cnst2134 + (C26018 * C30813)) * cnst7)) - C30871) +
        (yCD * C26018);
    const double cnst2384 = ((C33692 - ((C28373 * C30763) * cnst3)) - C33693) -
                            ((C32222 * C33638) * cnst2);
    const double C28389 =
        ((3 * C30831) - ((cnst1929 + (C28373 * C30813)) * cnst7)) -
        (((cnst2384 + (3 * cnst1220)) * p) * cnst7);
    const double C26094 =
        (((C28388 * cnst7) - ((cnst2116 + (C26087 * C30813)) * cnst7)) +
         C30831) -
        ((C28389 * p) * cnst7);
    const double C11991 = C26094 + (yCD * C26087);
    gy[40] += (cnst826 * C8985) - (cnst826 * C11991);
    const double C26171 = -(((cnst2236 + (C26179 * C30813)) + C30841) * cnst7);
    gy[23] += ((-(0.5 * C9319)) - (0.5 * C12325)) + (C26171 + (zCD * C26156));
    gy[25] += ((-(0.5 * C9987)) - (0.5 * C12993)) + (C26171 + (yCD * C26179));
    const double C25757 = -(((C25765 * C30813) + C30839) * cnst7);
    gx[23] += ((-(0.5 * C9208)) - (0.5 * C12214)) + (C25757 + (zCD * C25742));
    gx[25] += ((-(0.5 * C9876)) - (0.5 * C12882)) + (C25757 + (yCD * C25765));
    const double C25718 = -(((cnst2006 + (C27126 * C30812)) + C30779) * cnst7);
    const double cnst2425 = (-(((C27139 * C30813) + C33924) * cnst7)) * be;
    const double cnst2432 =
        (cnst2425 + (C25742 * C30812)) +
        ((-(((C27143 * C30813) + (C30862 - C33924)) * cnst7)) * p);
    const double C25726 = -(cnst2432 * cnst7);
    gx[19] += ((-(0.5 * C7872)) - (0.5 * C10878)) + (C25726 + (yCD * C25718));
    gx[21] += ((-(0.5 * C8540)) - (0.5 * C11546)) + (C25726 + (xCD * C25742));
    const double C25734 = -(((cnst2236 + (C25765 * C30812)) + C30780) * cnst7);
    gx[20] += ((-(0.5 * C8206)) - (0.5 * C11212)) + (C25734 + (zCD * C25718));
    gx[24] += ((-(0.5 * C9542)) - (0.5 * C12548)) + (C25734 + (xCD * C25765));
    const double cnst2467 =
        (((C30837 - ((cnst1852 + (C28511 * C30813)) * cnst7)) - C30876) * p) *
        cnst7;
    const double C14997 =
        ((C30837 - ((cnst2425 + (C26156 * C30813)) * cnst7)) - cnst2467) +
        (yCD * C26156);
    gy[22] += ((-(0.5 * C8985)) - (0.5 * C11991)) + C14997;
    const double cnst2479 =
        (((-(((C27139 * C30812) + C33923) * cnst7)) * be) + (C25718 * C30812)) *
        cnst7;
    const double cnst2486 =
        (((C30778 - ((cnst1816 + (C27143 * C30812)) * cnst7)) - C30819) * p) *
        cnst7;
    gx[18] += ((-(0.5 * C7539)) - (0.5 * C10544)) +
              (((C30778 - cnst2479) - cnst2486) + (xCD * C25718));
}
