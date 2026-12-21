/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2100_3(const double ae,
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
    const double p = ae + be;
    const double cnst1 = 1 / p;
    const double xAB = xA - xB;
    const double C10148 = be * xAB;
    const double q = ce + de;
    const double cnst5 = 1 / q;
    const double C10153 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst5);
    const double C8873 = p + q;
    const double cnst9 = 1 / (C8873 * p);
    const double C8872 = p * q;
    const double cnst10 = 1 / (C8872 * (std::sqrt(C8873)));
    const double C10162 = std::pow(Pi, 2.5);
    const double C10185 = 4 * C10162;
    const double yCD = yC - yD;
    const double C10157 = bs[1];
    const double C10161 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C10161 * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double yAB = yA - yB;
    const double cnst23 =
        -(((ae * be) * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst23);
    const double C10203 = kcd * (kab * C10161);
    const double C10215 = C10157 * C10203;
    const double cnst26 = 1 / (q * C8873);
    const double C10164 = bs[2];
    const double C10146 = C8872 * ce;
    const double C10202 = kcd * (kab * C10146);
    const double C10214 = C10164 * C10202;
    const double C9327 =
        ((((C10153 * C10214) * cnst26) - ((yCD * C10215) * cnst5)) * C10185) *
        cnst10;
    const double C10188 = (C9327 * C8872) * cnst9;
    const double cnst32 = 1 / (C8873 * C8872);
    const double cnst33 = 2 * ((C10162 * kab) * kcd);
    const double C9116 = (cnst33 * C10157) * cnst10;
    const double C10200 = (C9116 * C10146) * cnst32;
    const double C10152 = be * yAB;
    const double C10213 = (bs[0]) * C10203;
    const double C10212 = C10157 * C10202;
    const double C9326 =
        ((((C10153 * C10212) * cnst26) - ((yCD * C10213) * cnst5)) * C10185) *
        cnst10;
    const double C9381 =
        (C10200 - ((C9326 * C10152) * cnst1)) - (C10153 * C10188);
    const double C10149 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst5);
    const double C10217 = C10164 * C10203;
    const double C10165 = bs[3];
    const double C10216 = C10165 * C10202;
    const double C9543 =
        ((((C10153 * C10216) * cnst26) - ((yCD * C10217) * cnst5)) * C10185) *
        cnst10;
    const double C10189 = (C9543 * C8872) * cnst9;
    const double C9130 = (cnst33 * C10164) * cnst10;
    const double C10201 = (C9130 * C10146) * cnst32;
    const double C9382 =
        (C10201 - ((C9327 * C10152) * cnst1)) - (C10153 * C10189);
    const double cnst64 = (C9382 * C8872) * cnst9;
    const double C8641 = -(((C9381 * C10148) * cnst1) + (C10149 * cnst64));
    const double C10172 = C10149 * C8872;
    const double C10174 = C10153 * C8872;
    const double C10155 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst5);
    const double C10175 = C10155 * C8872;
    const double C10219 = C10165 * C10203;
    const double C10218 = (bs[4]) * C10202;
    const double C9687 =
        ((((C10153 * C10218) * cnst26) - ((yCD * C10219) * cnst5)) * C10185) *
        cnst10;
    const double C10154 = be * zAB;
    const double C9626 =
        -(((C9543 * C10154) * cnst1) + ((C9687 * C10175) * cnst9));
    const double cnst89 = 1 / C8873;
    const double C10328 = C10155 * q;
    const double C9251 = (cnst33 * C10165) * cnst10;
    const double C9662 =
        -(((C9130 * C10154) * cnst1) + ((C9251 * C10328) * cnst89));
    const double C10207 = (C9662 * C10146) * cnst32;
    const double C9437 = -(((C9327 * C10154) * cnst1) + (C10155 * C10189));
    const double cnst101 =
        ((C10207 - ((C9437 * C10152) * cnst1)) - ((C9626 * C10174) * cnst9)) *
        C10172;
    const double cnst104 = (C9437 * C8872) * cnst9;
    const double C10325 = (C9130 * q) * cnst89;
    const double C9073 = -(((C9116 * C10154) * cnst1) + (C10155 * C10325));
    const double C10198 = (C9073 * C10146) * cnst32;
    const double C9436 = -(((C9326 * C10154) * cnst1) + (C10155 * C10188));
    const double C8686 =
        (C10198 - ((C9436 * C10152) * cnst1)) - (C10153 * cnst104);
    const double C8656 = -(((C8686 * C10148) * cnst1) + (cnst101 * cnst9));
    gy[2] += cnst0 * (C8656 + (zAB * C8641));
    const double C8664 = -(((C9436 * C10148) * cnst1) + (C10149 * cnst104));
    gy[10] += cnst0 * (C8656 + (yAB * C8664));
    gy[3] += cnst0 * (C8656 + (xAB * C8686));
    const double C9751 =
        ((((C10155 * C10212) * cnst26) - ((zCD * C10213) * cnst5)) * C10185) *
        cnst10;
    const double C9752 =
        ((((C10155 * C10214) * cnst26) - ((zCD * C10215) * cnst5)) * C10185) *
        cnst10;
    const double C10191 = (C9752 * C8872) * cnst9;
    const double C9806 = -(((C9751 * C10152) * cnst1) + (C10153 * C10191));
    const double C9968 =
        ((((C10155 * C10216) * cnst26) - ((zCD * C10217) * cnst5)) * C10185) *
        cnst10;
    const double C10192 = (C9968 * C8872) * cnst9;
    const double C9807 = -(((C9752 * C10152) * cnst1) + (C10153 * C10192));
    const double cnst155 = (C9807 * C8872) * cnst9;
    const double C8783 = -(((C9806 * C10148) * cnst1) + (C10149 * cnst155));
    const double C10110 =
        ((((C10155 * C10218) * cnst26) - ((zCD * C10219) * cnst5)) * C10185) *
        cnst10;
    const double C10204 = (C9251 * C10146) * cnst32;
    const double C10050 =
        (C10204 - ((C9968 * C10154) * cnst1)) - ((C10110 * C10175) * cnst9);
    const double C9862 =
        (C10201 - ((C9752 * C10154) * cnst1)) - (C10155 * C10192);
    const double cnst179 =
        (-(((C9862 * C10152) * cnst1) + ((C10050 * C10174) * cnst9))) * C10172;
    const double C9861 =
        (C10200 - ((C9751 * C10154) * cnst1)) - (C10155 * C10191);
    const double cnst188 = (C9862 * C8872) * cnst9;
    const double C8828 = -(((C9861 * C10152) * cnst1) + (C10153 * cnst188));
    const double C8798 = -(((C8828 * C10148) * cnst1) + (cnst179 * cnst9));
    gz[2] += cnst0 * (C8798 + (zAB * C8783));
    const double C8806 = -(((C9861 * C10148) * cnst1) + (C10149 * cnst188));
    gz[10] += cnst0 * (C8798 + (yAB * C8806));
    gz[3] += cnst0 * (C8798 + (xAB * C8828));
    const double C8895 =
        ((((C10149 * C10214) * cnst26) - ((xCD * C10215) * cnst5)) * C10185) *
        cnst10;
    const double C9105 =
        ((((C10149 * C10216) * cnst26) - ((xCD * C10217) * cnst5)) * C10185) *
        cnst10;
    const double C10180 = (C9105 * C8872) * cnst9;
    const double C8951 = -(((C8895 * C10152) * cnst1) + (C10153 * C10180));
    const double cnst217 = (C8951 * C8872) * cnst9;
    const double C9044 = -(((C9116 * C10152) * cnst1) + (C10153 * C10325));
    const double C10197 = (C9044 * C10146) * cnst32;
    const double C8894 =
        ((((C10149 * C10212) * cnst26) - ((xCD * C10213) * cnst5)) * C10185) *
        cnst10;
    const double C10173 = (C8895 * C8872) * cnst9;
    const double C8950 = -(((C8894 * C10152) * cnst1) + (C10153 * C10173));
    const double C8499 =
        (C10197 - ((C8950 * C10148) * cnst1)) - (C10149 * cnst217);
    const double cnst237 = 1 / (2 * p);
    const double C10211 = (C8895 - C10180) * cnst237;
    const double C9255 =
        ((((C10149 * C10218) * cnst26) - ((xCD * C10219) * cnst5)) * C10185) *
        cnst10;
    const double cnst249 =
        ((C10204 - ((C9105 * C10148) * cnst1)) - ((C9255 * C10172) * cnst9)) *
        C10172;
    const double C10326 = C10149 * q;
    const double C9100 =
        -(((C9130 * C10148) * cnst1) + ((C9251 * C10326) * cnst89));
    const double C8879 =
        (C10201 - ((C8895 * C10148) * cnst1)) - (C10149 * C10180);
    const double cnst265 =
        (((C9100 * C10146) * cnst32) - ((C8879 * C10148) * cnst1)) -
        (cnst249 * cnst9);
    const double C8877 = cnst265 + C10211;
    const double C10210 = (C8894 - C10173) * cnst237;
    const double cnst269 = (C8879 * C8872) * cnst9;
    const double C8890 = -(((C9116 * C10148) * cnst1) + (C10149 * C10325));
    const double C8878 =
        (C10200 - ((C8894 * C10148) * cnst1)) - (C10149 * C10173);
    const double cnst284 =
        (((C8890 * C10146) * cnst32) - ((C8878 * C10148) * cnst1)) -
        (C10149 * cnst269);
    const double C8425 = cnst284 + C10210;
    const double C8433 =
        -(((C8425 * C10152) * cnst1) + ((C8877 * C10174) * cnst9));
    gx[0] += cnst0 * (C8433 + (xAB * C8499));
    const double C9007 = -(((C8895 * C10154) * cnst1) + (C10155 * C10180));
    const double cnst293 = (C9007 * C8872) * cnst9;
    const double C9006 = -(((C8894 * C10154) * cnst1) + (C10155 * C10173));
    const double C8522 =
        (C10198 - ((C9006 * C10148) * cnst1)) - (C10149 * cnst293);
    const double C8441 =
        -(((C8425 * C10154) * cnst1) + ((C8877 * C10175) * cnst9));
    gx[9] += cnst0 * (C8441 + (xAB * C8522));
    const double C10221 = (C9327 - C10189) * cnst237;
    const double cnst314 =
        ((C10204 - ((C9543 * C10152) * cnst1)) - ((C9687 * C10174) * cnst9)) *
        C10174;
    const double C10327 = C10153 * q;
    const double C9581 =
        -(((C9130 * C10152) * cnst1) + ((C9251 * C10327) * cnst89));
    const double cnst326 =
        (((C9581 * C10146) * cnst32) - ((C9382 * C10152) * cnst1)) -
        (cnst314 * cnst9);
    const double C9367 = cnst326 + C10221;
    const double C10220 = (C9326 - C10188) * cnst237;
    const double C8592 =
        ((C10197 - ((C9381 * C10152) * cnst1)) - (C10153 * cnst64)) + C10220;
    const double C8591 =
        -(((C8592 * C10148) * cnst1) + ((C9367 * C10172) * cnst9));
    gy[1] += cnst0 * (C8591 + (yAB * C8641));
    const double C8608 =
        -(((C8592 * C10154) * cnst1) + ((C9367 * C10175) * cnst9));
    gy[4] += cnst0 * (C8608 + (yAB * C8686));
    const double C10223 = (C9752 - C10192) * cnst237;
    const double C9847 =
        ((C10207 - ((C9862 * C10154) * cnst1)) - ((C10050 * C10175) * cnst9)) +
        C10223;
    const double C10222 = (C9751 - C10191) * cnst237;
    const double C8759 =
        ((C10198 - ((C9861 * C10154) * cnst1)) - (C10155 * cnst188)) + C10222;
    const double C8758 =
        -(((C8759 * C10148) * cnst1) + ((C9847 * C10172) * cnst9));
    gz[11] += cnst0 * (C8758 + (zAB * C8806));
    const double C8767 =
        -(((C8759 * C10152) * cnst1) + ((C9847 * C10174) * cnst9));
    gz[5] += cnst0 * (C8767 + (zAB * C8828));
    const double C9201 =
        -(((C9105 * C10154) * cnst1) + ((C9255 * C10175) * cnst9));
    const double C8992 =
        C10211 - (((C9007 * C10154) * cnst1) + ((C9201 * C10175) * cnst9));
    const double C10333 = (C9116 - C10325) * cnst237;
    const double C10177 =
        (C10333 - (((C9073 * C10154) * cnst1) + ((C9662 * C10328) * cnst89))) *
        C10146;
    const double C10196 = C10177 * cnst32;
    const double C8475 =
        C10210 - (((C9006 * C10154) * cnst1) + (C10155 * cnst293));
    const double C8474 =
        (C10196 - ((C8475 * C10148) * cnst1)) - ((C8992 * C10172) * cnst9);
    gx[11] += cnst0 * (C8474 + (zAB * C8522));
    const double C8544 = -(((C9006 * C10152) * cnst1) + (C10153 * cnst293));
    const double C8483 =
        -(((C8475 * C10152) * cnst1) + ((C8992 * C10174) * cnst9));
    gx[5] += cnst0 * (C8483 + (zAB * C8544));
    const double cnst407 =
        (-(((C9007 * C10152) * cnst1) + ((C9201 * C10174) * cnst9))) * C10172;
    const double cnst414 =
        (-(((C9073 * C10152) * cnst1) + ((C9662 * C10327) * cnst89))) * C10146;
    const double C8514 =
        ((cnst414 * cnst32) - ((C8544 * C10148) * cnst1)) - (cnst407 * cnst9);
    gx[2] += cnst0 * (C8514 + (zAB * C8499));
    gx[10] += cnst0 * (C8514 + (yAB * C8522));
    gx[3] += cnst0 * (C8514 + (xAB * C8544));
    const double cnst427 =
        (-(((C9105 * C10152) * cnst1) + ((C9255 * C10174) * cnst9))) * C10174;
    const double C8936 =
        C10211 - (((C8951 * C10152) * cnst1) + (cnst427 * cnst9));
    const double C10176 =
        (C10333 - (((C9044 * C10152) * cnst1) + ((C9581 * C10327) * cnst89))) *
        C10146;
    const double C10195 = C10176 * cnst32;
    const double C8450 =
        C10210 - (((C8950 * C10152) * cnst1) + (C10153 * cnst217));
    const double C8449 =
        (C10195 - ((C8450 * C10148) * cnst1)) - ((C8936 * C10172) * cnst9);
    gx[1] += cnst0 * (C8449 + (yAB * C8499));
    const double C8466 =
        -(((C8450 * C10154) * cnst1) + ((C8936 * C10175) * cnst9));
    gx[4] += cnst0 * (C8466 + (yAB * C8544));
    const double C9422 =
        C10221 - (((C9437 * C10154) * cnst1) + ((C9626 * C10175) * cnst9));
    const double C8617 =
        C10220 - (((C9436 * C10154) * cnst1) + (C10155 * cnst104));
    const double C8616 =
        -(((C8617 * C10148) * cnst1) + ((C9422 * C10172) * cnst9));
    gy[11] += cnst0 * (C8616 + (zAB * C8664));
    const double C8625 =
        (C10196 - ((C8617 * C10152) * cnst1)) - ((C9422 * C10174) * cnst9);
    gy[5] += cnst0 * (C8625 + (zAB * C8686));
    const double cnst479 =
        (-(((C9543 * C10148) * cnst1) + ((C9687 * C10172) * cnst9))) * C10172;
    const double C9311 = -(((C9327 * C10148) * cnst1) + (C10149 * C10189));
    const double C9312 =
        C10221 - (((C9311 * C10148) * cnst1) + (cnst479 * cnst9));
    const double C10171 =
        (C10333 - (((C8890 * C10148) * cnst1) + ((C9100 * C10326) * cnst89))) *
        C10146;
    const double C10193 = C10171 * cnst32;
    const double C9310 = -(((C9326 * C10148) * cnst1) + (C10149 * C10188));
    const double cnst502 = (C9311 * C8872) * cnst9;
    const double C8567 =
        C10220 - (((C9310 * C10148) * cnst1) + (C10149 * cnst502));
    const double C8575 =
        (C10193 - ((C8567 * C10152) * cnst1)) - ((C9312 * C10174) * cnst9);
    gy[0] += cnst0 * (C8575 + (xAB * C8641));
    const double C8583 =
        -(((C8567 * C10154) * cnst1) + ((C9312 * C10175) * cnst9));
    gy[9] += cnst0 * (C8583 + (xAB * C8664));
    const double cnst520 =
        (-(((C9968 * C10152) * cnst1) + ((C10110 * C10174) * cnst9))) * C10174;
    const double C9792 =
        C10223 - (((C9807 * C10152) * cnst1) + (cnst520 * cnst9));
    const double C8734 =
        C10222 - (((C9806 * C10152) * cnst1) + (C10153 * cnst155));
    const double C8733 =
        -(((C8734 * C10148) * cnst1) + ((C9792 * C10172) * cnst9));
    gz[1] += cnst0 * (C8733 + (yAB * C8783));
    const double C8750 =
        (C10195 - ((C8734 * C10154) * cnst1)) - ((C9792 * C10175) * cnst9);
    gz[4] += cnst0 * (C8750 + (yAB * C8828));
    const double cnst546 =
        (-(((C9968 * C10148) * cnst1) + ((C10110 * C10172) * cnst9))) * C10172;
    const double C9736 = -(((C9752 * C10148) * cnst1) + (C10149 * C10192));
    const double C9737 =
        C10223 - (((C9736 * C10148) * cnst1) + (cnst546 * cnst9));
    const double C9735 = -(((C9751 * C10148) * cnst1) + (C10149 * C10191));
    const double cnst564 = (C9736 * C8872) * cnst9;
    const double C8709 =
        C10222 - (((C9735 * C10148) * cnst1) + (C10149 * cnst564));
    const double C8717 =
        -(((C8709 * C10152) * cnst1) + ((C9737 * C10174) * cnst9));
    gz[0] += cnst0 * (C8717 + (xAB * C8783));
    const double C8725 =
        (C10193 - ((C8709 * C10154) * cnst1)) - ((C9737 * C10175) * cnst9);
    gz[9] += cnst0 * (C8725 + (xAB * C8806));
    const double cnst576 = 0.5 * cnst0;
    const double C2944 = C8433 + (yAB * C8425);
    const double C8458 =
        ((C8950 - cnst217) * cnst1) -
        (((C8450 * C10152) * cnst1) + ((C8936 * C10174) * cnst9));
    const double C3910 = C8458 + (yAB * C8450);
    gx[13] += (cnst576 * C2944) - (cnst576 * C3910);
    const double C3266 = C8441 + (zAB * C8425);
    const double C4232 = C8466 + (zAB * C8450);
    gx[14] += (cnst576 * C3266) - (cnst576 * C4232);
    const double C3695 = C8591 + (xAB * C8592);
    const double C8566 =
        ((C9310 - cnst502) * cnst1) -
        (((C8567 * C10148) * cnst1) + ((C9312 * C10172) * cnst9));
    const double C2729 = C8566 + (xAB * C8567);
    gy[12] += (cnst576 * C2729) - (cnst576 * C3695);
    const double C4339 = C8608 + (zAB * C8592);
    const double C3373 = C8583 + (zAB * C8567);
    gy[14] += (cnst576 * C3373) - (cnst576 * C4339);
    const double C3802 = C8733 + (xAB * C8734);
    const double C8708 =
        ((C9735 - cnst564) * cnst1) -
        (((C8709 * C10148) * cnst1) + ((C9737 * C10172) * cnst9));
    const double C2836 = C8708 + (xAB * C8709);
    gz[12] += (cnst576 * C2836) - (cnst576 * C3802);
    const double C8742 =
        ((C9806 - cnst155) * cnst1) -
        (((C8734 * C10152) * cnst1) + ((C9792 * C10174) * cnst9));
    const double C4124 = C8742 + (yAB * C8734);
    const double C3158 = C8717 + (yAB * C8709);
    gz[13] += (cnst576 * C3158) - (cnst576 * C4124);
    const double C4446 = C8750 + (zAB * C8734);
    const double C3480 = C8725 + (zAB * C8709);
    gz[14] += (cnst576 * C3480) - (cnst576 * C4446);
    const double C3588 = C8449 + (xAB * C8450);
    const double C8424 =
        ((C10193 - ((C8425 * C10148) * cnst1)) - ((C8877 * C10172) * cnst9)) +
        ((C8878 - cnst269) * cnst1);
    const double C2623 = C8424 + (xAB * C8425);
    gx[12] += (cnst576 * C2623) - (cnst576 * C3588);
    const double C3051 = C8575 + (yAB * C8567);
    const double C8600 =
        ((C10195 - ((C8592 * C10152) * cnst1)) - ((C9367 * C10174) * cnst9)) +
        ((C9381 - cnst64) * cnst1);
    const double C4017 = C8600 + (yAB * C8592);
    gy[13] += (cnst576 * C3051) - (cnst576 * C4017);
    gx[7] += ((-(0.5 * C2944)) - (0.5 * C3910)) + (C8483 + (yAB * C8475));
    const double C8491 =
        ((C9006 - cnst293) * cnst1) -
        (((C8475 * C10154) * cnst1) + ((C8992 * C10175) * cnst9));
    gx[8] += ((-(0.5 * C3266)) - (0.5 * C4232)) + (C8491 + (zAB * C8475));
    gy[6] += ((-(0.5 * C2729)) - (0.5 * C3695)) + (C8616 + (xAB * C8617));
    gy[7] += ((-(0.5 * C3051)) - (0.5 * C4017)) + (C8625 + (yAB * C8617));
    const double C8633 =
        ((C9436 - cnst104) * cnst1) -
        (((C8617 * C10154) * cnst1) + ((C9422 * C10175) * cnst9));
    gy[8] += ((-(0.5 * C3373)) - (0.5 * C4339)) + (C8633 + (zAB * C8617));
    gz[6] += ((-(0.5 * C2836)) - (0.5 * C3802)) + (C8758 + (xAB * C8759));
    gz[7] += ((-(0.5 * C3158)) - (0.5 * C4124)) + (C8767 + (yAB * C8759));
    const double C8775 =
        ((C10196 - ((C8759 * C10154) * cnst1)) - ((C9847 * C10175) * cnst9)) +
        ((C9861 - cnst188) * cnst1);
    gz[8] += ((-(0.5 * C3480)) - (0.5 * C4446)) + (C8775 + (zAB * C8759));
    gx[6] += ((-(0.5 * C2623)) - (0.5 * C3588)) + (C8474 + (xAB * C8475));
}
