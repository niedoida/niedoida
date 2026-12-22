/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2110_1(const double ae,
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
    const double xAB = xA - xB;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double C4152 = p + q;
    const double C6821 = C4152 * p;
    const double cnst2 = 1 / C6821;
    const double C4151 = p * q;
    const double cnst3 = 1 / p;
    const double cnst7 = 1 / q;
    const double C6814 =
        (((ae * zA) + (be * zB)) * cnst3) - (((ce * zC) + (de * zD)) * cnst7);
    const double C6848 = C6814 * C4151;
    const double cnst11 = 1 / (C4151 * (std::sqrt(C4152)));
    const double C6822 = std::pow(Pi, 2.5);
    const double C6861 = 4 * C6822;
    const double yAB = yA - yB;
    const double C6819 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst18 =
        -(((ce * de) * cnst7) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst18);
    const double C6818 = ae * be;
    const double zAB = zA - zB;
    const double kab = std::exp(
        (-((C6818 * cnst3) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C6906 = kcd * (kab * C6818);
    const double C6940 = C6819 * C6906;
    const double C6812 =
        (((ae * yA) + (be * yB)) * cnst3) - (((ce * yC) + (de * yD)) * cnst7);
    const double C6824 = bs[2];
    const double C6860 = kcd * (kab * C4151);
    const double C6941 = (C6824 * C6860) * ae;
    const double cnst37 =
        ((((yAB * C6940) * cnst3) + ((C6812 * C6941) * cnst2)) * C6861) *
        cnst11;
    const double C5059 = -cnst37;
    const double C4031 = be * zAB;
    const double C6817 = bs[0];
    const double C6938 = C6817 * C6906;
    const double C6939 = (C6819 * C6860) * ae;
    const double cnst46 =
        ((((yAB * C6938) * cnst3) + ((C6812 * C6939) * cnst2)) * C6861) *
        cnst11;
    const double C5058 = -cnst46;
    const double C3556 =
        -(((C5058 * C4031) * cnst3) + ((C5059 * C6848) * cnst2));
    const double C4128 = C3556 * cnst1;
    const double C4025 = be * xAB;
    const double C4053 = C4025 + (de * xCD);
    const double C4027 = be * yAB;
    const double C6808 =
        (((ae * xA) + (be * xB)) * cnst3) - (((ce * xC) + (de * xD)) * cnst7);
    const double cnst62 =
        ((((xAB * C6940) * cnst3) + ((C6808 * C6941) * cnst2)) * C6861) *
        cnst11;
    const double C4158 = -cnst62;
    const double cnst71 =
        ((((xAB * C6938) * cnst3) + ((C6808 * C6939) * cnst2)) * C6861) *
        cnst11;
    const double C4157 = -cnst71;
    const double C3347 =
        -(((C4157 * C4031) * cnst3) + ((C4158 * C6848) * cnst2));
    const double C6943 = C6824 * C6906;
    const double C6826 = bs[3];
    const double C6944 = (C6826 * C6860) * ae;
    const double cnst83 =
        ((((xAB * C6943) * cnst3) + ((C6808 * C6944) * cnst2)) * C6861) *
        cnst11;
    const double C4667 = -cnst83;
    const double C5941 =
        -(((C4158 * C4031) * cnst3) + ((C4667 * C6848) * cnst2));
    const double cnst90 = (C5941 * C4151) * cnst2;
    const double C4108 =
        (-(((C3347 * C4027) * cnst3) + (C6812 * cnst90))) * cnst7;
    const double cnst95 = 2 * ((C6822 * kab) * kcd);
    const double C4202 = (cnst95 * C6817) * cnst11;
    const double cnst99 = 1 / C4152;
    const double C4203 = (cnst95 * C6819) * cnst11;
    const double C7427 = (C4203 * q) * cnst99;
    const double cnst102 = ((C4202 * C4027) * cnst3) + (C6812 * C7427);
    const double C4274 = -cnst102;
    const double C4663 = (cnst95 * C6824) * cnst11;
    const double C7430 = (C4663 * q) * cnst99;
    const double C4275 = -(((C4203 * C4027) * cnst3) + (C6812 * C7430));
    const double cnst109 = (C4275 * q) * cnst99;
    const double cnst111 = (C4274 - cnst109) * cnst3;
    const double C6950 = ae * cnst111;
    const double C6847 = C6812 * C4151;
    const double C2640 =
        -(((C4157 * C4027) * cnst3) + ((C4158 * C6847) * cnst2));
    const double C5060 =
        -(((C4158 * C4027) * cnst3) + ((C4667 * C6847) * cnst2));
    const double cnst125 = (C5060 * C4151) * cnst2;
    const double C2623 =
        C6950 - (((C2640 * C4025) * cnst3) + (C6808 * cnst125));
    const double C4906 = (cnst95 * C6826) * cnst11;
    const double C7433 = (C4906 * q) * cnst99;
    const double C5621 = -(((C4663 * C4027) * cnst3) + (C6812 * C7433));
    const double cnst136 = (C5621 * q) * cnst99;
    const double cnst138 = (C4275 - cnst136) * cnst3;
    const double C6952 = ae * cnst138;
    const double C6810 = 2 * p;
    const double cnst143 = 1 / (p * C6821);
    const double C6806 = ae * C4151;
    const double C7426 = C6808 * q;
    const double C6828 = bs[4];
    const double C5003 = (cnst95 * C6828) * cnst11;
    const double C4922 =
        -(((C4906 * C4025) * cnst3) + ((C5003 * C7426) * cnst99));
    const double cnst151 = (C4922 * C6806) * cnst143;
    const double C6868 = C6810 * cnst151;
    const double C5581 = -(((C4667 * C4027) * cnst3) + (C6812 * C6868));
    const double cnst155 = (C5581 * C4151) * cnst2;
    const double C5075 =
        C6952 - (((C5060 * C4025) * cnst3) + (C6808 * cnst155));
    const double C3377 =
        -(((C2623 * C4031) * cnst3) + ((C5075 * C6848) * cnst2));
    const double C4105 = C3377 * p;
    const double C1657 = (C4128 - (C4053 * C4108)) - (C4105 * cnst7);
    const double cnst167 = (C5060 - cnst155) * cnst3;
    const double C6842 = C6808 * C4151;
    const double cnst168 = 1 / C6810;
    const double cnst175 =
        ((((yAB * C6943) * cnst3) + ((C6812 * C6944) * cnst2)) * C6861) *
        cnst11;
    const double C5566 = -cnst175;
    const double C7428 = C6812 * q;
    const double C5832 =
        -(((C4906 * C4027) * cnst3) + ((C5003 * C7428) * cnst99));
    const double cnst182 = (C5832 * C6806) * cnst143;
    const double C6875 = C6810 * cnst182;
    const double C6953 = (C5566 - C6875) * cnst168;
    const double C6948 = C6828 * C6906;
    const double C6949 = ((bs[5]) * C6860) * ae;
    const double cnst189 =
        ((((xAB * C6948) * cnst3) + ((C6808 * C6949) * cnst2)) * C6861) *
        cnst11;
    const double C5007 = -cnst189;
    const double C6946 = C6826 * C6906;
    const double C6947 = (C6828 * C6860) * ae;
    const double cnst198 =
        ((((xAB * C6946) * cnst3) + ((C6808 * C6947) * cnst2)) * C6861) *
        cnst11;
    const double C4910 = -cnst198;
    const double C5807 =
        -(((C4910 * C4027) * cnst3) + ((C5007 * C6847) * cnst2));
    const double cnst207 =
        (C6953 - (((C5581 * C4025) * cnst3) + ((C5807 * C6842) * cnst2))) *
        C6842;
    const double C5090 =
        cnst167 - (((C5075 * C4025) * cnst3) + (cnst207 * cnst2));
    const double cnst215 = (C2640 - cnst125) * cnst3;
    const double C2624 =
        cnst215 - (((C2623 * C4025) * cnst3) + ((C5075 * C6842) * cnst2));
    const double cnst224 =
        ((-(((C2624 * C4031) * cnst3) + ((C5090 * C6848) * cnst2))) * p) *
        cnst7;
    const double C1435 = (C4108 - ((C3377 * C4053) * cnst7)) - cnst224;
    const double C235 = C1435 + (xAB * C1657);
    const double res0 = cnst0 * C235;
    gy[27] += res0;
    gz[0] += res0;
    gx[9] += cnst0 * C235;
    const double C4094 = C2640 * cnst1;
    const double C4055 = C4031 + (de * zCD);
    const double cnst230 = ((C4202 * C4025) * cnst3) + (C6808 * C7427);
    const double C4148 = -cnst230;
    const double C4149 = -(((C4203 * C4025) * cnst3) + (C6808 * C7430));
    const double cnst236 = (C4149 * q) * cnst99;
    const double cnst238 = (C4148 - cnst236) * cnst3;
    const double C6936 = ae * cnst238;
    const double C2269 = C6936 - (((C3347 * C4031) * cnst3) + (C6814 * cnst90));
    const double C7440 = (C4663 - C7433) * cnst168;
    const double C7429 = C6814 * q;
    const double C6738 =
        -(((C4906 * C4031) * cnst3) + ((C5003 * C7429) * cnst99));
    const double C5766 = -(((C4663 * C4031) * cnst3) + (C6814 * C7433));
    const double C4798 =
        C7440 - (((C5766 * C4031) * cnst3) + ((C6738 * C7429) * cnst99));
    const double C7439 = (C4203 - C7430) * cnst168;
    const double C4324 = -(((C4203 * C4031) * cnst3) + (C6814 * C7430));
    const double cnst268 = (C5766 * q) * cnst99;
    const double C4531 =
        C7439 - (((C4324 * C4031) * cnst3) + (C6814 * cnst268));
    const double cnst275 =
        ((-(((C4531 * C4025) * cnst3) + ((C4798 * C7426) * cnst99))) * C6806) *
        cnst143;
    const double C6852 = C6810 * cnst275;
    const double C2984 = -(((C2269 * C4027) * cnst3) + (C6812 * C6852));
    const double C4088 = C2984 * p;
    const double C1273 = (C4094 - (C4055 * C4108)) - (C4088 * cnst7);
    const double C6461 = -(((C4667 * C4031) * cnst3) + (C6814 * C6868));
    const double cnst288 = (C6461 * C4151) * cnst2;
    const double cnst290 = (C5941 - cnst288) * cnst3;
    const double C6945 = (C4667 - C6868) * cnst168;
    const double C6685 =
        -(((C4910 * C4031) * cnst3) + ((C5007 * C6848) * cnst2));
    const double C4802 =
        C6945 - (((C6461 * C4031) * cnst3) + ((C6685 * C6848) * cnst2));
    const double C4693 = -(((C4663 * C4025) * cnst3) + (C6808 * C7433));
    const double cnst308 = (C4693 * q) * cnst99;
    const double cnst310 = (C4149 - cnst308) * cnst3;
    const double C6942 = ae * cnst310;
    const double C4345 =
        C6942 - (((C5941 * C4031) * cnst3) + (C6814 * cnst288));
    const double C4579 =
        cnst290 - (((C4345 * C4031) * cnst3) + ((C4802 * C6848) * cnst2));
    const double cnst321 = (C3347 - cnst90) * cnst3;
    const double C2346 =
        cnst321 - (((C2269 * C4031) * cnst3) + (C6814 * C6852));
    const double cnst329 =
        ((-(((C2346 * C4027) * cnst3) + ((C4579 * C6847) * cnst2))) * p) *
        cnst7;
    const double C1113 = (C4108 - ((C2984 * C4055) * cnst7)) - cnst329;
    const double C352 = C1113 + (zAB * C1273);
    const double res1 = cnst0 * C352;
    gx[17] += res1;
    gy[35] += res1;
    gz[8] += cnst0 * C352;
    const double C6056 =
        -(((C5059 * C4031) * cnst3) + ((C5566 * C6848) * cnst2));
    const double cnst342 = (C6056 * C4151) * cnst2;
    const double C2983 =
        C6950 - (((C3556 * C4031) * cnst3) + (C6814 * cnst342));
    const double C6901 =
        ((-(((C4531 * C4027) * cnst3) + ((C4798 * C7428) * cnst99))) * C6806) *
        cnst143;
    const double C6872 = C6810 * C6901;
    const double C6951 = (C2983 - C6872) * cnst168;
    const double C5238 =
        -(((C4345 * C4027) * cnst3) + ((C4802 * C6847) * cnst2));
    const double C4078 =
        (C6951 - (((C2984 * C4025) * cnst3) + ((C5238 * C6842) * cnst2))) * p;
    const double C4098 = C4078 * cnst7;
    const double cnst360 =
        ((C2623 * cnst1) - ((C3377 * C4055) * cnst7)) - C4098;
    const double C371 = cnst360 + (xAB * C1273);
    const double res2 = cnst0 * C371;
    gy[29] += res2;
    gx[11] += res2;
    gz[2] += cnst0 * C371;
    const double cnst365 =
        ((C2983 * cnst1) - ((C2984 * C4053) * cnst7)) - C4098;
    const double C277 = cnst365 + (zAB * C1657);
    const double res3 = cnst0 * C277;
    gy[33] += res3;
    gz[6] += res3;
    gx[15] += cnst0 * C277;
    const double C4129 = C3347 * cnst1;
    const double C4054 = C4027 + (de * yCD);
    const double C2086 =
        C6936 - (((C2640 * C4027) * cnst3) + (C6812 * cnst125));
    const double C4739 =
        C7440 - (((C5621 * C4027) * cnst3) + ((C5832 * C7428) * cnst99));
    const double C4371 =
        C7439 - (((C4275 * C4027) * cnst3) + (C6812 * cnst136));
    const double cnst389 =
        ((-(((C4371 * C4025) * cnst3) + ((C4739 * C7426) * cnst99))) * C6806) *
        cnst143;
    const double C6850 = C6810 * cnst389;
    const double C3512 = -(((C2086 * C4031) * cnst3) + (C6814 * C6850));
    const double C4115 = C3512 * p;
    const double C1666 = (C4129 - (C4054 * C4108)) - (C4115 * cnst7);
    const double C6937 = (C2269 - C6852) * cnst168;
    const double C4046 =
        (C6937 - (((C2984 * C4027) * cnst3) + ((C5238 * C6847) * cnst2))) * p;
    const double C4060 = C4046 * cnst7;
    const double cnst402 =
        ((C2269 * cnst1) - ((C2984 * C4054) * cnst7)) - C4060;
    const double C284 = cnst402 + (zAB * C1666);
    const double res4 = cnst0 * C284;
    gx[16] += res4;
    gz[7] += res4;
    gy[34] += cnst0 * C284;
    const double cnst407 =
        ((C2086 * cnst1) - ((C3512 * C4055) * cnst7)) - C4060;
    const double C331 = cnst407 + (yAB * C1273);
    const double res5 = cnst0 * C331;
    gx[14] += res5;
    gy[32] += res5;
    gz[5] += cnst0 * C331;
    const double cnst412 = ((C4202 * C4031) * cnst3) + (C6814 * C7427);
    const double C4323 = -cnst412;
    const double cnst414 = (C4324 * q) * cnst99;
    const double cnst416 = (C4323 - cnst414) * cnst3;
    const double C6954 = ae * cnst416;
    const double C3330 = C6954 - (((C3347 * C4025) * cnst3) + (C6808 * cnst90));
    const double C3511 =
        C6954 - (((C3556 * C4027) * cnst3) + (C6812 * cnst342));
    const double cnst429 = (C4324 - cnst268) * cnst3;
    const double C6956 = ae * cnst429;
    const double C6505 = -(((C5566 * C4031) * cnst3) + (C6814 * C6875));
    const double cnst437 = (C6505 * C4151) * cnst2;
    const double C6071 =
        C6956 - (((C6056 * C4027) * cnst3) + (C6812 * cnst437));
    const double C6877 = (C6071 * C4151) * cnst2;
    const double C4743 =
        C6945 - (((C5581 * C4027) * cnst3) + ((C5807 * C6847) * cnst2));
    const double C4296 =
        C6942 - (((C5060 * C4027) * cnst3) + (C6812 * cnst155));
    const double cnst456 =
        ((-(((C4296 * C4031) * cnst3) + ((C4743 * C6848) * cnst2))) * C6842) *
        cnst2;
    const double C4110 =
        (((C3511 - C6877) * cnst168) - (((C3512 * C4025) * cnst3) + cnst456)) *
        p;
    const double C4132 = C4110 * cnst7;
    const double cnst460 =
        ((C3330 * cnst1) - ((C3377 * C4054) * cnst7)) - C4132;
    const double C364 = cnst460 + (xAB * C1666);
    const double res6 = cnst0 * C364;
    gz[1] += res6;
    gx[10] += res6;
    gy[28] += cnst0 * C364;
    const double cnst465 =
        ((C3511 * cnst1) - ((C3512 * C4053) * cnst7)) - C4132;
    const double C317 = cnst465 + (yAB * C1657);
    const double res7 = cnst0 * C317;
    gz[3] += res7;
    gy[30] += res7;
    gx[12] += cnst0 * C317;
    const double C4390 =
        cnst167 - (((C4296 * C4027) * cnst3) + ((C4743 * C6847) * cnst2));
    const double C2133 =
        cnst215 - (((C2086 * C4027) * cnst3) + (C6812 * C6850));
    const double cnst484 =
        ((-(((C2133 * C4031) * cnst3) + ((C4390 * C6848) * cnst2))) * p) *
        cnst7;
    const double C1499 = (C4108 - ((C3512 * C4054) * cnst7)) - cnst484;
    const double C263 = C1499 + (yAB * C1666);
    const double res8 = cnst0 * C263;
    gx[13] += res8;
    gz[4] += res8;
    gy[31] += cnst0 * C263;
    const double cnst491 =
        ((((zAB * C6940) * cnst3) + ((C6814 * C6941) * cnst2)) * C6861) *
        cnst11;
    const double C5940 = -cnst491;
    const double C6804 = ae * cnst3;
    const double C6887 = C6804 * C7427;
    const double C6840 = C6804 - 1;
    const double C6886 = C6840 * C4202;
    const double cnst500 =
        ((((zAB * C6938) * cnst3) + ((C6814 * C6939) * cnst2)) * C6861) *
        cnst11;
    const double C3765 = ((C6886 - (((-cnst500) * C4031) * cnst3)) - C6887) -
                         ((C5940 * C6848) * cnst2);
    const double C4131 = C3765 * cnst1;
    const double C3467 = cnst230 + C2269;
    const double C4112 = C3467 * cnst7;
    const double C5956 =
        C6956 - (((C5941 * C4025) * cnst3) + (C6808 * cnst288));
    const double C4170 =
        C7439 - (((C4149 * C4025) * cnst3) + (C6808 * cnst308));
    const double C6883 = (C4170 * C6806) * cnst143;
    const double C7438 = (C4202 - C7427) * cnst168;
    const double C1915 =
        C7438 - (((C4148 * C4025) * cnst3) + (C6808 * cnst236));
    const double C6882 = C6840 * C1915;
    const double C3407 = ((C6882 - ((C3330 * C4031) * cnst3)) - C6883) -
                         ((C5956 * C6848) * cnst2);
    const double C4107 = C3407 * p;
    const double C1735 = (C4131 - (C4053 * C4112)) - (C4107 * cnst7);
    const double cnst536 =
        ((((zAB * C6943) * cnst3) + ((C6814 * C6944) * cnst2)) * C6861) *
        cnst11;
    const double C6446 = -cnst536;
    const double cnst538 = (C6738 * C6806) * cnst143;
    const double C6880 = C6810 * cnst538;
    const double C6957 = (C6446 - C6880) * cnst168;
    const double cnst544 =
        (C6957 - (((C6461 * C4025) * cnst3) + ((C6685 * C6842) * cnst2))) *
        C6842;
    const double cnst550 =
        ((cnst290 - (((C5956 * C4025) * cnst3) + (cnst544 * cnst2))) * C6848) *
        cnst2;
    const double C4709 =
        C7440 - (((C4693 * C4025) * cnst3) + ((C4922 * C7426) * cnst99));
    const double C6845 =
        (cnst310 - (((C4170 * C4025) * cnst3) + ((C4709 * C7426) * cnst99))) *
        C6806;
    const double C6885 = C6845 * cnst143;
    const double C1897 =
        cnst238 - (((C1915 * C4025) * cnst3) + ((C4170 * C7426) * cnst99));
    const double C6884 = C6840 * C1897;
    const double C3331 =
        cnst321 - (((C3330 * C4025) * cnst3) + ((C5956 * C6842) * cnst2));
    const double C4106 =
        (((C6884 - ((C3331 * C4031) * cnst3)) - C6885) - cnst550) * p;
    const double C1462 = (C4112 - ((C3407 * C4053) * cnst7)) - (C4106 * cnst7);
    gz[27] += cnst0 * (C1462 + (xAB * C1735));
    const double C2849 = ((C6886 - ((C5058 * C4027) * cnst3)) - C6887) -
                         ((C5059 * C6847) * cnst2);
    const double C4093 = C2849 * cnst1;
    const double C2715 = cnst230 + C2086;
    const double C4073 = C2715 * cnst7;
    const double C2670 = ((C6882 - ((C2623 * C4027) * cnst3)) - C6883) -
                         ((C5075 * C6847) * cnst2);
    const double C4070 = C2670 * p;
    const double C1177 = (C4093 - (C4053 * C4073)) - (C4070 * cnst7);
    const double C2655 = ((C6884 - ((C2624 * C4027) * cnst3)) - C6885) -
                         ((C5090 * C6847) * cnst2);
    const double C4069 = C2655 * p;
    const double C955 = (C4073 - ((C2670 * C4053) * cnst7)) - (C4069 * cnst7);
    gy[0] += cnst0 * (C955 + (xAB * C1177));
    const double cnst605 = ((C4274 * C4025) * cnst3) + (C6808 * cnst109);
    const double C2446 = -cnst605;
    const double cnst606 = C2446 * be;
    const double C1995 = cnst102 + C2623;
    const double C6905 = C6804 * C7430;
    const double C6904 = C6840 * C4203;
    const double C4156 = ((C6904 - ((C4158 * C4025) * cnst3)) - C6905) -
                         ((C4667 * C6842) * cnst2);
    const double cnst618 = (C4156 * C4151) * cnst2;
    const double C1919 = ((C6886 - ((C4157 * C4025) * cnst3)) - C6887) -
                         ((C4158 * C6842) * cnst2);
    const double cnst632 =
        (((C6840 * C4148) - ((C1919 * C4025) * cnst3)) - (C6804 * cnst236)) -
        (C6808 * cnst618);
    const double C1901 = cnst632 + C6936;
    const double C6918 = C6804 * C7433;
    const double C6917 = C6840 * C4663;
    const double C4697 =
        ((C6917 - ((C4667 * C4025) * cnst3)) - C6918) - (C6808 * C6868);
    const double cnst641 = (C4697 * C4151) * cnst2;
    const double cnst649 =
        (((C6840 * C4149) - ((C4156 * C4025) * cnst3)) - (C6804 * cnst308)) -
        (C6808 * cnst641);
    const double C4174 = cnst649 + C6942;
    const double cnst651 = (C4174 * C4151) * cnst2;
    const double C1949 = -(((C1901 * C4027) * cnst3) + (C6812 * cnst651));
    const double C4030 = C1949 * p;
    const double C689 =
        (C4094 - ((cnst606 + (C1995 * C4053)) * cnst7)) - (C4030 * cnst7);
    const double cnst659 = ((C4323 * C4027) * cnst3) + (C6812 * cnst414);
    const double C2576 = -cnst659;
    const double cnst668 =
        ((-(((C4324 * C4027) * cnst3) + (C6812 * cnst268))) * C7426) * cnst99;
    const double C7134 = (-(((C2576 * C4025) * cnst3) + cnst668)) * p;
    const double cnst671 = ((C2576 * C4053) + C7134) * cnst7;
    const double C742 = cnst671 + C1435;
    gx[6] += cnst0 * (C742 + (zAB * C689));
    const double cnst675 = ((C4323 * C4025) * cnst3) + (C6808 * cnst414);
    const double C2533 = -cnst675;
    const double cnst676 = C2533 * be;
    const double C2041 = cnst412 + C3330;
    const double C1979 = -(((C1901 * C4031) * cnst3) + (C6814 * cnst651));
    const double C4034 = C1979 * p;
    const double C770 =
        (C4129 - ((cnst676 + (C2041 * C4053)) * cnst7)) - (C4034 * cnst7);
    gx[30] += cnst0 * (C742 + (yAB * C770));
    const double C4063 = C1919 * cnst1;
    const double C4038 = C2041 * cnst7;
    const double C6899 = (C4531 * C6806) * cnst143;
    const double C2282 =
        C7438 - (((C4323 * C4031) * cnst3) + (C6814 * cnst414));
    const double C6898 = C6840 * C2282;
    const double C2270 =
        ((C6898 - ((C2269 * C4025) * cnst3)) - C6899) - (C6808 * C6852);
    const double C4047 = C2270 * p;
    const double C790 = (C4063 - (C4055 * C4038)) - (C4047 * cnst7);
    const double C6857 =
        (cnst429 - (((C4531 * C4031) * cnst3) + ((C4798 * C7429) * cnst99))) *
        C6806;
    const double C6903 = C6857 * cnst143;
    const double C2402 =
        cnst416 - (((C2282 * C4031) * cnst3) + ((C4531 * C7429) * cnst99));
    const double C6902 = C6840 * C2402;
    const double C2330 = ((C6902 - ((C2346 * C4025) * cnst3)) - C6903) -
                         ((C4579 * C6842) * cnst2);
    const double C4050 = C2330 * p;
    const double C624 = (C4038 - ((C2270 * C4055) * cnst7)) - (C4050 * cnst7);
    gx[35] += cnst0 * (C624 + (zAB * C790));
    const double C6102 = ((C6904 - ((C5940 * C4031) * cnst3)) - C6905) -
                         ((C6446 * C6848) * cnst2);
    const double cnst731 = (C6102 * C4151) * cnst2;
    const double cnst737 =
        (((C6840 * C4323) - ((C3765 * C4031) * cnst3)) - (C6804 * cnst414)) -
        (C6814 * cnst731);
    const double C3690 = cnst737 + C6954;
    const double C6563 =
        ((C6917 - ((C6446 * C4031) * cnst3)) - C6918) - (C6814 * C6880);
    const double cnst746 = (C6563 * C4151) * cnst2;
    const double cnst752 =
        (((C6840 * C4324) - ((C6102 * C4031) * cnst3)) - (C6804 * cnst268)) -
        (C6814 * cnst746);
    const double C6117 = cnst752 + C6956;
    const double C6878 = (C6117 * C4151) * cnst2;
    const double C3691 = -(((C3690 * C4025) * cnst3) + (C6808 * C6878));
    const double C4123 = C3691 * p;
    const double C1753 =
        (C4129 - ((cnst676 + (C3467 * C4055)) * cnst7)) - (C4123 * cnst7);
    const double cnst759 = ((C2446 * C4055) + C7134) * cnst7;
    const double C1726 = cnst759 + C1113;
    gz[32] += cnst0 * (C1726 + (yAB * C1753));
    const double cnst760 = C2576 * be;
    const double C3660 = cnst102 + C2983;
    const double C3735 = -(((C3690 * C4027) * cnst3) + (C6812 * C6878));
    const double C4125 = C3735 * p;
    const double C1828 =
        (C4128 - ((cnst760 + (C3660 * C4055)) * cnst7)) - (C4125 * cnst7);
    gz[11] += cnst0 * (C1726 + (xAB * C1828));
    const double C4052 = (cnst659 + C3377) * p;
    const double C709 = -(((C1995 * C4055) + C4052) * cnst7);
    const double C7138 = C4274 * cnst1;
    const double C2358 =
        -(((C2282 * C4027) * cnst3) + ((C4531 * C7428) * cnst99));
    const double C7132 = C2358 * p;
    const double C865 = (C7138 - ((C2576 * C4055) * cnst7)) - (C7132 * cnst7);
    const double C760 = cnst360 - C865;
    gx[8] += cnst0 * (C760 + (zAB * C709));
    gx[32] += cnst0 * (C760 + (yAB * C790));
    const double C1991 =
        -(((C1915 * C4027) * cnst3) + ((C4170 * C7428) * cnst99));
    const double C7125 = C1991 * p;
    const double C686 = (C7138 - ((C2446 * C4053) * cnst7)) - (C7125 * cnst7);
    const double C1708 = cnst365 - C686;
    gz[30] += cnst0 * (C1708 + (yAB * C1735));
    const double C4130 = (cnst605 + C2984) * p;
    const double C1810 = -(((C3660 * C4053) + C4130) * cnst7);
    gz[9] += cnst0 * (C1708 + (xAB * C1810));
    const double C1744 = -(((C3467 * C4054) + C4130) * cnst7);
    const double C7139 = C4148 * cnst1;
    const double C2099 =
        C7438 - (((C4274 * C4027) * cnst3) + (C6812 * cnst109));
    const double C2082 =
        -(((C2099 * C4025) * cnst3) + ((C4371 * C7426) * cnst99));
    const double C7129 = C2082 * p;
    const double C696 = (C7139 - ((C2446 * C4054) * cnst7)) - (C7129 * cnst7);
    const double C1717 = cnst402 - C696;
    gz[31] += cnst0 * (C1717 + (yAB * C1744));
    const double C4120 = C3660 * cnst7;
    const double C6895 = (C4371 * C6806) * cnst143;
    const double C6894 = C6840 * C2099;
    const double C3587 =
        ((C6894 - ((C3511 * C4031) * cnst3)) - C6895) - (C6814 * C6877);
    const double C4118 = C3587 * p;
    const double C1819 = (C4131 - (C4054 * C4120)) - (C4118 * cnst7);
    gz[10] += cnst0 * (C1717 + (xAB * C1819));
    const double C4095 = (cnst675 + C3512) * p;
    const double C1195 = -(((C2715 * C4055) + C4095) * cnst7);
    const double C2265 =
        -(((C2282 * C4025) * cnst3) + ((C4531 * C7426) * cnst99));
    const double C7131 = C2265 * p;
    const double C787 = (C7139 - ((C2533 * C4055) * cnst7)) - (C7131 * cnst7);
    const double C1246 = cnst407 - C787;
    gy[8] += cnst0 * (C1246 + (zAB * C1195));
    const double C2953 = cnst412 + C3511;
    const double C4085 = C2953 * cnst7;
    const double C3028 =
        ((C6898 - ((C2983 * C4027) * cnst3)) - C6899) - (C6812 * C6872);
    const double C4090 = C3028 * p;
    const double C1348 = (C4093 - (C4055 * C4085)) - (C4090 * cnst7);
    gy[11] += cnst0 * (C1246 + (xAB * C1348));
    const double cnst852 = (C6056 - cnst437) * cnst3;
    const double cnst859 =
        ((((yAB * C6948) * cnst3) + ((C6812 * C6949) * cnst2)) * C6861) *
        cnst11;
    const double C5888 = -cnst859;
    const double cnst868 =
        ((((yAB * C6946) * cnst3) + ((C6812 * C6947) * cnst2)) * C6861) *
        cnst11;
    const double C5792 = -cnst868;
    const double C6714 =
        -(((C5792 * C4031) * cnst3) + ((C5888 * C6848) * cnst2));
    const double C5699 =
        C6953 - (((C6505 * C4031) * cnst3) + ((C6714 * C6848) * cnst2));
    const double C5237 =
        C6952 - (((C6056 * C4031) * cnst3) + (C6814 * cnst437));
    const double cnst886 =
        (cnst852 - (((C5237 * C4031) * cnst3) + ((C5699 * C6848) * cnst2))) *
        C6847;
    const double cnst889 = (C3556 - cnst342) * cnst3;
    const double C3059 =
        cnst889 - (((C2983 * C4031) * cnst3) + (C6814 * C6872));
    const double C4092 =
        (((C6902 - ((C3059 * C4027) * cnst3)) - C6903) - (cnst886 * cnst2)) * p;
    const double C1141 = (C4085 - ((C3028 * C4055) * cnst7)) - (C4092 * cnst7);
    gy[17] += cnst0 * (C1141 + (zAB * C1348));
    const double C4035 = C1995 * cnst7;
    const double C2087 =
        ((C6894 - ((C2086 * C4025) * cnst3)) - C6895) - (C6808 * C6850);
    const double C4040 = C2087 * p;
    const double C699 = (C4063 - (C4054 * C4035)) - (C4040 * cnst7);
    const double C7140 = C4323 * cnst1;
    const double C2220 =
        -(((C2099 * C4031) * cnst3) + ((C4371 * C7429) * cnst99));
    const double C7130 = C2220 * p;
    const double C855 = (C7140 - ((C2576 * C4054) * cnst7)) - (C7130 * cnst7);
    const double C751 = cnst460 - C855;
    gx[7] += cnst0 * (C751 + (zAB * C699));
    const double C780 = -(((C2041 * C4054) + C4052) * cnst7);
    gx[31] += cnst0 * (C751 + (yAB * C780));
    const double C2037 =
        -(((C1915 * C4031) * cnst3) + ((C4170 * C7429) * cnst99));
    const double C7128 = C2037 * p;
    const double C767 = (C7140 - ((C2533 * C4053) * cnst7)) - (C7128 * cnst7);
    const double C1228 = cnst465 - C767;
    gy[6] += cnst0 * (C1228 + (zAB * C1177));
    const double C1330 = -(((C2953 * C4053) + C4095) * cnst7);
    gy[9] += cnst0 * (C1228 + (xAB * C1330));
    const double C6854 =
        (cnst138 - (((C4371 * C4027) * cnst3) + ((C4739 * C7428) * cnst99))) *
        C6806;
    const double C6897 = C6854 * cnst143;
    const double C2175 =
        cnst111 - (((C2099 * C4027) * cnst3) + ((C4371 * C7428) * cnst99));
    const double C6896 = C6840 * C2175;
    const double C2117 = ((C6896 - ((C2133 * C4025) * cnst3)) - C6897) -
                         ((C4390 * C6842) * cnst2);
    const double C4041 = C2117 * p;
    const double C526 = (C4035 - ((C2087 * C4054) * cnst7)) - (C4041 * cnst7);
    gx[4] += cnst0 * (C526 + (yAB * C699));
    const double C5175 = ((C6904 - ((C5059 * C4027) * cnst3)) - C6905) -
                         ((C5566 * C6847) * cnst2);
    const double cnst967 = (C5175 * C4151) * cnst2;
    const double cnst973 =
        (((C6840 * C4274) - ((C2849 * C4027) * cnst3)) - (C6804 * cnst109)) -
        (C6812 * cnst967);
    const double C2804 = cnst973 + C6950;
    const double C5626 =
        ((C6917 - ((C5566 * C4027) * cnst3)) - C6918) - (C6812 * C6875);
    const double cnst982 = (C5626 * C4151) * cnst2;
    const double cnst990 =
        (((C6840 * C4275) - ((C5175 * C4027) * cnst3)) - (C6804 * cnst136)) -
        (C6812 * cnst982);
    const double C5190 = cnst990 + C6952;
    const double C6871 = (C5190 * C4151) * cnst2;
    const double C2805 = -(((C2804 * C4025) * cnst3) + (C6808 * C6871));
    const double C4080 = C2805 * p;
    const double C1186 =
        (C4094 - ((cnst606 + (C2715 * C4054)) * cnst7)) - (C4080 * cnst7);
    const double cnst997 = ((C2533 * C4054) + C7134) * cnst7;
    const double C1237 = cnst997 + C1499;
    gy[7] += cnst0 * (C1237 + (zAB * C1186));
    const double C2880 = -(((C2804 * C4031) * cnst3) + (C6814 * C6871));
    const double C4083 = C2880 * p;
    const double C1339 =
        (C4128 - ((cnst760 + (C2953 * C4054)) * cnst7)) - (C4083 * cnst7);
    gy[10] += cnst0 * (C1237 + (xAB * C1339));
    const double cnst1008 = 0.5 * cnst0;
    const double cnst1009 = C2099 * be;
    const double C1510 = -(((cnst1009 + (C3511 * C4055)) + C4118) * cnst7);
    const double C123 = (xAB * C1510) + cnst407;
    const double cnst1016 = C1915 * be;
    const double C1426 = -(((cnst1016 + (C3330 * C4055)) + C4107) * cnst7);
    const double cnst1022 = C1897 * be;
    const double C60 =
        (xAB * C1426) - (((cnst1022 + (C3331 * C4055)) + C4106) * cnst7);
    gz[38] += (cnst1008 * C60) - (cnst1008 * C123);
    const double cnst1037 =
        (C6957 - (((C6505 * C4027) * cnst3) + ((C6714 * C6847) * cnst2))) *
        C6847;
    const double cnst1043 =
        ((cnst852 - (((C6071 * C4027) * cnst3) + (cnst1037 * cnst2))) * C6848) *
        cnst2;
    const double C3557 =
        cnst889 - (((C3511 * C4027) * cnst3) + (C6812 * C6877));
    const double C4119 =
        (((C6896 - ((C3557 * C4031) * cnst3)) - C6897) - cnst1043) * p;
    const double C1555 = (C4120 - ((C3587 * C4054) * cnst7)) - (C4119 * cnst7);
    gz[13] += cnst0 * (C1555 + (yAB * C1819));
    const double C613 = -(((C2270 * C4054) + (C4078 - C7132)) * cnst7);
    gx[34] += cnst0 * (C613 + (zAB * C780));
    const double C1123 = -(((C3028 * C4053) + (C4046 - C7131)) * cnst7);
    gy[15] += cnst0 * (C1123 + (zAB * C1330));
    const double C537 = -(((C2087 * C4055) + (C4110 - C7130)) * cnst7);
    gx[5] += cnst0 * (C537 + (yAB * C709));
    const double cnst1068 = ((C2282 * C4053) + C7131) * cnst7;
    const double C425 =
        ((C4148 * cnst7) - ((C1915 * C4053) * cnst7)) - ((C1897 * p) * cnst7);
    const double cnst1075 = C1462 + C425;
    gx[33] += cnst0 * ((cnst1068 + cnst1075) + (zAB * C770));
    const double cnst1079 = ((C2099 * C4053) + C7129) * cnst7;
    const double cnst1080 = C955 + C425;
    gx[3] += cnst0 * ((cnst1079 + cnst1080) + (yAB * C689));
    const double C81 = (yAB * C1426) + cnst360;
    const double cnst1084 = C2175 * be;
    const double C144 =
        (yAB * C1510) - (((cnst1084 + (C3557 * C4055)) + C4119) * cnst7);
    gz[41] += (cnst1008 * C81) - (cnst1008 * C144);
    const double C4056 = C1901 * cnst1;
    const double C6913 = (C4739 * C6806) * cnst143;
    const double C6912 = C6840 * C4371;
    const double C4295 = ((C6912 - ((C4296 * C4025) * cnst3)) - C6913) -
                         ((C4743 * C6842) * cnst2);
    const double cnst1108 =
        (((C6840 * C2082) - ((C2087 * C4025) * cnst3)) - cnst389) -
        ((C4295 * C6842) * cnst2);
    const double C469 =
        (C4056 - ((C1949 * C4054) * cnst7)) -
        (((cnst1108 + ((C2086 - C6850) * cnst168)) * p) * cnst7);
    gx[1] += cnst0 * ((C469 + C696) + (xAB * C699));
    const double C538 = -(((C2086 * C4055) + C4115) * cnst7);
    const double C161 = cnst407 + (zAB * C538);
    const double C451 = -(((C1901 * C4055) + C4034) * cnst7);
    const double C6915 = (C4798 * C6806) * cnst143;
    const double C6914 = C6840 * C4531;
    const double C4344 = ((C6914 - ((C4345 * C4025) * cnst3)) - C6915) -
                         ((C4802 * C6842) * cnst2);
    const double cnst1135 =
        (((C6840 * C2265) - ((C2270 * C4025) * cnst3)) - cnst275) -
        ((C4344 * C6842) * cnst2);
    const double C505 = (C4056 - ((C1979 * C4055) * cnst7)) -
                        (((cnst1135 + C6937) * p) * cnst7);
    const double C98 = C505 + (zAB * C451);
    gx[44] += (cnst1008 * C98) - (cnst1008 * C161);
    gx[29] += cnst0 * ((C505 + C787) + (xAB * C790));
    const double C4079 = C2804 * cnst1;
    const double cnst1143 = (C2804 - C6871) * cnst168;
    const double C6922 = (C5003 * C6806) * cnst143;
    const double C6921 = C6840 * C4906;
    const double C5837 = ((C6921 - ((C5792 * C4027) * cnst3)) - C6922) -
                         ((C5888 * C6847) * cnst2);
    const double cnst1157 =
        (((C6840 * C5621) - ((C5626 * C4027) * cnst3)) - cnst182) -
        ((C5837 * C6847) * cnst2);
    const double C5641 = cnst1157 + C6953;
    const double cnst1164 =
        ((-(((C5190 * C4025) * cnst3) + ((C5641 * C6842) * cnst2))) * C6842) *
        cnst2;
    const double C1009 =
        (C4079 - ((C2805 * C4053) * cnst7)) -
        (((cnst1143 - (((C2805 * C4025) * cnst3) + cnst1164)) * p) * cnst7);
    gy[3] += cnst0 * ((C1009 + C686) + (yAB * C1177));
    const double C946 = -(((C2623 * C4055) + C4105) * cnst7);
    const double C100 = cnst360 + (zAB * C946);
    const double C1030 = -(((C2804 * C4055) + C4083) * cnst7);
    const double C5395 = ((C6914 - ((C5237 * C4027) * cnst3)) - C6915) -
                         ((C5699 * C6847) * cnst2);
    const double cnst1193 =
        (((C6840 * C2358) - ((C3028 * C4027) * cnst3)) - C6901) -
        ((C5395 * C6847) * cnst2);
    const double C1084 = (C4079 - ((C2880 * C4055) * cnst7)) -
                         (((cnst1193 + C6951) * p) * cnst7);
    const double C163 = C1084 + (zAB * C1030);
    gy[44] += (cnst1008 * C100) - (cnst1008 * C163);
    gy[14] += cnst0 * ((C1084 + C865) + (yAB * C1348));
    const double C4122 = C3690 * cnst1;
    const double C6955 = (C3690 - C6878) * cnst168;
    const double cnst1207 =
        ((((zAB * C6948) * cnst3) + ((C6814 * C6949) * cnst2)) * C6861) *
        cnst11;
    const double cnst1216 =
        ((((zAB * C6946) * cnst3) + ((C6814 * C6947) * cnst2)) * C6861) *
        cnst11;
    const double C6744 = ((C6921 - (((-cnst1216) * C4031) * cnst3)) - C6922) -
                         (((-cnst1207) * C6848) * cnst2);
    const double cnst1228 =
        (((C6840 * C5766) - ((C6563 * C4031) * cnst3)) - cnst538) -
        ((C6744 * C6848) * cnst2);
    const double C6578 = cnst1228 + C6957;
    const double C6275 =
        -(((C6117 * C4027) * cnst3) + ((C6578 * C6847) * cnst2));
    const double C4134 =
        ((C6955 - (((C3735 * C4027) * cnst3) + ((C6275 * C6847) * cnst2))) *
         p) *
        cnst7;
    const double C1612 = (C4122 - ((C3735 * C4054) * cnst7)) - C4134;
    gz[16] += cnst0 * ((C1612 + C855) + (zAB * C1819));
    const double cnst1250 =
        ((-(((C6117 * C4025) * cnst3) + ((C6578 * C6842) * cnst2))) * C6842) *
        cnst2;
    const double C1573 =
        (C4122 - ((C3691 * C4053) * cnst7)) -
        (((C6955 - (((C3691 * C4025) * cnst3) + cnst1250)) * p) * cnst7);
    gz[33] += cnst0 * ((C1573 + C767) + (zAB * C1735));
    const double cnst1258 = ((C1915 * C4055) + C7128) * cnst7;
    const double C621 =
        ((C4323 * cnst7) - ((C2282 * C4055) * cnst7)) - ((C2402 * p) * cnst7);
    const double cnst1265 = C624 + C621;
    gz[29] += cnst0 * ((cnst1258 + cnst1265) + (xAB * C1753));
    const double C102 = (zAB * C1426) + cnst1265;
    const double cnst1269 = C1141 + C621;
    const double C165 = (zAB * C1510) + cnst1269;
    gz[44] += (cnst1008 * C102) - (cnst1008 * C165);
    const double cnst1274 = ((C2099 * C4055) + C7130) * cnst7;
    gz[14] += cnst0 * ((cnst1274 + cnst1269) + (yAB * C1828));
    const double cnst1278 = ((C1915 * C4054) + C7125) * cnst7;
    const double C523 =
        ((C4274 * cnst7) - ((C2099 * C4054) * cnst7)) - ((C2175 * p) * cnst7);
    const double cnst1285 = C526 + C523;
    gy[1] += cnst0 * ((cnst1278 + cnst1285) + (xAB * C1186));
    const double cnst1287 = C2282 * be;
    const double C3766 =
        (((C6898 - ((C3690 * C4031) * cnst3)) - C6899) - (C6814 * C6878)) +
        ((C3765 - cnst731) * cnst3);
    const double C1594 =
        ((C3765 * cnst7) - ((cnst1287 + (C3690 * C4055)) * cnst7)) -
        ((C3766 * p) * cnst7);
    const double cnst1316 = ((C6914 - ((C6117 * C4031) * cnst3)) - C6915) -
                            ((C6578 * C6848) * cnst2);
    const double C6346 = cnst1316 + ((C6102 - cnst746) * cnst3);
    const double C4126 =
        (-(((C3766 * C4025) * cnst3) + ((C6346 * C6842) * cnst2))) * p;
    const double C1593 =
        (C4112 - (((C2265 * be) + (C3691 * C4055)) * cnst7)) - (C4126 * cnst7);
    gz[20] += ((-(0.5 * C60)) - (0.5 * C123)) + (C1593 + (xAB * C1594));
    const double C4127 =
        (-(((C3766 * C4027) * cnst3) + ((C6346 * C6847) * cnst2))) * p;
    const double C1621 =
        (C4120 - (((C2358 * be) + (C3735 * C4055)) * cnst7)) - (C4127 * cnst7);
    gz[23] += ((-(0.5 * C81)) - (0.5 * C144)) + (C1621 + (yAB * C1594));
    const double cnst1346 = ((C2282 * C4054) + C7132) * cnst7;
    const double cnst1347 = C1555 + C523;
    gy[16] += cnst0 * ((cnst1346 + cnst1347) + (zAB * C1339));
    const double C706 = -cnst759;
    const double C4926 = ((C6921 - ((C4910 * C4025) * cnst3)) - C6922) -
                         ((C5007 * C6842) * cnst2);
    const double cnst1363 =
        (((C6840 * C4693) - ((C4697 * C4025) * cnst3)) - cnst151) -
        ((C4926 * C6842) * cnst2);
    const double C4713 = cnst1363 + C6945;
    const double cnst1370 =
        ((-(((C4174 * C4031) * cnst3) + ((C4713 * C6848) * cnst2))) * C6847) *
        cnst2;
    const double C4037 = (-(((C1979 * C4027) * cnst3) + cnst1370)) * p;
    const double C478 = -(((C1949 * C4055) + C4037) * cnst7);
    const double cnst1376 = C478 + C706;
    gx[2] += cnst0 * (cnst1376 + (xAB * C709));
    const double cnst1377 = C2640 * cnst7;
    const double C527 =
        (cnst1377 - ((C2086 * C4054) * cnst7)) - ((C2133 * p) * cnst7);
    const double C154 = C1499 + (zAB * C527);
    const double C440 = -(((C1901 * C4054) + C4030) * cnst7);
    const double C496 = -(((C1979 * C4054) + C4037) * cnst7);
    const double C91 = C496 + (zAB * C440);
    gx[43] += (cnst1008 * C91) - (cnst1008 * C154);
    const double C777 = -cnst997;
    const double cnst1394 = C496 + C777;
    gx[28] += cnst0 * (cnst1394 + (xAB * C780));
    const double cnst1403 =
        ((-(((C5190 * C4031) * cnst3) + ((C5641 * C6848) * cnst2))) * C6842) *
        cnst2;
    const double C4082 = (-(((C2880 * C4025) * cnst3) + cnst1403)) * p;
    const double C1029 = -(((C2805 * C4055) + C4082) * cnst7);
    const double cnst1409 = C1029 + C706;
    gy[5] += cnst0 * (cnst1409 + (yAB * C1195));
    const double C926 =
        (cnst1377 - ((C2623 * C4053) * cnst7)) - ((C2624 * p) * cnst7);
    const double C86 = C1435 + (zAB * C926);
    const double C1010 = -(((C2804 * C4053) + C4080) * cnst7);
    const double C1066 = -(((C2880 * C4053) + C4082) * cnst7);
    const double C149 = C1066 + (zAB * C1010);
    gy[42] += (cnst1008 * C86) - (cnst1008 * C149);
    const double C845 = -cnst671;
    const double cnst1426 = C1066 + C845;
    gy[12] += cnst0 * (cnst1426 + (yAB * C1330));
    const double C4124 =
        (-(((C3735 * C4025) * cnst3) + ((C6275 * C6842) * cnst2))) * p;
    const double C1583 = -(((C3691 * C4054) + C4124) * cnst7);
    const double cnst1436 = C1583 + C777;
    gz[34] += cnst0 * (cnst1436 + (zAB * C1744));
    const double C1603 = -(((C3735 * C4053) + C4124) * cnst7);
    const double cnst1441 = C1603 + C845;
    gz[15] += cnst0 * (cnst1441 + (zAB * C1810));
    const double C516 = -(((cnst1009 + (C2086 * C4053)) + C4040) * cnst7);
    const double C126 =
        (yAB * C516) - (((cnst1084 + (C2133 * C4053)) + C4041) * cnst7);
    const double C1902 =
        (((C6882 - ((C1901 * C4025) * cnst3)) - C6883) - (C6808 * cnst651)) +
        ((C1919 - cnst618) * cnst3);
    const double C429 =
        ((C1919 * cnst7) - ((cnst1016 + (C1901 * C4053)) * cnst7)) -
        ((C1902 * p) * cnst7);
    const double cnst1480 = ((C6840 * C4170) - ((C4174 * C4025) * cnst3)) -
                            ((C4709 * C6806) * cnst143);
    const double C4190 =
        (cnst1480 - ((C4713 * C6842) * cnst2)) + ((C4156 - cnst641) * cnst3);
    const double C4029 =
        (-(((C1902 * C4027) * cnst3) + ((C4190 * C6847) * cnst2))) * p;
    const double C460 =
        (C4035 - (((C1991 * be) + (C1949 * C4053)) * cnst7)) - (C4029 * cnst7);
    const double C63 = C460 + (yAB * C429);
    gx[39] += (cnst1008 * C63) - (cnst1008 * C126);
    const double cnst1490 = C460 + C686;
    gx[0] += cnst0 * (cnst1490 + (xAB * C689));
    const double C147 = (zAB * C516) + cnst465;
    const double C4033 =
        (-(((C1902 * C4031) * cnst3) + ((C4190 * C6848) * cnst2))) * p;
    const double C487 =
        (C4038 - (((C2037 * be) + (C1979 * C4053)) * cnst7)) - (C4033 * cnst7);
    const double C84 = C487 + (zAB * C429);
    gx[42] += (cnst1008 * C84) - (cnst1008 * C147);
    const double cnst1507 = C487 + C767;
    gx[27] += cnst0 * (cnst1507 + (xAB * C770));
    const double C936 = -(((cnst1016 + (C2623 * C4054)) + C4070) * cnst7);
    const double C51 =
        (xAB * C936) - (((cnst1022 + (C2624 * C4054)) + C4069) * cnst7);
    const double C2850 =
        (((C6894 - ((C2804 * C4027) * cnst3)) - C6895) - (C6812 * C6871)) +
        ((C2849 - cnst967) * cnst3);
    const double C1020 =
        ((C2849 * cnst7) - ((cnst1009 + (C2804 * C4054)) * cnst7)) -
        ((C2850 * p) * cnst7);
    const double cnst1547 = ((C6912 - ((C5190 * C4027) * cnst3)) - C6913) -
                            ((C5641 * C6847) * cnst2);
    const double C5281 = cnst1547 + ((C5175 - cnst982) * cnst3);
    const double C4081 =
        (-(((C2850 * C4025) * cnst3) + ((C5281 * C6842) * cnst2))) * p;
    const double C1019 =
        (C4073 - (((C2082 * be) + (C2805 * C4054)) * cnst7)) - (C4081 * cnst7);
    const double C114 = C1019 + (xAB * C1020);
    gy[37] += (cnst1008 * C51) - (cnst1008 * C114);
    const double cnst1556 = C1019 + C696;
    gy[4] += cnst0 * (cnst1556 + (yAB * C1186));
    const double C93 = (zAB * C936) + cnst460;
    const double C4084 =
        (-(((C2850 * C4031) * cnst3) + ((C5281 * C6848) * cnst2))) * p;
    const double C1075 =
        (C4085 - (((C2220 * be) + (C2880 * C4054)) * cnst7)) - (C4084 * cnst7);
    const double C156 = C1075 + (zAB * C1020);
    gy[43] += (cnst1008 * C93) - (cnst1008 * C156);
    const double cnst1573 = C1075 + C855;
    gy[13] += cnst0 * (cnst1573 + (yAB * C1339));
    const double cnst1575 = C1593 + C787;
    gz[35] += cnst0 * (cnst1575 + (zAB * C1753));
    const double cnst1577 = C1621 + C865;
    gz[17] += cnst0 * (cnst1577 + (zAB * C1828));
    const double cnst1578 = C3556 * cnst7;
    const double C1500 =
        (cnst1578 - ((C3511 * C4054) * cnst7)) - ((C3557 * p) * cnst7);
    const double C158 = cnst1347 + (zAB * C1500);
    const double C1416 = -(((C3330 * C4054) + C4105) * cnst7);
    const double C610 = -cnst1346;
    const double cnst1590 = C613 + C610;
    const double C95 = cnst1590 + (zAB * C1416);
    gz[43] += (cnst1008 * C95) - (cnst1008 * C158);
    const double C436 = -cnst1278;
    gz[28] += cnst0 * ((xAB * C1744) - (C436 - cnst1590));
    const double cnst1594 = C3347 * cnst7;
    const double C1406 =
        (cnst1594 - ((C3330 * C4053) * cnst7)) - ((C3331 * p) * cnst7);
    const double C88 = cnst1075 + (zAB * C1406);
    const double C1490 = -(((C3511 * C4053) + C4115) * cnst7);
    const double C599 = -cnst1068;
    const double cnst1606 = C1123 + C599;
    const double C151 = cnst1606 + (zAB * C1490);
    gz[42] += (cnst1008 * C88) - (cnst1008 * C151);
    const double C512 = -cnst1079;
    gz[12] += cnst0 * ((yAB * C1810) - (C512 - cnst1606));
    const double C447 = -cnst1258;
    const double C534 = -cnst1274;
    const double cnst1611 = C537 + C534;
    gy[2] += cnst0 * ((xAB * C1195) - (C447 - cnst1611));
    const double C1094 = -(((C2983 * C4053) + C4088) * cnst7);
    gy[24] += ((-(0.5 * C86)) - (0.5 * C149)) +
              ((zAB * C1094) - (cnst671 - cnst1441));
    const double C112 = cnst1285 + (xAB * C527);
    const double C49 =
        (C436 - (((C1902 * C4054) + C4029) * cnst7)) + (xAB * C440);
    gx[37] += (cnst1008 * C49) - (cnst1008 * C112);
    const double C119 = cnst1611 + (xAB * C538);
    const double C56 =
        (C447 - (((C1902 * C4055) + C4033) * cnst7)) + (xAB * C451);
    gx[38] += (cnst1008 * C56) - (cnst1008 * C119);
    const double C1104 = -(((cnst1287 + (C2983 * C4054)) + C4090) * cnst7);
    gy[19] += ((-(0.5 * C51)) - (0.5 * C114)) + ((xAB * C1104) + cnst402);
    const double C65 = cnst1080 + (yAB * C926);
    const double C128 =
        (C512 - (((C2850 * C4053) + C4081) * cnst7)) + (yAB * C1010);
    gy[39] += (cnst1008 * C65) - (cnst1008 * C128);
    const double C79 = cnst1611 + (yAB * C946);
    const double C142 =
        (C534 - (((C2850 * C4055) + C4084) * cnst7)) + (yAB * C1030);
    gy[41] += (cnst1008 * C79) - (cnst1008 * C142);
    const double cnst1664 = C2402 * be;
    gy[25] +=
        ((-(0.5 * C93)) - (0.5 * C156)) +
        ((zAB * C1104) - (((cnst1664 + (C3059 * C4054)) + C4092) * cnst7));
    const double C625 =
        (cnst1594 - ((C2269 * C4055) * cnst7)) - ((C2346 * p) * cnst7);
    gx[26] +=
        ((-(0.5 * C98)) - (0.5 * C161)) + ((C787 + cnst1575) + (zAB * C625));
    const double C1114 =
        (cnst1578 - ((C2983 * C4055) * cnst7)) - ((C3059 * p) * cnst7);
    gy[26] +=
        ((-(0.5 * C100)) - (0.5 * C163)) + ((C865 + cnst1577) + (zAB * C1114));
    const double C1574 = -(((C3690 * C4053) + C4123) * cnst7);
    gz[24] += ((-(0.5 * C88)) - (0.5 * C151)) +
              ((C599 - (((C3766 * C4053) + C4126) * cnst7)) + (zAB * C1574));
    const double C121 = C1029 + (xAB * C1030);
    const double C58 = (xAB * C946) - (cnst759 - cnst1376);
    gy[38] += (cnst1008 * C58) - (cnst1008 * C121);
    const double C614 = -(((C2269 * C4054) + C4088) * cnst7);
    gx[25] +=
        ((-(0.5 * C91)) - (0.5 * C154)) + ((zAB * C614) - (cnst997 - cnst1436));
    const double C116 = C1499 + (xAB * C1500);
    const double C53 = (xAB * C1416) - (cnst997 - cnst1394);
    gz[37] += (cnst1008 * C53) - (cnst1008 * C116);
    const double C77 = C478 + (yAB * C451);
    const double C140 = (yAB * C538) - (cnst759 - cnst1409);
    gx[41] += (cnst1008 * C77) - (cnst1008 * C140);
    const double C67 = C1435 + (yAB * C1406);
    const double C130 = (yAB * C1490) - (cnst671 - cnst1426);
    gz[39] += (cnst1008 * C67) - (cnst1008 * C130);
    const double C603 = -(((cnst1287 + (C2269 * C4053)) + C4047) * cnst7);
    gx[21] += ((-(0.5 * C63)) - (0.5 * C126)) + ((yAB * C603) + cnst365);
    const double C107 = C1009 + (xAB * C1010);
    const double C44 = (C686 + cnst1490) + (xAB * C926);
    gy[36] += (cnst1008 * C44) - (cnst1008 * C107);
    gx[24] += ((-(0.5 * C84)) - (0.5 * C147)) +
              ((zAB * C603) - (((cnst1664 + (C2346 * C4053)) + C4050) * cnst7));
    const double C109 = cnst465 + (xAB * C1490);
    const double C46 = (C767 + cnst1507) + (xAB * C1406);
    gz[36] += (cnst1008 * C46) - (cnst1008 * C109);
    const double C70 = C469 + (yAB * C440);
    const double C133 = (C696 + cnst1556) + (yAB * C527);
    gx[40] += (cnst1008 * C70) - (cnst1008 * C133);
    gy[21] += ((-(0.5 * C65)) - (0.5 * C128)) + (cnst1606 + (yAB * C1094));
    const double C74 = cnst460 + (yAB * C1416);
    const double C137 = (C855 + cnst1573) + (yAB * C1500);
    gz[40] += (cnst1008 * C74) - (cnst1008 * C137);
    const double cnst1790 = ((C6902 - ((C3766 * C4031) * cnst3)) - C6903) -
                            ((C6346 * C6848) * cnst2);
    const double C1648 =
        ((3 * C4122) - ((cnst1664 + (C3766 * C4055)) * cnst7)) -
        (((cnst1790 + (3 * C6955)) * p) * cnst7);
    gz[26] +=
        ((-(0.5 * C102)) - (0.5 * C165)) + ((C1648 + C621) + (zAB * C1594));
    const double C1584 = -(((C3690 * C4054) + C4125) * cnst7);
    gz[25] += ((-(0.5 * C95)) - (0.5 * C158)) +
              ((C610 - (((C3766 * C4054) + C4127) * cnst7)) + (zAB * C1584));
    gy[23] += ((-(0.5 * C79)) - (0.5 * C142)) + (cnst1269 + (yAB * C1114));
    gx[23] += ((-(0.5 * C77)) - (0.5 * C140)) + (C1113 + (yAB * C625));
    gz[21] += ((-(0.5 * C67)) - (0.5 * C130)) + (C1603 + (yAB * C1574));
    const double C105 = (xAB * C516) + cnst1080;
    const double cnst1838 = ((C6884 - ((C1902 * C4025) * cnst3)) - C6885) -
                            ((C4190 * C6842) * cnst2);
    const double C428 =
        ((3 * C4056) - ((cnst1022 + (C1902 * C4053)) * cnst7)) -
        (((cnst1838 + ((3 * (C1901 - cnst651)) * cnst168)) * p) * cnst7);
    const double C40 = (C428 + C425) + (xAB * C429);
    gx[36] += (cnst1008 * C40) - (cnst1008 * C105);
    gx[19] += ((-(0.5 * C49)) - (0.5 * C112)) + (cnst1590 + (xAB * C614));
    gx[20] += ((-(0.5 * C56)) - (0.5 * C119)) + (cnst1265 + (xAB * C625));
    gx[22] += ((-(0.5 * C70)) - (0.5 * C133)) + (cnst402 + (yAB * C614));
    gz[22] += ((-(0.5 * C74)) - (0.5 * C137)) + (C1612 + (yAB * C1584));
    const double C72 = (yAB * C936) + cnst1285;
    const double cnst1878 = ((C6896 - ((C2850 * C4027) * cnst3)) - C6897) -
                            ((C5281 * C6847) * cnst2);
    const double C1048 =
        ((3 * C4079) - ((cnst1084 + (C2850 * C4054)) * cnst7)) -
        (((cnst1878 + (3 * cnst1143)) * p) * cnst7);
    const double C135 = (C1048 + C523) + (yAB * C1020);
    gy[40] += (cnst1008 * C72) - (cnst1008 * C135);
    gy[20] += ((-(0.5 * C58)) - (0.5 * C121)) + (C1113 + (xAB * C1114));
    gz[19] += ((-(0.5 * C53)) - (0.5 * C116)) + (C1583 + (xAB * C1584));
    gy[18] += ((-(0.5 * C44)) - (0.5 * C107)) + (cnst365 + (xAB * C1094));
    gz[18] += ((-(0.5 * C46)) - (0.5 * C109)) + (C1573 + (xAB * C1574));
    gy[22] += ((-(0.5 * C72)) - (0.5 * C135)) + ((yAB * C1104) + cnst1347);
    gx[18] += ((-(0.5 * C40)) - (0.5 * C105)) + ((xAB * C603) + cnst1075);
}
