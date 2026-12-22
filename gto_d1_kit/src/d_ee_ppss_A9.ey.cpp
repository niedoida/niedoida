/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1010_1(const double ae,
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
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C3611 = p * q;
    const double C3612 = p + q;
    const double cnst1 = 1 / (C3611 * (std::sqrt(C3612)));
    const double C4207 = std::pow(Pi, 2.5);
    const double C4225 = 4 * C4207;
    const double cnst2 = 1 / p;
    const double zAB = zA - zB;
    const double C4201 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C4202 = ae * be;
    const double xAB = xA - xB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C4202 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C4239 = kcd * (kab * C4202);
    const double C4254 = C4201 * C4239;
    const double C4206 = C3612 * p;
    const double cnst19 = 1 / C4206;
    const double C4218 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C4204 = bs[1];
    const double C4224 = kcd * (kab * C3611);
    const double C4255 = (C4204 * C4224) * ae;
    const double cnst30 =
        ((((zAB * C4254) * cnst2) + ((C4218 * C4255) * cnst19)) * C4225) *
        cnst1;
    const double C3452 = -cnst30;
    const double C3600 = C3452 * cnst0;
    const double C3575 = be * xAB;
    const double C3585 = C3575 + (de * xCD);
    const double C3580 = be * zAB;
    const double C4203 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst43 =
        ((((xAB * C4254) * cnst2) + ((C4203 * C4255) * cnst19)) * C4225) *
        cnst1;
    const double C3182 = -cnst43;
    const double C4214 = 2 * p;
    const double cnst46 = 1 / (p * C4206);
    const double C4211 = ae * C3611;
    const double cnst47 = 2 * ((C4207 * kab) * kcd);
    const double C3627 = (cnst47 * C4204) * cnst1;
    const double cnst51 = 1 / C3612;
    const double C4337 = C4203 * q;
    const double C4219 = bs[2];
    const double C3769 = (cnst47 * C4219) * cnst1;
    const double cnst57 =
        ((-(((C3627 * C3575) * cnst2) + ((C3769 * C4337) * cnst51))) * C4211) *
        cnst46;
    const double C4231 = C4214 * cnst57;
    const double C3453 = -(((C3182 * C3580) * cnst2) + (C4218 * C4231));
    const double cnst62 = C3600 - ((C3453 * C3585) * cnst4);
    const double cnst63 = 1 / C4214;
    const double C4339 = C4218 * q;
    const double C4247 =
        ((-(((C3627 * C3580) * cnst2) + ((C3769 * C4339) * cnst51))) * C4211) *
        cnst46;
    const double C4238 = C4214 * C4247;
    const double C4262 = (C3452 - C4238) * cnst63;
    const double C4230 = C4203 * C3611;
    const double C4235 = C4218 * C3611;
    const double C4259 = C4219 * C4239;
    const double C4260 = ((bs[3]) * C4224) * ae;
    const double cnst75 =
        ((((xAB * C4259) * cnst2) + ((C4203 * C4260) * cnst19)) * C4225) *
        cnst1;
    const double C3773 = -cnst75;
    const double C4257 = C4204 * C4239;
    const double C4258 = (C4219 * C4224) * ae;
    const double cnst84 =
        ((((xAB * C4257) * cnst2) + ((C4203 * C4258) * cnst19)) * C4225) *
        cnst1;
    const double C3631 = -cnst84;
    const double C4041 =
        -(((C3631 * C3580) * cnst2) + ((C3773 * C4235) * cnst19));
    const double C3454 =
        C4262 - (((C3453 * C3575) * cnst2) + ((C4041 * C4230) * cnst19));
    const double cnst94 = (C3454 * p) * cnst4;
    gz[0] += cnst62 - cnst94;
    gx[6] += cnst62 - cnst94;
    const double C3584 = C3182 * cnst0;
    const double C3587 = C3580 + (de * zCD);
    const double cnst97 = C3584 - ((C3453 * C3587) * cnst4);
    const double C4256 = (C3182 - C4231) * cnst63;
    const double C3303 =
        C4256 - (((C3453 * C3580) * cnst2) + ((C4041 * C4235) * cnst19));
    const double cnst104 = (C3303 * p) * cnst4;
    gx[8] += cnst97 - cnst104;
    gz[2] += cnst97 - cnst104;
    const double C4216 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double cnst117 =
        ((((yAB * C4254) * cnst2) + ((C4216 * C4255) * cnst19)) * C4225) *
        cnst1;
    const double C3318 = -cnst117;
    const double C3592 = C3318 * cnst0;
    const double C3577 = be * yAB;
    const double C3319 = -(((C3182 * C3577) * cnst2) + (C4216 * C4231));
    const double cnst124 = C3592 - ((C3319 * C3585) * cnst4);
    const double C4338 = C4216 * q;
    const double C4245 =
        ((-(((C3627 * C3577) * cnst2) + ((C3769 * C4338) * cnst51))) * C4211) *
        cnst46;
    const double C4237 = C4214 * C4245;
    const double C4261 = (C3318 - C4237) * cnst63;
    const double C4234 = C4216 * C3611;
    const double C3846 =
        -(((C3631 * C3577) * cnst2) + ((C3773 * C4234) * cnst19));
    const double C3320 =
        C4261 - (((C3319 * C3575) * cnst2) + ((C3846 * C4230) * cnst19));
    const double cnst141 = (C3320 * p) * cnst4;
    gy[0] += cnst124 - cnst141;
    gx[3] += cnst124 - cnst141;
    const double C3586 = C3577 + (de * yCD);
    const double cnst144 = C3584 - ((C3319 * C3586) * cnst4);
    const double C3244 =
        C4256 - (((C3319 * C3577) * cnst2) + ((C3846 * C4234) * cnst19));
    const double cnst151 = (C3244 * p) * cnst4;
    gx[4] += cnst144 - cnst151;
    gy[1] += cnst144 - cnst151;
    const double C3499 = -(((C3318 * C3580) * cnst2) + (C4218 * C4237));
    const double cnst158 = C3600 - ((C3499 * C3586) * cnst4);
    const double cnst165 =
        ((((yAB * C4259) * cnst2) + ((C4216 * C4260) * cnst19)) * C4225) *
        cnst1;
    const double C3968 = -cnst165;
    const double cnst174 =
        ((((yAB * C4257) * cnst2) + ((C4216 * C4258) * cnst19)) * C4225) *
        cnst1;
    const double C3831 = -cnst174;
    const double C4056 =
        -(((C3831 * C3580) * cnst2) + ((C3968 * C4235) * cnst19));
    const double C3513 =
        C4262 - (((C3499 * C3577) * cnst2) + ((C4056 * C4234) * cnst19));
    const double cnst184 = (C3513 * p) * cnst4;
    gz[4] += cnst158 - cnst184;
    gy[7] += cnst158 - cnst184;
    const double cnst187 = C3592 - ((C3499 * C3587) * cnst4);
    const double C3437 =
        C4261 - (((C3499 * C3580) * cnst2) + ((C4056 * C4235) * cnst19));
    const double cnst194 = (C3437 * p) * cnst4;
    gy[8] += cnst187 - cnst194;
    gz[5] += cnst187 - cnst194;
    const double C3601 =
        (-(((C3453 * C3577) * cnst2) + ((C4041 * C4234) * cnst19))) * p;
    const double C1656 = -(((C3319 * C3587) + C3601) * cnst4);
    gx[5] += C1656;
    gy[2] += C1656;
    const double C1505 = -(((C3453 * C3586) + C3601) * cnst4);
    gx[7] += C1505;
    gz[1] += C1505;
    const double C1957 = -(((C3499 * C3585) + C3601) * cnst4);
    gy[6] += C1957;
    gz[3] += C1957;
    const double C4242 = (C3627 * C4211) * cnst46;
    const double C4227 = (ae * cnst2) - 1;
    const double C3626 = (cnst47 * C4201) * cnst1;
    const double C4241 = C4227 * C3626;
    const double C3183 =
        ((C4241 - ((C3182 * C3575) * cnst2)) - C4242) - (C4203 * C4231);
    const double cnst220 =
        ((C3626 * C3580) * cnst2) + ((C3627 * C4339) * cnst51);
    gx[2] += -(((C3183 * C3587) + ((cnst220 + C3454) * p)) * cnst4);
    const double C3543 =
        ((C4241 - ((C3452 * C3580) * cnst2)) - C4242) - (C4218 * C4238);
    const double cnst233 =
        ((C3626 * C3575) * cnst2) + ((C3627 * C4337) * cnst51);
    gz[6] += -(((C3543 * C3585) + ((cnst233 + C3303) * p)) * cnst4);
    const double cnst241 =
        ((C3626 * C3577) * cnst2) + ((C3627 * C4338) * cnst51);
    gx[1] += -(((C3183 * C3586) + ((cnst241 + C3320) * p)) * cnst4);
    const double C3365 =
        ((C4241 - ((C3318 * C3577) * cnst2)) - C4242) - (C4216 * C4237);
    gy[3] += -(((C3365 * C3585) + ((cnst233 + C3244) * p)) * cnst4);
    gy[5] += -(((C3365 * C3587) + ((cnst220 + C3513) * p)) * cnst4);
    gz[7] += -(((C3543 * C3586) + ((cnst241 + C3437) * p)) * cnst4);
    const double C3178 = -cnst233;
    const double C4250 = (C3769 * C4211) * cnst46;
    const double C4249 = C4227 * C3627;
    const double C3648 = ((C4249 - ((C3631 * C3575) * cnst2)) - C4250) -
                         ((C3773 * C4230) * cnst19);
    const double cnst276 =
        (((C4227 * C3178) - ((C3183 * C3575) * cnst2)) - cnst57) -
        ((C3648 * C4230) * cnst19);
    gx[0] += (C3584 - (((C3178 * be) + (C3183 * C3585)) * cnst4)) -
             (((cnst276 + C4256) * p) * cnst4);
    const double C3226 = -cnst241;
    const double C3861 = ((C4249 - ((C3831 * C3577) * cnst2)) - C4250) -
                         ((C3968 * C4234) * cnst19);
    const double cnst296 =
        (((C4227 * C3226) - ((C3365 * C3577) * cnst2)) - C4245) -
        ((C3861 * C4234) * cnst19);
    gy[4] += (C3592 - (((C3226 * be) + (C3365 * C3586)) * cnst4)) -
             (((cnst296 + C4261) * p) * cnst4);
    const double C3271 = -cnst220;
    const double cnst310 =
        ((((zAB * C4259) * cnst2) + ((C4218 * C4260) * cnst19)) * C4225) *
        cnst1;
    const double cnst319 =
        ((((zAB * C4257) * cnst2) + ((C4218 * C4258) * cnst19)) * C4225) *
        cnst1;
    const double C4071 = ((C4249 - (((-cnst319) * C3580) * cnst2)) - C4250) -
                         (((-cnst310) * C4235) * cnst19);
    const double cnst330 =
        (((C4227 * C3271) - ((C3543 * C3580) * cnst2)) - C4247) -
        ((C4071 * C4235) * cnst19);
    gz[8] += (C3600 - (((C3271 * be) + (C3543 * C3587)) * cnst4)) -
             (((cnst330 + C4262) * p) * cnst4);
}
