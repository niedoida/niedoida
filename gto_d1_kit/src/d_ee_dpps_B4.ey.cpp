/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2110_2(const double ae,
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
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C4027 = be * yAB;
    const double C4168 = p * q;
    const double C4169 = p + q;
    const double cnst3 = 1 / (C4168 * (std::sqrt(C4169)));
    const double C6851 = std::pow(Pi, 2.5);
    const double C6906 = 4 * C6851;
    const double xAB = xA - xB;
    const double C6849 = bs[0];
    const double cnst5 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst11 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst11);
    const double C6850 = ae * be;
    const double kab = std::exp(
        (-((C6850 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C6947 = kcd * (kab * C6850);
    const double C6969 = C6849 * C6947;
    const double C6848 = C4169 * p;
    const double cnst20 = 1 / C6848;
    const double C6826 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst5);
    const double C6846 = bs[1];
    const double C6824 = C4168 * be;
    const double C6946 = kcd * (kab * C6824);
    const double C6968 = C6846 * C6946;
    const double cnst31 =
        ((((C6826 * C6968) * cnst20) - ((xAB * C6969) * cnst2)) * C6906) *
        cnst3;
    const double C4191 = -cnst31;
    const double C6832 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst5);
    const double C6971 = C6846 * C6947;
    const double C6853 = bs[2];
    const double C6970 = C6853 * C6946;
    const double cnst46 =
        ((((C6826 * C6970) * cnst20) - ((xAB * C6971) * cnst2)) * C6906) *
        cnst3;
    const double C4192 = -cnst46;
    const double C6878 = (C4192 * C4168) * cnst20;
    const double C2132 = -(((C4191 * C4027) * cnst2) + (C6832 * C6878));
    const double C4068 = C2132 * cnst1;
    const double C4031 = be * zAB;
    const double C4055 = C4031 + (de * zCD);
    const double C6834 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst5);
    const double C2345 = -(((C4191 * C4031) * cnst2) + (C6834 * C6878));
    const double C6973 = C6853 * C6947;
    const double C6858 = bs[3];
    const double C6972 = C6858 * C6946;
    const double cnst69 =
        ((((C6826 * C6972) * cnst20) - ((xAB * C6973) * cnst2)) * C6906) *
        cnst3;
    const double C4686 = -cnst69;
    const double C6901 = (C4686 * C4168) * cnst20;
    const double C4346 = -(((C4192 * C4031) * cnst2) + (C6834 * C6901));
    const double cnst73 = (C4346 * C4168) * cnst20;
    const double C2238 = -(((C2345 * C4027) * cnst2) + (C6832 * cnst73));
    const double C4045 = C2238 * cnst5;
    const double cnst78 = 1 / (2 * p);
    const double C6965 = (C4191 - C6878) * cnst78;
    const double C2270 = C6965 - (((C2345 * C4031) * cnst2) + (C6834 * cnst73));
    const double C6967 = (C4192 - C6901) * cnst78;
    const double C6976 = C6858 * C6947;
    const double C6860 = bs[4];
    const double C6975 = C6860 * C6946;
    const double cnst95 =
        ((((C6826 * C6975) * cnst20) - ((xAB * C6976) * cnst2)) * C6906) *
        cnst3;
    const double C4921 = -cnst95;
    const double C6916 = (C4921 * C4168) * cnst20;
    const double C4835 = -(((C4686 * C4031) * cnst2) + (C6834 * C6916));
    const double cnst99 = (C4835 * C4168) * cnst20;
    const double C4363 = C6967 - (((C4346 * C4031) * cnst2) + (C6834 * cnst99));
    const double C6890 = (C4363 * C4168) * cnst20;
    const double C2315 = -(((C2270 * C4027) * cnst2) + (C6832 * C6890));
    const double C4049 = C2315 * p;
    const double C868 = (C4068 - (C4055 * C4045)) - (C4049 * cnst5);
    const double C6883 = C6832 * C4168;
    const double C6884 = C6834 * C4168;
    const double C6974 = (C4686 - C6916) * cnst78;
    const double C6978 = C6860 * C6947;
    const double C6977 = (bs[5]) * C6946;
    const double cnst117 =
        ((((C6826 * C6977) * cnst20) - ((xAB * C6978) * cnst2)) * C6906) *
        cnst3;
    const double C5025 = -cnst117;
    const double cnst124 =
        ((-(((C4921 * C4031) * cnst2) + ((C5025 * C6884) * cnst20))) * C6884) *
        cnst20;
    const double C4820 = C6974 - (((C4835 * C4031) * cnst2) + cnst124);
    const double C4597 =
        ((C4346 - cnst99) * cnst2) -
        (((C4363 * C4031) * cnst2) + ((C4820 * C6884) * cnst20));
    const double C2346 = ((C2345 - cnst73) * cnst2) -
                         (((C2270 * C4031) * cnst2) + (C6834 * C6890));
    const double cnst144 =
        ((-(((C2346 * C4027) * cnst2) + ((C4597 * C6883) * cnst20))) * p) *
        cnst5;
    const double C413 =
        ((C4045 - ((C2315 * C4055) * cnst5)) - cnst144) + (zAB * C868);
    gx[17] += cnst0 * C413;
    gz[11] += cnst0 * C413;
    const double C4070 = C2345 * cnst1;
    const double C4054 = C4027 + (de * yCD);
    const double C4297 = -(((C4192 * C4027) * cnst2) + (C6832 * C6901));
    const double cnst154 = (C4297 * C4168) * cnst20;
    const double C2087 =
        C6965 - (((C2132 * C4027) * cnst2) + (C6832 * cnst154));
    const double C4776 = -(((C4686 * C4027) * cnst2) + (C6832 * C6916));
    const double cnst166 = (C4776 * C4168) * cnst20;
    const double C4314 =
        C6967 - (((C4297 * C4027) * cnst2) + (C6832 * cnst166));
    const double C6887 = (C4314 * C4168) * cnst20;
    const double C2163 = -(((C2087 * C4031) * cnst2) + (C6834 * C6887));
    const double C4043 = C2163 * p;
    const double C858 = (C4070 - (C4054 * C4045)) - (C4043 * cnst5);
    const double C4064 = C2270 * cnst1;
    const double C6966 = (C2270 - C6890) * cnst78;
    const double C4523 =
        -(((C4363 * C4027) * cnst2) + ((C4820 * C6883) * cnst20));
    const double C4063 =
        ((C6966 - (((C2315 * C4027) * cnst2) + ((C4523 * C6883) * cnst20))) *
         p) *
        cnst5;
    const double C643 = (C4064 - ((C2315 * C4054) * cnst5)) - C4063;
    const double C406 = C643 + (zAB * C858);
    gx[16] += cnst0 * C406;
    gz[10] += cnst0 * C406;
    const double C4059 = C2087 * cnst1;
    const double C392 =
        ((C4059 - ((C2163 * C4055) * cnst5)) - C4063) + (yAB * C868);
    gx[14] += cnst0 * C392;
    gy[11] += cnst0 * C392;
    const double cnst202 =
        ((-(((C4921 * C4027) * cnst2) + ((C5025 * C6883) * cnst20))) * C6883) *
        cnst20;
    const double C4761 = C6974 - (((C4776 * C4027) * cnst2) + cnst202);
    const double C4408 =
        ((C4297 - cnst166) * cnst2) -
        (((C4314 * C4027) * cnst2) + ((C4761 * C6883) * cnst20));
    const double C2133 = ((C2132 - cnst154) * cnst2) -
                         (((C2087 * C4027) * cnst2) + (C6832 * C6887));
    const double C4044 =
        (-(((C2133 * C4031) * cnst2) + ((C4408 * C6884) * cnst20))) * p;
    const double C385 =
        ((C4045 - ((C2163 * C4054) * cnst5)) - (C4044 * cnst5)) + (yAB * C858);
    gx[13] += cnst0 * C385;
    gy[10] += cnst0 * C385;
    const double C4024 = be * xAB;
    const double cnst229 =
        ((((C6832 * C6968) * cnst20) - ((yAB * C6969) * cnst2)) * C6906) *
        cnst3;
    const double C5076 = -cnst229;
    const double cnst238 =
        ((((C6832 * C6970) * cnst20) - ((yAB * C6971) * cnst2)) * C6906) *
        cnst3;
    const double C5077 = -cnst238;
    const double C6919 = (C5077 * C4168) * cnst20;
    const double C2640 = -(((C5076 * C4024) * cnst2) + (C6826 * C6919));
    const double C4100 = C2640 * cnst1;
    const double C3058 = -(((C5076 * C4031) * cnst2) + (C6834 * C6919));
    const double cnst255 =
        ((((C6832 * C6972) * cnst20) - ((yAB * C6973) * cnst2)) * C6906) *
        cnst3;
    const double C5584 = -cnst255;
    const double C6922 = (C5584 * C4168) * cnst20;
    const double C5240 = -(((C5077 * C4031) * cnst2) + (C6834 * C6922));
    const double cnst259 = (C5240 * C4168) * cnst20;
    const double C2760 = -(((C3058 * C4024) * cnst2) + (C6826 * cnst259));
    const double C4083 = C2760 * cnst5;
    const double C6979 = (C5076 - C6919) * cnst78;
    const double C2983 =
        C6979 - (((C3058 * C4031) * cnst2) + (C6834 * cnst259));
    const double C6981 = (C5077 - C6922) * cnst78;
    const double cnst280 =
        ((((C6832 * C6975) * cnst20) - ((yAB * C6976) * cnst2)) * C6906) *
        cnst3;
    const double C5810 = -cnst280;
    const double C6925 = (C5810 * C4168) * cnst20;
    const double C5702 = -(((C5584 * C4031) * cnst2) + (C6834 * C6925));
    const double cnst284 = (C5702 * C4168) * cnst20;
    const double C5255 =
        C6981 - (((C5240 * C4031) * cnst2) + (C6834 * cnst284));
    const double C6921 = (C5255 * C4168) * cnst20;
    const double C2984 = -(((C2983 * C4024) * cnst2) + (C6826 * C6921));
    const double C4094 = C2984 * p;
    const double C1273 = (C4100 - (C4055 * C4083)) - (C4094 * cnst5);
    const double C6877 = C6826 * C4168;
    const double C6982 = (C5584 - C6925) * cnst78;
    const double cnst302 =
        ((((C6832 * C6977) * cnst20) - ((yAB * C6978) * cnst2)) * C6906) *
        cnst3;
    const double C5906 = -cnst302;
    const double cnst309 =
        ((-(((C5810 * C4031) * cnst2) + ((C5906 * C6884) * cnst20))) * C6884) *
        cnst20;
    const double C5717 = C6982 - (((C5702 * C4031) * cnst2) + cnst309);
    const double C5484 =
        ((C5240 - cnst284) * cnst2) -
        (((C5255 * C4031) * cnst2) + ((C5717 * C6884) * cnst20));
    const double C3059 = ((C3058 - cnst259) * cnst2) -
                         (((C2983 * C4031) * cnst2) + (C6834 * C6921));
    const double cnst329 =
        ((-(((C3059 * C4024) * cnst2) + ((C5484 * C6877) * cnst20))) * p) *
        cnst5;
    const double C1113 = (C4083 - ((C2984 * C4055) * cnst5)) - cnst329;
    const double C352 = C1113 + (zAB * C1273);
    gy[35] += cnst0 * C352;
    gz[32] += cnst0 * C352;
    const double C5078 = -(((C5077 * C4024) * cnst2) + (C6826 * C6922));
    const double cnst338 = (C5078 * C4168) * cnst20;
    const double C2623 =
        C6979 - (((C2640 * C4024) * cnst2) + (C6826 * cnst338));
    const double C4080 = C2623 * cnst1;
    const double C5599 = -(((C5584 * C4024) * cnst2) + (C6826 * C6925));
    const double cnst350 = (C5599 * C4168) * cnst20;
    const double C5093 =
        C6981 - (((C5078 * C4024) * cnst2) + (C6826 * cnst350));
    const double cnst354 = (C5093 * C4168) * cnst20;
    const double C2700 = -(((C2623 * C4031) * cnst2) + (C6834 * cnst354));
    const double C6980 = (C2983 - C6921) * cnst78;
    const double cnst366 =
        ((-(((C5255 * C4024) * cnst2) + ((C5717 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C4107 =
        ((C6980 - (((C2984 * C4024) * cnst2) + cnst366)) * p) * cnst5;
    const double C1000 = (C4080 - ((C2700 * C4055) * cnst5)) - C4107;
    const double C310 = C1000 + (xAB * C1273);
    gy[29] += cnst0 * C310;
    gx[32] += cnst0 * C310;
    const double C4102 = C3058 * cnst1;
    const double C4053 = C4024 + (de * xCD);
    const double C4078 = C2700 * p;
    const double C1255 = (C4102 - (C4053 * C4083)) - (C4078 * cnst5);
    const double C4093 = C2983 * cnst1;
    const double C1093 = (C4093 - ((C2984 * C4053) * cnst5)) - C4107;
    const double C338 = C1093 + (zAB * C1255);
    gy[33] += cnst0 * C338;
    gz[30] += cnst0 * C338;
    const double cnst389 =
        ((-(((C5810 * C4024) * cnst2) + ((C5906 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C5614 = C6982 - (((C5599 * C4024) * cnst2) + cnst389);
    const double C5108 =
        ((C5078 - cnst350) * cnst2) -
        (((C5093 * C4024) * cnst2) + ((C5614 * C6877) * cnst20));
    const double C2624 = ((C2640 - cnst338) * cnst2) -
                         (((C2623 * C4024) * cnst2) + (C6826 * cnst354));
    const double C4077 =
        (-(((C2624 * C4031) * cnst2) + ((C5108 * C6884) * cnst20))) * p;
    const double C296 =
        ((C4083 - ((C2700 * C4053) * cnst5)) - (C4077 * cnst5)) + (xAB * C1255);
    gy[27] += cnst0 * C296;
    gx[30] += cnst0 * C296;
    const double cnst416 =
        ((((C6834 * C6968) * cnst20) - ((zAB * C6969) * cnst2)) * C6906) *
        cnst3;
    const double C5957 = -cnst416;
    const double cnst425 =
        ((((C6834 * C6970) * cnst20) - ((zAB * C6971) * cnst2)) * C6906) *
        cnst3;
    const double C5958 = -cnst425;
    const double C6926 = (C5958 * C4168) * cnst20;
    const double C3347 = -(((C5957 * C4024) * cnst2) + (C6826 * C6926));
    const double C4141 = C3347 * cnst1;
    const double C3556 = -(((C5957 * C4027) * cnst2) + (C6832 * C6926));
    const double cnst442 =
        ((((C6834 * C6972) * cnst20) - ((zAB * C6973) * cnst2)) * C6906) *
        cnst3;
    const double C6464 = -cnst442;
    const double C6929 = (C6464 * C4168) * cnst20;
    const double C6074 = -(((C5958 * C4027) * cnst2) + (C6832 * C6929));
    const double cnst446 = (C6074 * C4168) * cnst20;
    const double C3422 = -(((C3556 * C4024) * cnst2) + (C6826 * cnst446));
    const double C4120 = C3422 * cnst5;
    const double C6983 = (C5957 - C6926) * cnst78;
    const double C3511 =
        C6983 - (((C3556 * C4027) * cnst2) + (C6832 * cnst446));
    const double C6985 = (C5958 - C6929) * cnst78;
    const double cnst467 =
        ((((C6834 * C6975) * cnst20) - ((zAB * C6976) * cnst2)) * C6906) *
        cnst3;
    const double C6688 = -cnst467;
    const double C6930 = (C6688 * C4168) * cnst20;
    const double C6523 = -(((C6464 * C4027) * cnst2) + (C6832 * C6930));
    const double cnst471 = (C6523 * C4168) * cnst20;
    const double C6089 =
        C6985 - (((C6074 * C4027) * cnst2) + (C6832 * cnst471));
    const double C6927 = (C6089 * C4168) * cnst20;
    const double C3512 = -(((C3511 * C4024) * cnst2) + (C6826 * C6927));
    const double C4127 = C3512 * p;
    const double C1666 = (C4141 - (C4054 * C4120)) - (C4127 * cnst5);
    const double C6986 = (C6464 - C6930) * cnst78;
    const double cnst489 =
        ((((C6834 * C6977) * cnst20) - ((zAB * C6978) * cnst2)) * C6906) *
        cnst3;
    const double C6784 = -cnst489;
    const double cnst496 =
        ((-(((C6688 * C4027) * cnst2) + ((C6784 * C6883) * cnst20))) * C6883) *
        cnst20;
    const double C6538 = C6986 - (((C6523 * C4027) * cnst2) + cnst496);
    const double C6179 =
        ((C6074 - cnst471) * cnst2) -
        (((C6089 * C4027) * cnst2) + ((C6538 * C6883) * cnst20));
    const double C3557 = ((C3556 - cnst446) * cnst2) -
                         (((C3511 * C4027) * cnst2) + (C6832 * C6927));
    const double C4128 =
        (-(((C3557 * C4024) * cnst2) + ((C6179 * C6877) * cnst20))) * p;
    const double C1499 = (C4120 - ((C3512 * C4054) * cnst5)) - (C4128 * cnst5);
    const double C263 = C1499 + (yAB * C1666);
    gz[4] += cnst0 * C263;
    gy[7] += cnst0 * C263;
    const double C5959 = -(((C5958 * C4024) * cnst2) + (C6826 * C6929));
    const double cnst525 = (C5959 * C4168) * cnst20;
    const double C3330 =
        C6983 - (((C3347 * C4024) * cnst2) + (C6826 * cnst525));
    const double C4121 = C3330 * cnst1;
    const double C6479 = -(((C6464 * C4024) * cnst2) + (C6826 * C6930));
    const double cnst537 = (C6479 * C4168) * cnst20;
    const double C5974 =
        C6985 - (((C5959 * C4024) * cnst2) + (C6826 * cnst537));
    const double cnst541 = (C5974 * C4168) * cnst20;
    const double C3377 = -(((C3330 * C4027) * cnst2) + (C6832 * cnst541));
    const double cnst547 = (C3511 - C6927) * cnst78;
    const double cnst554 =
        ((-(((C6089 * C4024) * cnst2) + ((C6538 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C4146 =
        ((cnst547 - (((C3512 * C4024) * cnst2) + cnst554)) * p) * cnst5;
    const double C1444 = (C4121 - ((C3377 * C4054) * cnst5)) - C4146;
    const double C242 = C1444 + (xAB * C1666);
    gz[1] += cnst0 * C242;
    gx[7] += cnst0 * C242;
    const double C4140 = C3556 * cnst1;
    const double C4117 = C3377 * p;
    const double C1657 = (C4140 - (C4053 * C4120)) - (C4117 * cnst5);
    const double C4126 = C3511 * cnst1;
    const double C1489 = (C4126 - ((C3512 * C4053) * cnst5)) - C4146;
    const double C256 = C1489 + (yAB * C1657);
    gz[3] += cnst0 * C256;
    gy[6] += cnst0 * C256;
    const double cnst577 =
        ((-(((C6688 * C4024) * cnst2) + ((C6784 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C6494 = C6986 - (((C6479 * C4024) * cnst2) + cnst577);
    const double C5989 =
        ((C5959 - cnst537) * cnst2) -
        (((C5974 * C4024) * cnst2) + ((C6494 * C6877) * cnst20));
    const double C3331 = ((C3347 - cnst525) * cnst2) -
                         (((C3330 * C4024) * cnst2) + (C6826 * cnst541));
    const double C4116 =
        (-(((C3331 * C4027) * cnst2) + ((C5989 * C6883) * cnst20))) * p;
    const double C1435 = (C4120 - ((C3377 * C4053) * cnst5)) - (C4116 * cnst5);
    const double C235 = C1435 + (xAB * C1657);
    gz[0] += cnst0 * C235;
    gx[6] += cnst0 * C235;
    const double cnst598 = 2 * ((C6851 * kab) * kcd);
    const double C4220 = (cnst598 * C6849) * cnst3;
    const double C6881 = (C4220 * be) * cnst2;
    const double cnst601 = 1 / C4169;
    const double C4221 = (cnst598 * C6846) * cnst3;
    const double C7456 = (C4221 * q) * cnst601;
    const double C4341 = -((zAB * C6881) + (C6834 * C7456));
    const double C6888 = (C4341 * be) * cnst2;
    const double C6902 = (C4221 * be) * cnst2;
    const double C4698 = (cnst598 * C6853) * cnst3;
    const double C7459 = (C4698 * q) * cnst601;
    const double C4342 = -((zAB * C6902) + (C6834 * C7459));
    const double cnst611 = (C4342 * q) * cnst601;
    const double C2533 = -((xAB * C6888) + (C6826 * cnst611));
    const double cnst615 = (C2533 * be) * cnst5;
    const double cnst619 = 1 / (p * C6848);
    const double C6914 = (C4698 * be) * cnst2;
    const double C4917 = (cnst598 * C6858) * cnst3;
    const double C7462 = (C4917 * q) * cnst601;
    const double C5784 = -((zAB * C6914) + (C6834 * C7462));
    const double C6958 = (C5784 * C6824) * cnst619;
    const double C6923 = (C4342 * be) * cnst2;
    const double cnst628 =
        (((C6923 - ((C5240 * C4027) * cnst2)) - C6958) - (C6832 * cnst284)) *
        C6877;
    const double C6937 = (C4342 * C6824) * cnst619;
    const double C2953 =
        ((C6888 - ((C3058 * C4027) * cnst2)) - C6937) - (C6832 * cnst259);
    const double C3188 = -(((C2953 * C4024) * cnst2) + (cnst628 * cnst20));
    const double C4101 = C3188 * p;
    const double C1264 = (cnst615 - (C4054 * C4083)) - (C4101 * cnst5);
    const double C7455 = C6826 * q;
    const double C7468 = (C4221 - C7459) * cnst78;
    const double cnst642 = (C5784 * q) * cnst601;
    const double C4535 = C7468 - ((zAB * C6923) + (C6834 * cnst642));
    const double C7467 = (C4220 - C7456) * cnst78;
    const double C2282 = C7467 - ((zAB * C6888) + (C6834 * cnst611));
    const double C6841 = C2282 * be;
    const double C6895 = C6841 * cnst2;
    const double C2265 = -((xAB * C6895) + ((C4535 * C7455) * cnst601));
    const double cnst652 = C2265 * be;
    const double cnst653 = cnst652 * cnst5;
    const double C7469 = (C4698 - C7462) * cnst78;
    const double C7458 = C6834 * q;
    const double C5021 = (cnst598 * C6860) * cnst3;
    const double C6917 = (C4917 * be) * cnst2;
    const double C6756 = -((zAB * C6917) + ((C5021 * C7458) * cnst601));
    const double cnst667 = (C5784 * be) * cnst2;
    const double C4816 =
        C7469 - ((zAB * cnst667) + ((C6756 * C7458) * cnst601));
    const double C6950 = (C4816 * C6824) * cnst619;
    const double C6912 = (C4535 * be) * cnst2;
    const double C5413 = ((C6912 - ((C5255 * C4027) * cnst2)) - C6950) -
                         ((C5717 * C6883) * cnst20);
    const double C6941 = (C4535 * C6824) * cnst619;
    const double C3028 =
        ((C6895 - ((C2983 * C4027) * cnst2)) - C6941) - (C6832 * C6921);
    const double C4095 =
        (-(((C3028 * C4024) * cnst2) + ((C5413 * C6877) * cnst20))) * p;
    const double C4109 = C4095 * cnst5;
    const double C345 =
        ((cnst653 - ((C2984 * C4054) * cnst5)) - C4109) + (zAB * C1264);
    gy[34] += cnst0 * C345;
    gz[31] += cnst0 * C345;
    const double C6934 = (C4221 * C6824) * cnst619;
    const double C2849 =
        ((C6881 - ((C5076 * C4027) * cnst2)) - C6934) - (C6832 * C6919);
    const double C6945 = (C4698 * C6824) * cnst619;
    const double C5193 =
        ((C6902 - ((C5077 * C4027) * cnst2)) - C6945) - (C6832 * C6922);
    const double cnst697 = (C5193 * C4168) * cnst20;
    const double C2715 = -(((C2849 * C4024) * cnst2) + (C6826 * cnst697));
    const double C1195 = -(((C2715 * C4055) + C4101) * cnst5);
    const double C1246 = ((C2715 * cnst1) - ((C3188 * C4055) * cnst5)) - C4109;
    const double C289 = C1246 + (zAB * C1195);
    gy[8] += cnst0 * C289;
    gz[5] += cnst0 * C289;
    const double C1919 =
        ((C6881 - ((C4191 * C4024) * cnst2)) - C6934) - (C6826 * C6878);
    const double C4069 = C1919 * cnst1;
    const double C2041 =
        ((C6888 - ((C2345 * C4024) * cnst2)) - C6937) - (C6826 * cnst73);
    const double C4038 = C2041 * cnst5;
    const double C2269 =
        ((C6895 - ((C2270 * C4024) * cnst2)) - C6941) - (C6826 * C6890);
    const double C4065 = (C2269 * p) * cnst5;
    const double C790 = (C4069 - (C4055 * C4038)) - C4065;
    const double C4593 = ((C4342 - cnst642) * cnst2) -
                         ((zAB * C6912) + ((C4816 * C7458) * cnst601));
    const double C6943 = (C4593 * C6824) * cnst619;
    const double C2402 = ((C4341 - cnst611) * cnst2) -
                         ((zAB * C6895) + ((C4535 * C7458) * cnst601));
    const double C6843 = C2402 * be;
    const double C6899 = C6843 * cnst2;
    const double C2330 = ((C6899 - ((C2346 * C4024) * cnst2)) - C6943) -
                         ((C4597 * C6877) * cnst20);
    const double C624 =
        (C4038 - ((C2269 * C4055) * cnst5)) - ((C2330 * p) * cnst5);
    const double C350 = C624 + (zAB * C790);
    gx[35] += cnst0 * C350;
    gz[29] += cnst0 * C350;
    const double C4293 = -((yAB * C6902) + (C6832 * C7459));
    const double C6935 = (C4293 * C6824) * cnst619;
    const double C4292 = -((yAB * C6881) + (C6832 * C7456));
    const double C6885 = (C4292 * be) * cnst2;
    const double C1995 =
        ((C6885 - ((C2132 * C4024) * cnst2)) - C6935) - (C6826 * cnst154);
    const double C4665 = -((yAB * C6923) + (C6832 * cnst642));
    const double C2576 = -((yAB * C6888) + (C6832 * cnst611));
    const double cnst773 = C2576 * be;
    const double cnst774 = cnst773 * cnst2;
    const double C2478 =
        ((cnst774 - ((C2238 * C4024) * cnst2)) - ((C4665 * C6824) * cnst619)) -
        (((-(((C4346 * C4027) * cnst2) + (C6832 * cnst99))) * C6877) * cnst20);
    const double C4052 = C2478 * p;
    const double C709 = -(((C1995 * C4055) + C4052) * cnst5);
    const double C7457 = C6832 * q;
    const double C6942 =
        ((-((yAB * C6912) + ((C4816 * C7457) * cnst601))) * C6824) * cnst619;
    const double C2358 = -((yAB * C6895) + ((C4535 * C7457) * cnst601));
    const double C6842 = C2358 * be;
    const double C6897 = C6842 * cnst2;
    const double C2300 = ((C6897 - ((C2315 * C4024) * cnst2)) - C6942) -
                         ((C4523 * C6877) * cnst20);
    const double C4048 = C2300 * p;
    const double C4067 = C4048 * cnst5;
    const double C760 = ((C1995 * cnst1) - ((C2478 * C4055) * cnst5)) - C4067;
    const double C287 = C760 + (zAB * C709);
    gx[8] += cnst0 * C287;
    gz[2] += cnst0 * C287;
    const double cnst800 = cnst773 * cnst5;
    const double C848 = (cnst800 - (C4053 * C4045)) - (C4052 * cnst5);
    const double cnst805 = C6842 * cnst5;
    const double C399 =
        ((cnst805 - ((C2315 * C4053) * cnst5)) - C4067) + (zAB * C848);
    gx[15] += cnst0 * C399;
    gz[9] += cnst0 * C399;
    const double C780 = -(((C2041 * C4054) + C4052) * cnst5);
    const double cnst823 =
        ((-(((C4314 * C4031) * cnst2) + ((C4761 * C6884) * cnst20))) * C6877) *
        cnst20;
    const double C5850 = -((yAB * C6917) + ((C5021 * C7457) * cnst601));
    const double C5639 = -((yAB * C6914) + (C6832 * C7462));
    const double cnst834 = (C5639 * be) * cnst2;
    const double C4757 =
        C7469 - ((yAB * cnst834) + ((C5850 * C7457) * cnst601));
    const double cnst840 = (C4293 * be) * cnst2;
    const double cnst843 = (C5639 * q) * cnst601;
    const double C4375 = C7468 - ((yAB * cnst840) + (C6832 * cnst843));
    const double C6910 = (C4375 * be) * cnst2;
    const double cnst854 = (C4293 * q) * cnst601;
    const double C2099 = C7467 - ((yAB * C6885) + (C6832 * cnst854));
    const double C6839 = C2099 * be;
    const double C6891 = C6839 * cnst2;
    const double C2220 = -((zAB * C6891) + ((C4375 * C7458) * cnst601));
    const double cnst859 = C2220 * be;
    const double cnst864 =
        ((cnst859 * cnst2) - ((C2163 * C4024) * cnst2)) -
        (((-((zAB * C6910) + ((C4757 * C7458) * cnst601))) * C6824) * cnst619);
    const double C4042 = (cnst864 - cnst823) * p;
    const double C4062 = C4042 * cnst5;
    const double C751 = ((C2041 * cnst1) - ((C2478 * C4054) * cnst5)) - C4062;
    const double C322 = C751 + (yAB * C780);
    gx[31] += cnst0 * C322;
    gy[28] += cnst0 * C322;
    const double cnst866 = cnst859 * cnst5;
    const double C378 =
        ((cnst866 - ((C2163 * C4053) * cnst5)) - C4062) + (yAB * C848);
    gx[12] += cnst0 * C378;
    gy[9] += cnst0 * C378;
    const double C4035 = C1995 * cnst5;
    const double C6939 = (C4375 * C6824) * cnst619;
    const double C2086 =
        ((C6891 - ((C2087 * C4024) * cnst2)) - C6939) - (C6826 * C6887);
    const double C4060 = (C2086 * p) * cnst5;
    const double C699 = (C4069 - (C4054 * C4035)) - C4060;
    const double C4404 = ((C4293 - cnst843) * cnst2) -
                         ((yAB * C6910) + ((C4757 * C7457) * cnst601));
    const double C6940 = (C4404 * C6824) * cnst619;
    const double C2175 = ((C4292 - cnst854) * cnst2) -
                         ((yAB * C6891) + ((C4375 * C7457) * cnst601));
    const double C6840 = C2175 * be;
    const double C6893 = C6840 * cnst2;
    const double C2117 = ((C6893 - ((C2133 * C4024) * cnst2)) - C6940) -
                         ((C4408 * C6877) * cnst20);
    const double C526 =
        (C4035 - ((C2086 * C4054) * cnst5)) - ((C2117 * p) * cnst5);
    const double C259 = C526 + (yAB * C699);
    gx[4] += cnst0 * C259;
    gy[1] += cnst0 * C259;
    const double C4099 = C2849 * cnst1;
    const double C4091 = C2953 * cnst5;
    const double C4110 = (C3028 * p) * cnst5;
    const double C1348 = (C4099 - (C4055 * C4091)) - C4110;
    const double C3102 = ((C6899 - ((C3059 * C4027) * cnst2)) - C6943) -
                         ((C5484 * C6883) * cnst20);
    const double C1141 =
        (C4091 - ((C3028 * C4055) * cnst5)) - ((C3102 * p) * cnst5);
    const double C415 = C1141 + (zAB * C1348);
    gy[17] += cnst0 * C415;
    gz[14] += cnst0 * C415;
    const double C4079 = C2715 * cnst5;
    const double C4187 = -((xAB * C6902) + (C6826 * C7459));
    const double cnst918 = (C4187 * be) * cnst2;
    const double C4681 = -((xAB * C6914) + (C6826 * C7462));
    const double cnst924 = (C4681 * q) * cnst601;
    const double C4166 = C7468 - ((xAB * cnst918) + (C6826 * cnst924));
    const double C6931 = (C4166 * C6824) * cnst619;
    const double C4186 = -((xAB * C6881) + (C6826 * C7456));
    const double cnst931 = (C4186 * be) * cnst2;
    const double cnst934 = (C4187 * q) * cnst601;
    const double C1915 = C7467 - ((xAB * cnst931) + (C6826 * cnst934));
    const double C6822 = C1915 * be;
    const double C6874 = C6822 * cnst2;
    const double C2670 =
        ((C6874 - ((C2623 * C4027) * cnst2)) - C6931) - (C6832 * cnst354);
    const double C4104 = (C2670 * p) * cnst5;
    const double C1177 = (C4099 - (C4053 * C4079)) - C4104;
    const double C4940 = -((xAB * C6917) + ((C5021 * C7455) * cnst601));
    const double cnst956 = (C4681 * be) * cnst2;
    const double C4727 =
        C7469 - ((xAB * cnst956) + ((C4940 * C7455) * cnst601));
    const double C6908 = (C4166 * be) * cnst2;
    const double C4204 = ((C4187 - cnst924) * cnst2) -
                         ((xAB * C6908) + ((C4727 * C7455) * cnst601));
    const double C6933 = (C4204 * C6824) * cnst619;
    const double C1897 = ((C4186 - cnst934) * cnst2) -
                         ((xAB * C6874) + ((C4166 * C7455) * cnst601));
    const double C6829 = C1897 * be;
    const double C6879 = C6829 * cnst2;
    const double C2655 = ((C6879 - ((C2624 * C4027) * cnst2)) - C6933) -
                         ((C5108 * C6883) * cnst20);
    const double C955 =
        (C4079 - ((C2670 * C4053) * cnst5)) - ((C2655 * p) * cnst5);
    const double C233 = C955 + (xAB * C1177);
    gy[0] += cnst0 * C233;
    gx[3] += cnst0 * C233;
    const double C3765 =
        ((C6881 - ((C5957 * C4031) * cnst2)) - C6934) - (C6834 * C6926);
    const double C4143 = C3765 * cnst1;
    const double C6120 =
        ((C6902 - ((C5958 * C4031) * cnst2)) - C6945) - (C6834 * C6929);
    const double cnst986 = (C6120 * C4168) * cnst20;
    const double C3660 = -(((C3765 * C4027) * cnst2) + (C6832 * cnst986));
    const double C4132 = C3660 * cnst5;
    const double C3587 =
        ((C6891 - ((C3511 * C4031) * cnst2)) - C6939) - (C6834 * C6927);
    const double C4150 = (C3587 * p) * cnst5;
    const double C1819 = (C4143 - (C4054 * C4132)) - C4150;
    const double C3631 = ((C6893 - ((C3557 * C4031) * cnst2)) - C6940) -
                         ((C6179 * C6884) * cnst20);
    const double C4151 = (C3631 * p) * cnst5;
    const double C1555 = (C4132 - ((C3587 * C4054) * cnst5)) - C4151;
    const double C389 = C1555 + (yAB * C1819);
    gz[13] += cnst0 * C389;
    gy[16] += cnst0 * C389;
    const double cnst1006 = 0.5 * cnst0;
    const double C1500 =
        ((C3556 * cnst5) - ((C3511 * C4054) * cnst5)) - ((C3557 * p) * cnst5);
    const double C3616 = (3 * cnst547) - (((C3557 * C4027) * cnst2) +
                                          ((C6179 * C6883) * cnst20));
    const double C137 =
        (((3 * C4126) - ((C3557 * C4054) * cnst5)) - ((C3616 * p) * cnst5)) +
        (yAB * C1500);
    const double cnst1026 = cnst1006 * C137;
    const double C1416 = -(((C3330 * C4054) + C4117) * cnst5);
    const double C74 = C1444 + (yAB * C1416);
    const double cnst1031 = cnst1006 * C74;
    gz[40] += cnst1031 - cnst1026;
    gy[43] += cnst1031 - cnst1026;
    const double C1490 = -(((C3511 * C4053) + C4127) * cnst5);
    const double C109 = C1489 + (xAB * C1490);
    const double cnst1036 = cnst1006 * C109;
    const double C1406 =
        ((C3347 * cnst5) - ((C3330 * C4053) * cnst5)) - ((C3331 * p) * cnst5);
    const double C3332 =
        ((3 * (C3330 - cnst541)) * cnst78) -
        (((C3331 * C4024) * cnst2) + ((C5989 * C6877) * cnst20));
    const double C46 =
        (((3 * C4121) - ((C3331 * C4053) * cnst5)) - ((C3332 * p) * cnst5)) +
        (xAB * C1406);
    const double cnst1058 = cnst1006 * C46;
    gz[36] += cnst1058 - cnst1036;
    gx[42] += cnst1058 - cnst1036;
    const double C116 = C1499 + (xAB * C1500);
    const double cnst1060 = cnst1006 * C116;
    const double C53 = (xAB * C1416) - (((C3331 * C4054) + C4116) * cnst5);
    const double cnst1065 = cnst1006 * C53;
    gz[37] += cnst1065 - cnst1060;
    gx[43] += cnst1065 - cnst1060;
    const double C130 = (yAB * C1490) - (((C3557 * C4053) + C4128) * cnst5);
    const double cnst1070 = cnst1006 * C130;
    const double C67 = C1435 + (yAB * C1406);
    const double cnst1072 = cnst1006 * C67;
    gz[39] += cnst1072 - cnst1070;
    gy[42] += cnst1072 - cnst1070;
    const double C3467 = -(((C3765 * C4024) * cnst2) + (C6826 * cnst986));
    const double C4124 = C3467 * cnst5;
    const double C3407 =
        ((C6874 - ((C3330 * C4031) * cnst2)) - C6931) - (C6834 * cnst541);
    const double C4145 = (C3407 * p) * cnst5;
    const double C1735 = (C4143 - (C4053 * C4124)) - C4145;
    const double C3392 = ((C6879 - ((C3331 * C4031) * cnst2)) - C6933) -
                         ((C5989 * C6884) * cnst20);
    const double C4144 = (C3392 * p) * cnst5;
    const double C1462 = (C4124 - ((C3407 * C4053) * cnst5)) - C4144;
    const double C298 = C1462 + (xAB * C1735);
    gz[27] += cnst0 * C298;
    gx[33] += cnst0 * C298;
    const double C7168 = C4186 * cnst1;
    const double C7160 = C2265 * p;
    const double C787 = (C7168 - ((C2533 * C4055) * cnst5)) - (C7160 * cnst5);
    gy[32] += cnst0 * ((C1246 - C787) + (yAB * C1273));
    const double C1330 = -(((C2953 * C4053) + C4101) * cnst5);
    const double C1123 = -(((C3028 * C4053) + C4095) * cnst5);
    const double C401 = C1123 + (zAB * C1330);
    gy[15] += cnst0 * C401;
    gz[12] += cnst0 * C401;
    const double C2446 = -((xAB * C6885) + (C6826 * cnst854));
    const double C2082 = -((xAB * C6891) + ((C4375 * C7455) * cnst601));
    const double C7158 = C2082 * p;
    const double C696 = (C7168 - ((C2446 * C4054) * cnst5)) - (C7158 * cnst5);
    const double C6951 = (C4917 * C6824) * cnst619;
    const double C6581 =
        ((C6914 - ((C6464 * C4031) * cnst2)) - C6951) - (C6834 * C6930);
    const double cnst1128 = (C6581 * C4168) * cnst20;
    const double cnst1132 =
        ((-(((C6120 * C4027) * cnst2) + (C6832 * cnst1128))) * C6877) * cnst20;
    const double C3895 = -(((C3660 * C4024) * cnst2) + cnst1132);
    const double C6949 = (C4757 * C6824) * cnst619;
    const double C6222 = ((C6910 - ((C6089 * C4031) * cnst2)) - C6949) -
                         ((C6538 * C6884) * cnst20);
    const double C4129 =
        (-(((C3587 * C4024) * cnst2) + ((C6222 * C6877) * cnst20))) * p;
    const double C4149 = C4129 * cnst5;
    const double C284 =
        ((((C3467 * cnst1) - ((C3895 * C4054) * cnst5)) - C4149) - C696) +
        (zAB * C1666);
    gz[7] += cnst0 * C284;
    const double C7167 = C4292 * cnst1;
    const double C1991 = -((yAB * C6874) + ((C4166 * C7457) * cnst601));
    const double C7154 = C1991 * p;
    const double C686 = (C7167 - ((C2446 * C4053) * cnst5)) - (C7154 * cnst5);
    const double C6948 = (C4727 * C6824) * cnst619;
    const double C6105 = ((C6908 - ((C5974 * C4031) * cnst2)) - C6948) -
                         ((C6494 * C6884) * cnst20);
    const double C4123 =
        (-(((C3407 * C4027) * cnst2) + ((C6105 * C6883) * cnst20))) * p;
    const double cnst1175 =
        (((C3660 * cnst1) - ((C3895 * C4053) * cnst5)) - (C4123 * cnst5)) -
        C686;
    gz[6] += cnst0 * (cnst1175 + (zAB * C1657));
    const double C7161 = C2358 * p;
    const double C865 = (C7167 - ((C2576 * C4055) * cnst5)) - (C7161 * cnst5);
    gx[11] += cnst0 * ((C760 - C865) + (xAB * C868));
    const double C613 = -(((C2269 * C4054) + C4048) * cnst5);
    const double C343 = C613 + (zAB * C780);
    gx[34] += cnst0 * C343;
    gz[28] += cnst0 * C343;
    const double C7169 = C4341 * cnst1;
    const double C7159 = C2220 * p;
    const double C855 = (C7169 - ((C2576 * C4054) * cnst5)) - (C7159 * cnst5);
    gx[10] += cnst0 * ((C751 - C855) + (xAB * C858));
    const double C537 = -(((C2086 * C4055) + C4042) * cnst5);
    const double C266 = C537 + (yAB * C709);
    gx[5] += cnst0 * C266;
    gy[2] += cnst0 * C266;
    const double C2037 = -((zAB * C6874) + ((C4166 * C7458) * cnst601));
    const double C7157 = C2037 * p;
    const double C767 = (C7169 - ((C2533 * C4053) * cnst5)) - (C7157 * cnst5);
    const double cnst1215 =
        ((-(((C5093 * C4031) * cnst2) + ((C5614 * C6884) * cnst20))) * C6883) *
        cnst20;
    const double cnst1222 = C2037 * be;
    const double cnst1227 =
        ((cnst1222 * cnst2) - ((C2700 * C4027) * cnst2)) -
        (((-((zAB * C6908) + ((C4727 * C7458) * cnst601))) * C6824) * cnst619);
    const double C4082 = (cnst1227 - cnst1215) * p;
    const double cnst1228 =
        (((C2953 * cnst1) - ((C3188 * C4053) * cnst5)) - (C4082 * cnst5)) -
        C767;
    gy[30] += cnst0 * (cnst1228 + (yAB * C1255));
    const double C538 = -(((C2087 * C4055) + C4043) * cnst5);
    const double C140 = (yAB * C538) - (((C2133 * C4055) + C4044) * cnst5);
    const double cnst1236 = cnst1006 * C140;
    const double C946 = -(((C2623 * C4055) + C4078) * cnst5);
    const double cnst1244 =
        0.5 * ((xAB * C946) - (((C2624 * C4055) + C4077) * cnst5));
    const double cnst1245 = cnst0 * cnst1244;
    gx[41] += cnst1245 - cnst1236;
    gy[38] += cnst1245 - cnst1236;
    const double cnst1247 = 0.5 * (C1000 + (zAB * C946));
    const double cnst1248 = cnst0 * cnst1247;
    const double cnst1249 = C6839 * cnst5;
    const double C1510 = (cnst1249 - ((C3511 * C4055) * cnst5)) - C4150;
    const double cnst1254 = C6840 * cnst5;
    const double C144 =
        ((cnst1254 - ((C3557 * C4055) * cnst5)) - C4151) + (yAB * C1510);
    const double cnst1258 = cnst1006 * C144;
    gz[41] += cnst1248 - cnst1258;
    gy[44] += cnst1248 - cnst1258;
    const double cnst1260 = C2082 * be;
    const double cnst1261 = cnst1260 * cnst5;
    const double C123 =
        ((cnst1261 - ((C3512 * C4055) * cnst5)) - C4149) + (xAB * C1510);
    const double cnst1265 = cnst1006 * C123;
    const double cnst1266 = C6822 * cnst5;
    const double C1426 = (cnst1266 - ((C3330 * C4055) * cnst5)) - C4145;
    const double cnst1271 = C6829 * cnst5;
    const double C60 =
        ((cnst1271 - ((C3331 * C4055) * cnst5)) - C4144) + (xAB * C1426);
    const double cnst1275 = cnst1006 * C60;
    gz[38] += cnst1275 - cnst1265;
    gx[44] += cnst1275 - cnst1265;
    const double C2490 = -((xAB * cnst774) + ((C4665 * C7455) * cnst601));
    const double C7163 = C2490 * p;
    const double cnst1283 = ((C2446 * C4055) + C7163) * cnst5;
    const double C4174 =
        ((C6902 - ((C4192 * C4024) * cnst2)) - C6945) - (C6826 * C6901);
    const double cnst1290 = (C4174 * C4168) * cnst20;
    const double cnst1298 =
        ((cnst931 - ((C1919 * C4024) * cnst2)) - ((C4187 * C6824) * cnst619)) -
        (C6826 * cnst1290);
    const double C1902 = cnst1298 + C6965;
    const double C4685 =
        ((C6914 - ((C4686 * C4024) * cnst2)) - C6951) - (C6826 * C6916);
    const double cnst1307 = (C4685 * C4168) * cnst20;
    const double cnst1315 =
        ((cnst918 - ((C4174 * C4024) * cnst2)) - ((C4681 * C6824) * cnst619)) -
        (C6826 * cnst1307);
    const double C4173 = cnst1315 + C6967;
    const double cnst1317 = (C4173 * C4168) * cnst20;
    const double C1949 = -(((C1902 * C4027) * cnst2) + (C6832 * cnst1317));
    const double C6953 = (C5021 * C6824) * cnst619;
    const double C4944 = ((C6917 - ((C4921 * C4024) * cnst2)) - C6953) -
                         ((C5025 * C6877) * cnst20);
    const double cnst1335 =
        ((cnst956 - ((C4685 * C4024) * cnst2)) - ((C4940 * C6824) * cnst619)) -
        ((C4944 * C6877) * cnst20);
    const double C4731 = cnst1335 + C6974;
    const double cnst1342 =
        ((-(((C4173 * C4031) * cnst2) + ((C4731 * C6884) * cnst20))) * C6883) *
        cnst20;
    const double C1979 = -(((C1902 * C4031) * cnst2) + (C6834 * cnst1317));
    const double C4037 = (-(((C1979 * C4027) * cnst2) + cnst1342)) * p;
    gx[2] += cnst0 *
             ((cnst1283 - (((C1949 * C4055) + C4037) * cnst5)) + (xAB * C709));
    const double cnst1356 = ((C2533 * C4054) + C7163) * cnst5;
    gx[28] += cnst0 *
              ((cnst1356 - (((C1979 * C4054) + C4037) * cnst5)) + (xAB * C780));
    const double cnst1364 = ((C2576 * C4053) + C7163) * cnst5;
    const double C845 = -cnst1364;
    const double cnst1367 = (C2490 * be) * cnst5;
    const double C742 =
        ((cnst1367 - ((C2478 * C4053) * cnst5)) + (C2238 * cnst1)) -
        (C4037 * cnst5);
    gx[9] += cnst0 * ((C742 - C845) + (xAB * C848));
    const double C2804 =
        (((C6885 - ((C2849 * C4027) * cnst2)) - C6935) - (C6832 * cnst697)) +
        C6979;
    const double C5644 =
        ((C6914 - ((C5584 * C4027) * cnst2)) - C6951) - (C6832 * C6925);
    const double cnst1389 = (C5644 * C4168) * cnst20;
    const double cnst1397 =
        ((cnst840 - ((C5193 * C4027) * cnst2)) - ((C5639 * C6824) * cnst619)) -
        (C6832 * cnst1389);
    const double C5208 = cnst1397 + C6981;
    const double C6920 = (C5208 * C4168) * cnst20;
    const double C2805 = -(((C2804 * C4024) * cnst2) + (C6826 * C6920));
    const double C5855 = ((C6917 - ((C5810 * C4027) * cnst2)) - C6953) -
                         ((C5906 * C6883) * cnst20);
    const double cnst1415 =
        ((cnst834 - ((C5644 * C4027) * cnst2)) - ((C5850 * C6824) * cnst619)) -
        ((C5855 * C6883) * cnst20);
    const double C5659 = cnst1415 + C6982;
    const double cnst1422 =
        ((-(((C5208 * C4031) * cnst2) + ((C5659 * C6884) * cnst20))) * C6877) *
        cnst20;
    const double C2880 = -(((C2804 * C4031) * cnst2) + (C6834 * C6920));
    const double C4088 = (-(((C2880 * C4024) * cnst2) + cnst1422)) * p;
    gy[5] += cnst0 *
             ((cnst1283 - (((C2805 * C4055) + C4088) * cnst5)) + (yAB * C1195));
    const double C777 = -cnst1356;
    const double C1237 =
        ((cnst1367 - ((C3188 * C4054) * cnst5)) + (C2760 * cnst1)) -
        (C4088 * cnst5);
    gy[31] += cnst0 * ((C1237 - C777) + (yAB * C1264));
    gy[12] += cnst0 * ((cnst1364 - (((C2880 * C4053) + C4088) * cnst5)) +
                       (yAB * C1330));
    const double C926 =
        ((C2640 * cnst5) - ((C2623 * C4053) * cnst5)) - ((C2624 * p) * cnst5);
    const double C2625 =
        ((3 * (C2623 - cnst354)) * cnst78) -
        (((C2624 * C4024) * cnst2) + ((C5108 * C6877) * cnst20));
    const double C44 =
        (((3 * C4080) - ((C2624 * C4053) * cnst5)) - ((C2625 * p) * cnst5)) +
        (xAB * C926);
    const double cnst1467 = cnst1006 * C44;
    const double C4086 = C2805 * p;
    const double C1010 = -(((C2804 * C4053) + C4086) * cnst5);
    const double C4085 = C2804 * cnst1;
    const double cnst1475 = (C2804 - C6920) * cnst78;
    const double cnst1482 =
        ((-(((C5208 * C4024) * cnst2) + ((C5659 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C4105 =
        ((cnst1475 - (((C2805 * C4024) * cnst2) + cnst1482)) * p) * cnst5;
    const double C1009 = (C4085 - ((C2805 * C4053) * cnst5)) - C4105;
    const double C107 = C1009 + (xAB * C1010);
    const double cnst1486 = cnst1006 * C107;
    gy[36] += cnst1467 - cnst1486;
    gx[39] += cnst1467 - cnst1486;
    gy[3] += cnst0 * ((C1009 - C686) + (yAB * C1177));
    const double cnst1490 = (C2446 * be) * cnst5;
    const double C4142 = C3895 * p;
    const double C6762 = ((C6917 - ((C6688 * C4031) * cnst2)) - C6953) -
                         ((C6784 * C6884) * cnst20);
    const double cnst1514 =
        ((cnst667 - ((C6581 * C4031) * cnst2)) - ((C6756 * C6824) * cnst619)) -
        ((C6762 * C6884) * cnst20);
    const double C6596 = cnst1514 + C6986;
    const double C6135 =
        (((C6923 - ((C6120 * C4031) * cnst2)) - C6958) - (C6834 * cnst1128)) +
        C6985;
    const double C6293 =
        -(((C6135 * C4027) * cnst2) + ((C6596 * C6883) * cnst20));
    const double C3690 =
        (((C6888 - ((C3765 * C4031) * cnst2)) - C6937) - (C6834 * cnst986)) +
        C6983;
    const double C6928 = (C6135 * C4168) * cnst20;
    const double C3735 = -(((C3690 * C4027) * cnst2) + (C6832 * C6928));
    const double C4136 =
        (-(((C3735 * C4024) * cnst2) + ((C6293 * C6877) * cnst20))) * p;
    const double C1726 =
        ((cnst1367 - ((C3895 * C4055) * cnst5)) + (C3422 * cnst1)) -
        (C4136 * cnst5);
    const double C291 =
        (cnst1283 + C1726) +
        (zAB * ((cnst1490 - (C4055 * C4120)) - (C4142 * cnst5)));
    gz[8] += cnst0 * C291;
    const double C4134 = C3690 * cnst1;
    const double C6984 = (C3690 - C6928) * cnst78;
    const double C4152 =
        ((C6984 - (((C3735 * C4027) * cnst2) + ((C6293 * C6883) * cnst20))) *
         p) *
        cnst5;
    const double C1612 = (C4134 - ((C3735 * C4054) * cnst5)) - C4152;
    gz[16] += cnst0 * ((C1612 - C855) + (zAB * C1819));
    const double C3691 = -(((C3690 * C4024) * cnst2) + (C6826 * C6928));
    const double cnst1567 =
        ((-(((C6135 * C4024) * cnst2) + ((C6596 * C6877) * cnst20))) * C6877) *
        cnst20;
    const double C4148 =
        ((C6984 - (((C3691 * C4024) * cnst2) + cnst1567)) * p) * cnst5;
    const double C1573 = (C4134 - ((C3691 * C4053) * cnst5)) - C4148;
    gz[33] += cnst0 * ((C1573 - C767) + (zAB * C1735));
    const double C1114 =
        ((C3058 * cnst5) - ((C2983 * C4055) * cnst5)) - ((C3059 * p) * cnst5);
    const double C184 = C1113 + (xAB * C1114);
    const double cnst1581 = (-cnst1244) - (0.5 * C140);
    gy[20] += cnst1581 + C184;
    gx[23] += C184 + cnst1581;
    const double cnst1593 = ((3 * C6980) - (((C3059 * C4031) * cnst2) +
                                            ((C5484 * C6884) * cnst20))) *
                            p;
    const double C226 =
        (((3 * C4093) - ((C3059 * C4055) * cnst5)) - (cnst1593 * cnst5)) +
        (zAB * C1114);
    const double cnst1597 = (-cnst1247) - (0.5 * C144);
    gy[26] += cnst1597 + C226;
    gz[23] += C226 + cnst1597;
    const double cnst1601 = ((C1915 * C4054) + C7154) * cnst5;
    const double C95 =
        (cnst1601 - (((C3407 * C4054) + C4123) * cnst5)) + (zAB * C1416);
    const double C523 =
        ((C4292 * cnst5) - ((C2099 * C4054) * cnst5)) - ((C2175 * p) * cnst5);
    const double C158 = (C1555 - C523) + (zAB * C1500);
    gz[43] += (cnst1006 * C95) - (cnst1006 * C158);
    const double C4137 = C3735 * p;
    const double C1584 = -(((C3690 * C4054) + C4137) * cnst5);
    const double C200 = C1612 + (yAB * C1584);
    const double cnst1623 = (-(0.5 * C74)) - (0.5 * C137);
    gz[22] += cnst1623 + C200;
    gy[25] += cnst1623 + C200;
    const double C4135 = C3691 * p;
    const double C1574 = -(((C3690 * C4053) + C4135) * cnst5);
    const double C172 = C1573 + (xAB * C1574);
    const double cnst1631 = (-(0.5 * C46)) - (0.5 * C109);
    gz[18] += cnst1631 + C172;
    gx[24] += cnst1631 + C172;
    const double C1583 = -(((C3691 * C4054) + C4136) * cnst5);
    const double C179 = C1583 + (xAB * C1584);
    const double cnst1639 = (-(0.5 * C53)) - (0.5 * C116);
    gz[19] += cnst1639 + C179;
    gx[25] += cnst1639 + C179;
    const double C1603 = -(((C3735 * C4053) + C4136) * cnst5);
    const double C193 = C1603 + (yAB * C1574);
    const double cnst1647 = (-(0.5 * C67)) - (0.5 * C130);
    gz[21] += cnst1647 + C193;
    gy[24] += cnst1647 + C193;
    const double cnst1651 = ((C2099 * C4053) + C7158) * cnst5;
    const double C151 =
        (cnst1651 - (((C3587 * C4053) + C4129) * cnst5)) + (zAB * C1490);
    const double C425 =
        ((C4186 * cnst5) - ((C1915 * C4053) * cnst5)) - ((C1897 * p) * cnst5);
    const double C88 = (C1462 - C425) + (zAB * C1406);
    gz[42] += (cnst1006 * C88) - (cnst1006 * C151);
    const double C4056 = C1902 * cnst1;
    const double C4362 = ((C6912 - ((C4363 * C4024) * cnst2)) - C6950) -
                         ((C4820 * C6877) * cnst20);
    const double cnst1688 =
        ((cnst652 * cnst2) - ((C2269 * C4024) * cnst2)) -
        (((-((xAB * C6912) + ((C4816 * C7455) * cnst601))) * C6824) * cnst619);
    const double C4058 =
        (((cnst1688 - ((C4362 * C6877) * cnst20)) + C6966) * p) * cnst5;
    gx[29] += cnst0 * ((((C4056 - ((C1979 * C4055) * cnst5)) - C4058) - C787) +
                       (xAB * C790));
    const double C527 =
        ((C2132 * cnst5) - ((C2087 * C4054) * cnst5)) - ((C2133 * p) * cnst5);
    const double cnst1702 = (C2087 - C6887) * cnst78;
    const double C2193 = (3 * cnst1702) - (((C2133 * C4027) * cnst2) +
                                           ((C4408 * C6883) * cnst20));
    const double C133 =
        (((3 * C4059) - ((C2133 * C4054) * cnst5)) - ((C2193 * p) * cnst5)) +
        (yAB * C527);
    const double cnst1711 = cnst1006 * C133;
    const double C4030 = C1949 * p;
    const double C440 = -(((C1902 * C4054) + C4030) * cnst5);
    const double C4313 = ((C6910 - ((C4314 * C4024) * cnst2)) - C6949) -
                         ((C4761 * C6877) * cnst20);
    const double cnst1737 =
        ((cnst1260 * cnst2) - ((C2086 * C4024) * cnst2)) -
        (((-((xAB * C6910) + ((C4757 * C7455) * cnst601))) * C6824) * cnst619);
    const double C4057 =
        (((cnst1737 - ((C4313 * C6877) * cnst20)) + cnst1702) * p) * cnst5;
    const double C469 = (C4056 - ((C1949 * C4054) * cnst5)) - C4057;
    const double C70 = C469 + (yAB * C440);
    const double cnst1739 = cnst1006 * C70;
    gx[40] += cnst1739 - cnst1711;
    gy[37] += cnst1739 - cnst1711;
    gx[1] += cnst0 * ((C469 - C696) + (xAB * C699));
    const double cnst1752 = ((C6897 - ((C3028 * C4027) * cnst2)) - C6942) -
                            ((C5413 * C6883) * cnst20);
    const double C4108 = ((cnst1752 + C6980) * p) * cnst5;
    gy[14] += cnst0 * ((((C4085 - ((C2880 * C4055) * cnst5)) - C4108) - C865) +
                       (yAB * C1348));
    const double C1094 = -(((C2983 * C4053) + C4094) * cnst5);
    const double C170 = C1093 + (xAB * C1094);
    const double cnst1761 = (-(0.5 * C44)) - (0.5 * C107);
    gy[18] += cnst1761 + C170;
    gx[21] += C170 + cnst1761;
    gz[34] += cnst0 *
              ((C1583 - C777) + (zAB * (-(((C3467 * C4054) + C4142) * cnst5))));
    gz[15] += cnst0 *
              ((C1603 - C845) + (zAB * (-(((C3660 * C4053) + C4142) * cnst5))));
    const double cnst1775 = ((C2099 * C4055) + C7159) * cnst5;
    const double C534 = -cnst1775;
    const double C165 =
        ((((cnst866 - ((C3587 * C4055) * cnst5)) + C4126) - C4152) - C534) +
        (zAB * C1510);
    const double cnst1785 = ((C1915 * C4055) + C7157) * cnst5;
    const double cnst1786 = cnst1222 * cnst5;
    const double C102 =
        (cnst1785 +
         (((cnst1786 - ((C3407 * C4055) * cnst5)) + C4121) - C4148)) +
        (zAB * C1426);
    gz[44] += (cnst1006 * C102) - (cnst1006 * C165);
    const double cnst1799 = (C1991 * be) * cnst5;
    const double cnst1812 = ((C6908 - ((C4173 * C4024) * cnst2)) - C6948) -
                            ((C4731 * C6877) * cnst20);
    const double C4208 = cnst1812 + ((C4174 - cnst1307) * cnst2);
    const double C1901 =
        (((C6874 - ((C1902 * C4024) * cnst2)) - C6931) - (C6826 * cnst1317)) +
        ((C1919 - cnst1290) * cnst2);
    const double C4029 =
        (-(((C1901 * C4027) * cnst2) + ((C4208 * C6883) * cnst20))) * p;
    const double cnst1827 =
        (((cnst1799 - ((C1949 * C4053) * cnst5)) + C4035) - (C4029 * cnst5)) -
        C686;
    const double C231 =
        cnst1827 +
        (xAB * (((cnst1490 - (C4053 * C4035)) + C4068) - (C4030 * cnst5)));
    gx[0] += cnst0 * C231;
    const double C4034 = C1979 * p;
    const double C4033 =
        (-(((C1901 * C4031) * cnst2) + ((C4208 * C6884) * cnst20))) * p;
    const double cnst1843 =
        (((cnst1786 - ((C1979 * C4053) * cnst5)) + C4038) - (C4033 * cnst5)) -
        C767;
    const double C294 =
        cnst1843 +
        (xAB * (((cnst615 - (C4053 * C4038)) + C4070) - (C4034 * cnst5)));
    gx[27] += cnst0 * C294;
    const double cnst1861 = ((C6910 - ((C5208 * C4027) * cnst2)) - C6949) -
                            ((C5659 * C6883) * cnst20);
    const double C5299 = cnst1861 + ((C5193 - cnst1389) * cnst2);
    const double C2850 =
        (((C6891 - ((C2804 * C4027) * cnst2)) - C6939) - (C6832 * C6920)) +
        ((C2849 - cnst697) * cnst2);
    const double C4087 =
        (-(((C2850 * C4024) * cnst2) + ((C5299 * C6877) * cnst20))) * p;
    const double cnst1876 =
        (((cnst1261 - ((C2805 * C4054) * cnst5)) + C4079) - (C4087 * cnst5)) -
        C696;
    const double C261 =
        cnst1876 +
        (yAB * (((cnst1490 - (C4054 * C4079)) + C4100) - (C4086 * cnst5)));
    gy[4] += cnst0 * C261;
    const double C4089 = C2880 * p;
    const double C4090 =
        (-(((C2850 * C4031) * cnst2) + ((C5299 * C6884) * cnst20))) * p;
    const double cnst1892 =
        (((cnst866 - ((C2880 * C4054) * cnst5)) + C4091) - (C4090 * cnst5)) -
        C855;
    const double C387 =
        cnst1892 +
        (yAB * (((cnst800 - (C4054 * C4091)) + C4102) - (C4089 * cnst5)));
    gy[13] += cnst0 * C387;
    const double cnst1910 = ((C6912 - ((C6135 * C4031) * cnst2)) - C6950) -
                            ((C6596 * C6884) * cnst20);
    const double C6364 = cnst1910 + ((C6120 - cnst1128) * cnst2);
    const double C3766 =
        (((C6895 - ((C3690 * C4031) * cnst2)) - C6941) - (C6834 * C6928)) +
        ((C3765 - cnst986) * cnst2);
    const double C4138 =
        (-(((C3766 * C4024) * cnst2) + ((C6364 * C6877) * cnst20))) * p;
    const double C1593 =
        ((cnst653 - ((C3691 * C4055) * cnst5)) + C4124) - (C4138 * cnst5);
    const double C354 =
        (C1593 - C787) +
        (zAB * (((cnst615 - (C4055 * C4124)) + C4141) - (C4135 * cnst5)));
    gz[35] += cnst0 * C354;
    const double C4139 =
        (-(((C3766 * C4027) * cnst2) + ((C6364 * C6883) * cnst20))) * p;
    const double cnst1941 =
        (((cnst805 - ((C3735 * C4055) * cnst5)) + C4132) - (C4139 * cnst5)) -
        C865;
    const double C417 =
        cnst1941 +
        (zAB * (((cnst800 - (C4055 * C4132)) + C4140) - (C4137 * cnst5)));
    gz[17] += cnst0 * C417;
    const double cnst1943 = C6841 * cnst5;
    const double C1594 =
        ((cnst1943 - ((C3690 * C4055) * cnst5)) + (C3765 * cnst5)) -
        ((C3766 * p) * cnst5);
    const double C186 = C1593 + (xAB * C1594);
    const double cnst1954 = (-(0.5 * C60)) - (0.5 * C123);
    gz[20] += cnst1954 + C186;
    gx[26] += cnst1954 + C186;
    const double cnst1958 = ((C2282 * C4054) + C7161) * cnst5;
    gz[25] +=
        ((-(0.5 * C95)) - (0.5 * C158)) +
        ((cnst1958 - (((C3766 * C4054) + C4139) * cnst5)) + (zAB * C1584));
    const double C112 = (C526 - C523) + (xAB * C527);
    const double C49 =
        (cnst1601 - (((C1901 * C4054) + C4029) * cnst5)) + (xAB * C440);
    gx[37] += (cnst1006 * C49) - (cnst1006 * C112);
    const double C119 = (C537 - C534) + (xAB * C538);
    const double C56 = (cnst1785 - (((C1901 * C4055) + C4033) * cnst5)) +
                       (xAB * (-(((C1902 * C4055) + C4034) * cnst5)));
    gx[38] += (cnst1006 * C56) - (cnst1006 * C119);
    const double C65 = (C955 - C425) + (yAB * C926);
    const double C128 =
        (cnst1651 - (((C2850 * C4053) + C4087) * cnst5)) + (yAB * C1010);
    gy[39] += (cnst1006 * C65) - (cnst1006 * C128);
    const double C79 =
        (cnst1785 - (((C2670 * C4055) + C4082) * cnst5)) + (yAB * C946);
    const double C142 = (cnst1775 - (((C2850 * C4055) + C4090) * cnst5)) +
                        (yAB * (-(((C2804 * C4055) + C4089) * cnst5)));
    gy[41] += (cnst1006 * C79) - (cnst1006 * C142);
    const double cnst2015 = ((C2282 * C4053) + C7160) * cnst5;
    gz[24] +=
        ((-(0.5 * C88)) - (0.5 * C151)) +
        ((cnst2015 - (((C3766 * C4053) + C4138) * cnst5)) + (zAB * C1574));
    const double C614 = -(((C2270 * C4054) + C4049) * cnst5);
    const double C196 = C643 + (yAB * C614);
    const double cnst2031 = (-(0.5 * C70)) - (0.5 * C133);
    gx[22] += cnst2031 + C196;
    gy[19] += C196 + cnst2031;
    const double C599 = -cnst2015;
    gy[21] +=
        ((-(0.5 * C65)) - (0.5 * C128)) + ((C1123 - C599) + (yAB * C1094));
    const double C621 =
        ((C4341 * cnst5) - ((C2282 * C4055) * cnst5)) - ((C2402 * p) * cnst5);
    gy[23] +=
        ((-(0.5 * C79)) - (0.5 * C142)) + ((C1141 - C621) + (yAB * C1114));
    const double cnst2068 = ((C6899 - ((C3766 * C4031) * cnst2)) - C6943) -
                            ((C6364 * C6884) * cnst20);
    const double C1648 =
        (((C6843 * cnst5) - ((C3766 * C4055) * cnst5)) + (3 * C4134)) -
        (((cnst2068 + (3 * C6984)) * p) * cnst5);
    gz[26] +=
        ((-(0.5 * C102)) - (0.5 * C165)) + ((C1648 - C621) + (zAB * C1594));
    const double C105 =
        (cnst1651 +
         (((cnst1261 - ((C2086 * C4053) * cnst5)) + C4059) - C4057)) +
        (xAB * ((cnst1249 - ((C2087 * C4053) * cnst5)) - C4060));
    const double C429 =
        ((cnst1266 - ((C1902 * C4053) * cnst5)) + (C1919 * cnst5)) -
        ((C1901 * p) * cnst5);
    const double cnst2104 = ((C6879 - ((C1901 * C4024) * cnst2)) - C6933) -
                            ((C4208 * C6877) * cnst20);
    const double C428 =
        ((cnst1271 - ((C1901 * C4053) * cnst5)) + (3 * C4056)) -
        (((cnst2104 + ((3 * (C1902 - cnst1317)) * cnst78)) * p) * cnst5);
    const double C40 = (C428 - C425) + (xAB * C429);
    gx[36] += (cnst1006 * C40) - (cnst1006 * C105);
    const double C610 = -cnst1958;
    gx[19] += ((-(0.5 * C49)) - (0.5 * C112)) + ((C613 - C610) + (xAB * C614));
    const double cnst2121 =
        xAB *
        (((C2345 * cnst5) - ((C2270 * C4055) * cnst5)) - ((C2346 * p) * cnst5));
    gx[20] += ((-(0.5 * C56)) - (0.5 * C119)) + ((C624 - C621) + cnst2121);
    const double C72 =
        (cnst1601 +
         (((cnst1799 - ((C2670 * C4054) * cnst5)) + C4080) - C4105)) +
        (yAB * ((cnst1266 - ((C2623 * C4054) * cnst5)) - C4104));
    const double C1020 =
        ((cnst1249 - ((C2804 * C4054) * cnst5)) + (C2849 * cnst5)) -
        ((C2850 * p) * cnst5);
    const double cnst2157 = ((C6893 - ((C2850 * C4027) * cnst2)) - C6940) -
                            ((C5299 * C6883) * cnst20);
    const double C1048 =
        ((cnst1254 - ((C2850 * C4054) * cnst5)) + (3 * C4085)) -
        (((cnst2157 + (3 * cnst1475)) * p) * cnst5);
    const double C135 = (C1048 - C523) + (yAB * C1020);
    gy[40] += (cnst1006 * C72) - (cnst1006 * C135);
    const double C198 =
        ((((cnst805 - ((C3028 * C4054) * cnst5)) + C4093) - C4108) - C610) +
        (yAB * ((cnst1943 - ((C2983 * C4054) * cnst5)) - C4110));
    gy[22] += ((-(0.5 * C72)) - (0.5 * C135)) + C198;
    const double C168 =
        ((((cnst653 - ((C2269 * C4053) * cnst5)) + C4064) - C4058) - C599) +
        (xAB * ((cnst1943 - ((C2270 * C4053) * cnst5)) - C4065));
    gx[18] += ((-(0.5 * C40)) - (0.5 * C105)) + C168;
}
