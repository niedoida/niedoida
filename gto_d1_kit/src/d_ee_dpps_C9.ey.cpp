/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2011_3(const double ae,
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
    const double xAB = xA - xB;
    const double C32325 = be * xAB;
    const double C32512 = p * q;
    const double C32513 = p + q;
    const double cnst3 = 1 / (C32512 * (std::sqrt(C32513)));
    const double C35001 = std::pow(Pi, 2.5);
    const double C35033 = 4 * C35001;
    const double cnst4 = 1 / q;
    const double C34999 = bs[0];
    const double C35000 = ce * de;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C35000 * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double cnst17 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst17);
    const double C35068 = kcd * (kab * C35000);
    const double C35096 = C34999 * C35068;
    const double cnst20 = 1 / (q * C32513);
    const double C34995 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C34996 = bs[1];
    const double C34986 = C32512 * ce;
    const double C35067 = kcd * (kab * C34986);
    const double C35095 = C34996 * C35067;
    const double C31846 =
        ((((C34995 * C35095) * cnst20) - ((zCD * C35096) * cnst4)) * C35033) *
        cnst3;
    const double C34989 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst39 = 1 / (C32513 * p);
    const double C35099 = C34996 * C35068;
    const double C35005 = bs[2];
    const double C35098 = C35005 * C35067;
    const double C34179 =
        ((((C34995 * C35098) * cnst20) - ((zCD * C35099) * cnst4)) * C35033) *
        cnst3;
    const double C35055 = (C34179 * C32512) * cnst39;
    const double C31055 = -(((C31846 * C32325) * cnst2) + (C34989 * C35055));
    const double C32466 = C31055 * cnst1;
    const double C32328 = be * yAB;
    const double C32378 = C32328 + (de * yCD);
    const double C34993 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C31239 = -(((C31846 * C32328) * cnst2) + (C34993 * C35055));
    const double C35102 = C35005 * C35068;
    const double C35007 = bs[3];
    const double C35101 = C35007 * C35067;
    const double C34651 =
        ((((C34995 * C35101) * cnst20) - ((zCD * C35102) * cnst4)) * C35033) *
        cnst3;
    const double C35058 = (C34651 * C32512) * cnst39;
    const double C34247 = -(((C34179 * C32328) * cnst2) + (C34993 * C35058));
    const double cnst71 = (C34247 * C32512) * cnst39;
    const double C31456 = -(((C31239 * C32325) * cnst2) + (C34989 * cnst71));
    const double C32484 = C31456 * cnst4;
    const double C34991 = 2 * p;
    const double cnst76 = 1 / C34991;
    const double C35112 = (C31846 - C35055) * cnst76;
    const double C31178 =
        C35112 - (((C31239 * C32328) * cnst2) + (C34993 * cnst71));
    const double C35114 = (C34179 - C35058) * cnst76;
    const double C35105 = C35007 * C35068;
    const double C35009 = bs[4];
    const double C35104 = C35009 * C35067;
    const double C34860 =
        ((((C34995 * C35104) * cnst20) - ((zCD * C35105) * cnst4)) * C35033) *
        cnst3;
    const double C35059 = (C34860 * C32512) * cnst39;
    const double C34692 = -(((C34651 * C32328) * cnst2) + (C34993 * C35059));
    const double cnst96 = (C34692 * C32512) * cnst39;
    const double C34261 =
        C35114 - (((C34247 * C32328) * cnst2) + (C34993 * cnst96));
    const double C35056 = (C34261 * C32512) * cnst39;
    const double C31194 = -(((C31178 * C32325) * cnst2) + (C34989 * C35056));
    const double C27757 = (C32466 - (C32378 * C32484)) - ((C31194 * p) * cnst4);
    const double C33357 =
        ((((C34993 * C35098) * cnst20) - ((yCD * C35099) * cnst4)) * C35033) *
        cnst3;
    const double C35049 = (C33357 * C32512) * cnst39;
    const double cnst110 = 1 / (C32513 * C32512);
    const double cnst111 = 2 * ((C35001 * kab) * kcd);
    const double C32529 = (cnst111 * C34996) * cnst3;
    const double C35061 = (C32529 * C34986) * cnst110;
    const double C30544 =
        ((((C34993 * C35095) * cnst20) - ((yCD * C35096) * cnst4)) * C35033) *
        cnst3;
    const double C29937 =
        (C35061 - ((C30544 * C32328) * cnst2)) - (C34993 * C35049);
    const double C33830 =
        ((((C34993 * C35101) * cnst20) - ((yCD * C35102) * cnst4)) * C35033) *
        cnst3;
    const double C35052 = (C33830 * C32512) * cnst39;
    const double C32993 = (cnst111 * C35005) * cnst3;
    const double C35075 = (C32993 * C34986) * cnst110;
    const double C33425 =
        (C35075 - ((C33357 * C32328) * cnst2)) - (C34993 * C35052);
    const double cnst136 = (C33425 * C32512) * cnst39;
    const double C30154 = -(((C29937 * C32325) * cnst2) + (C34989 * cnst136));
    const double C32407 = C30154 * cnst1;
    const double C32333 = be * zAB;
    const double C32380 = C32333 + (de * zCD);
    const double C35021 = C34989 * C32512;
    const double C34041 =
        ((((C34993 * C35104) * cnst20) - ((yCD * C35105) * cnst4)) * C35033) *
        cnst3;
    const double C35054 = (C34041 * C32512) * cnst39;
    const double C33899 = -(((C33830 * C32333) * cnst2) + (C34995 * C35054));
    const double cnst153 = (C33899 * C32512) * cnst39;
    const double cnst157 = 1 / C32513;
    const double C33214 = (cnst111 * C35007) * cnst3;
    const double C35592 = (C33214 * q) * cnst157;
    const double C33909 = -(((C32993 * C32333) * cnst2) + (C34995 * C35592));
    const double C35087 = (C33909 * C34986) * cnst110;
    const double C33492 = -(((C33357 * C32333) * cnst2) + (C34995 * C35052));
    const double cnst169 =
        (((C35087 - ((C33492 * C32328) * cnst2)) - (C34993 * cnst153)) *
         C35021) *
        cnst39;
    const double cnst171 = (C33492 * C32512) * cnst39;
    const double C35591 = (C32993 * q) * cnst157;
    const double C32749 = -(((C32529 * C32333) * cnst2) + (C34995 * C35591));
    const double C35066 = (C32749 * C34986) * cnst110;
    const double C30121 = -(((C30544 * C32333) * cnst2) + (C34995 * C35049));
    const double C30416 =
        (C35066 - ((C30121 * C32328) * cnst2)) - (C34993 * cnst171);
    const double C30254 = -(((C30416 * C32325) * cnst2) + cnst169);
    const double C35025 = C34993 * C32512;
    const double C35111 = (C33830 - C35054) * cnst76;
    const double C35026 = C34995 * C32512;
    const double C35107 = C35009 * C35068;
    const double C35106 = (bs[5]) * C35067;
    const double C34131 =
        ((((C34993 * C35106) * cnst20) - ((yCD * C35107) * cnst4)) * C35033) *
        cnst3;
    const double cnst201 =
        (-(((C34041 * C32333) * cnst2) + ((C34131 * C35026) * cnst39))) *
        C35026;
    const double C33968 =
        C35111 - (((C33899 * C32333) * cnst2) + (cnst201 * cnst39));
    const double C35599 = (C32993 - C35592) * cnst76;
    const double C35588 = C34995 * q;
    const double C33305 = (cnst111 * C35009) * cnst3;
    const double C34923 =
        -(((C33214 * C32333) * cnst2) + ((C33305 * C35588) * cnst157));
    const double C33140 =
        C35599 - (((C33909 * C32333) * cnst2) + ((C34923 * C35588) * cnst157));
    const double C35079 = (C33140 * C34986) * cnst110;
    const double C35110 = (C33357 - C35052) * cnst76;
    const double C33506 =
        C35110 - (((C33492 * C32333) * cnst2) + (C34995 * cnst153));
    const double C33756 =
        (C35079 - ((C33506 * C32328) * cnst2)) - ((C33968 * C35025) * cnst39);
    const double C35051 = (C33506 * C32512) * cnst39;
    const double C35598 = (C32529 - C35591) * cnst76;
    const double cnst232 = (C33909 * q) * cnst157;
    const double C32666 =
        C35598 - (((C32749 * C32333) * cnst2) + (C34995 * cnst232));
    const double C35064 = (C32666 * C34986) * cnst110;
    const double C35108 = (C30544 - C35049) * cnst76;
    const double C30015 =
        C35108 - (((C30121 * C32333) * cnst2) + (C34995 * cnst171));
    const double C30076 =
        (C35064 - ((C30015 * C32328) * cnst2)) - (C34993 * C35051);
    const double cnst245 =
        ((-(((C30076 * C32325) * cnst2) + ((C33756 * C35021) * cnst39))) * p) *
        cnst4;
    const double cnst246 =
        (((C32407 - ((C30254 * C32380) * cnst4)) - cnst245) * p) * cnst4;
    const double C27773 = (C32407 - ((C27757 * C32380) * cnst4)) - cnst246;
    const double C20070 = C27773 + (zCD * C27757);
    gy[8] += cnst0 * C20070;
    gz[5] += cnst0 * C20070;
    const double C29753 = -(((C30544 * C32325) * cnst2) + (C34989 * C35049));
    const double C32410 = C29753 * cnst1;
    const double C30285 = -(((C30121 * C32325) * cnst2) + (C34989 * cnst171));
    const double C32434 = C30285 * cnst4;
    const double C30031 = -(((C30015 * C32325) * cnst2) + (C34989 * C35051));
    const double C28277 = (C32410 - (C32380 * C32434)) - ((C30031 * p) * cnst4);
    const double C31423 =
        (C35061 - ((C31846 * C32333) * cnst2)) - (C34995 * C35055);
    const double C34314 =
        (C35075 - ((C34179 * C32333) * cnst2)) - (C34995 * C35058);
    const double cnst274 = (C34314 * C32512) * cnst39;
    const double C31587 = -(((C31423 * C32325) * cnst2) + (C34989 * cnst274));
    const double C32470 = C31587 * cnst1;
    const double C28285 = (C32470 - ((C28277 * C32378) * cnst4)) - cnst246;
    const double C22043 = C28285 + (yCD * C28277);
    gz[31] += cnst0 * C22043;
    gy[34] += cnst0 * C22043;
    const double C32518 =
        ((((C34989 * C35098) * cnst20) - ((xCD * C35099) * cnst4)) * C35033) *
        cnst3;
    const double C35022 = (C32518 * C32512) * cnst39;
    const double C29237 =
        ((((C34989 * C35095) * cnst20) - ((xCD * C35096) * cnst4)) * C35033) *
        cnst3;
    const double C28439 =
        (C35061 - ((C29237 * C32325) * cnst2)) - (C34989 * C35022);
    const double C32351 = C28439 * cnst1;
    const double C32997 =
        ((((C34989 * C35101) * cnst20) - ((xCD * C35102) * cnst4)) * C35033) *
        cnst3;
    const double C35042 = (C32997 * C32512) * cnst39;
    const double C32655 = -(((C32518 * C32333) * cnst2) + (C34995 * C35042));
    const double cnst307 = (C32655 * C32512) * cnst39;
    const double C28809 = -(((C29237 * C32333) * cnst2) + (C34995 * C35022));
    const double C28975 =
        (C35066 - ((C28809 * C32325) * cnst2)) - (C34989 * cnst307);
    const double C32375 = C28975 * cnst4;
    const double C35100 = (C32518 - C35042) * cnst76;
    const double C33218 =
        ((((C34989 * C35104) * cnst20) - ((xCD * C35105) * cnst4)) * C35033) *
        cnst3;
    const double C35047 = (C33218 * C32512) * cnst39;
    const double C33073 = -(((C32997 * C32333) * cnst2) + (C34995 * C35047));
    const double cnst331 = (C33073 * C32512) * cnst39;
    const double C32670 =
        C35100 - (((C32655 * C32333) * cnst2) + (C34995 * cnst331));
    const double C35037 = (C32670 * C32512) * cnst39;
    const double C35094 = (C29237 - C35022) * cnst76;
    const double C28702 =
        C35094 - (((C28809 * C32333) * cnst2) + (C34995 * cnst307));
    const double C28719 =
        (C35064 - ((C28702 * C32325) * cnst2)) - (C34989 * C35037);
    const double C32344 = C28719 * p;
    const double C28250 = (C32351 - (C32380 * C32375)) - (C32344 * cnst4);
    const double C32355 = C28975 * cnst1;
    const double C32476 = C31846 * cnst1;
    const double C32377 = C32325 + (de * xCD);
    const double cnst344 = C31055 * cnst4;
    const double C34180 = -(((C34179 * C32325) * cnst2) + (C34989 * C35058));
    const double cnst354 = (C34180 * C32512) * cnst39;
    const double C31039 =
        C35112 - (((C31055 * C32325) * cnst2) + (C34989 * cnst354));
    const double C32446 = C31039 * cnst1;
    const double C28471 = (C32476 - (C32377 * cnst344)) - (C34991 * C32446);
    const double C35103 = (C32997 - C35047) * cnst76;
    const double C33309 =
        ((((C34989 * C35106) * cnst20) - ((xCD * C35107) * cnst4)) * C35033) *
        cnst3;
    const double cnst378 =
        (-(((C33218 * C32333) * cnst2) + ((C33309 * C35026) * cnst39))) *
        C35026;
    const double C33144 =
        C35103 - (((C33073 * C32333) * cnst2) + (cnst378 * cnst39));
    const double C32956 =
        ((C32655 - cnst331) * cnst2) -
        (((C32670 * C32333) * cnst2) + ((C33144 * C35026) * cnst39));
    const double C32952 =
        ((C32749 - cnst232) * cnst2) -
        (((C32666 * C32333) * cnst2) + ((C33140 * C35588) * cnst157));
    const double C35074 = (C32952 * C34986) * cnst110;
    const double C28810 = ((C28809 - cnst307) * cnst2) -
                          (((C28702 * C32333) * cnst2) + (C34995 * C35037));
    const double cnst406 = ((C35074 - ((C28810 * C32325) * cnst2)) -
                            ((C32956 * C35021) * cnst39)) *
                           p;
    const double cnst408 =
        ((C32375 - ((C28719 * C32380) * cnst4)) - (cnst406 * cnst4)) * p;
    const double C27380 =
        (((C28471 * cnst1) - ((C28250 * C32380) * cnst4)) + C32355) -
        (cnst408 * cnst4);
    const double C23277 = C27380 + (zCD * C28250);
    gx[35] += cnst0 * C23277;
    gz[29] += cnst0 * C23277;
    const double C28624 = -(((C29237 * C32328) * cnst2) + (C34993 * C35022));
    const double C32349 = C28624 * cnst1;
    const double C29107 = -(((C28809 * C32328) * cnst2) + (C34993 * cnst307));
    const double C32376 = C29107 * cnst4;
    const double C28764 = -(((C28702 * C32328) * cnst2) + (C34993 * C35037));
    const double C32346 = C28764 * p;
    const double C28328 = (C32349 - (C32380 * C32376)) - (C32346 * cnst4);
    const double C32360 = C29107 * cnst1;
    const double C32371 = C29107 * p;
    const double C31455 = -(((C28624 * C32380) + C32371) * cnst4);
    const double cnst429 = C31455 * cnst1;
    const double cnst443 =
        ((-(((C28810 * C32328) * cnst2) + ((C32956 * C35025) * cnst39))) * p) *
        cnst4;
    const double C32347 =
        ((C32376 - ((C28764 * C32380) * cnst4)) - cnst443) * p;
    const double C27461 =
        ((cnst429 - ((C28328 * C32380) * cnst4)) + C32360) - (C32347 * cnst4);
    const double C26607 = C27461 + (zCD * C28328);
    gx[17] += cnst0 * C26607;
    gz[11] += cnst0 * C26607;
    const double C32464 = C31239 * cnst1;
    const double C34665 = -(((C34651 * C32325) * cnst2) + (C34989 * C35059));
    const double cnst456 = (C34665 * C32512) * cnst39;
    const double C34207 =
        C35114 - (((C34180 * C32325) * cnst2) + (C34989 * cnst456));
    const double cnst460 = (C34207 * C32512) * cnst39;
    const double C31103 = -(((C31039 * C32328) * cnst2) + (C34993 * cnst460));
    const double C27283 = (C32464 - (C32377 * C32484)) - ((C31103 * p) * cnst4);
    const double C32587 = -(((C32518 * C32328) * cnst2) + (C34993 * C35042));
    const double cnst470 = (C32587 * C32512) * cnst39;
    const double C32720 = -(((C32529 * C32328) * cnst2) + (C34993 * C35591));
    const double C35065 = (C32720 * C34986) * cnst110;
    const double C28843 =
        (C35065 - ((C28624 * C32325) * cnst2)) - (C34989 * cnst470);
    const double C32348 = C28843 * cnst1;
    const double cnst487 =
        ((-(((C32655 * C32328) * cnst2) + (C34993 * cnst331))) * C35021) *
        cnst39;
    const double C32734 = -(((C32749 * C32328) * cnst2) + (C34993 * cnst232));
    const double C28944 =
        (((C32734 * C34986) * cnst110) - ((C29107 * C32325) * cnst2)) - cnst487;
    const double C32927 =
        -(((C32670 * C32328) * cnst2) + ((C33144 * C35025) * cnst39));
    const double C35587 = C34993 * q;
    const double C35039 =
        (-(((C32666 * C32328) * cnst2) + ((C33140 * C35587) * cnst157))) *
        C34986;
    const double C35073 = C35039 * cnst110;
    const double C32374 = ((C35073 - ((C28764 * C32325) * cnst2)) -
                           ((C32927 * C35021) * cnst39)) *
                          p;
    const double cnst517 =
        (((C32348 - ((C28944 * C32380) * cnst4)) - (C32374 * cnst4)) * p) *
        cnst4;
    const double C27299 = (C32348 - ((C27283 * C32380) * cnst4)) - cnst517;
    const double C19947 = C27299 + (zCD * C27283);
    gx[8] += cnst0 * C19947;
    gz[2] += cnst0 * C19947;
    const double C31718 = -(((C31423 * C32328) * cnst2) + (C34993 * cnst274));
    const double C32475 = C31718 * cnst1;
    const double C28327 = (C32475 - ((C28328 * C32377) * cnst4)) - cnst517;
    const double C23893 = C28327 + (xCD * C28328);
    gz[9] += cnst0 * C23893;
    gx[15] += cnst0 * C23893;
    const double C32356 = C28809 * cnst1;
    const double C28562 =
        C35094 - (((C28624 * C32328) * cnst2) + (C34993 * cnst470));
    const double C33046 = -(((C32997 * C32328) * cnst2) + (C34993 * C35047));
    const double cnst541 = (C33046 * C32512) * cnst39;
    const double C32602 =
        C35100 - (((C32587 * C32328) * cnst2) + (C34993 * cnst541));
    const double C35036 = (C32602 * C32512) * cnst39;
    const double C28672 = -(((C28562 * C32333) * cnst2) + (C34995 * C35036));
    const double C32341 = C28672 * p;
    const double C27860 = (C32356 - (C32378 * C32376)) - (C32341 * cnst4);
    const double C32361 = C29237 * cnst1;
    const double cnst548 = C28809 * cnst4;
    const double C32343 = C28702 * cnst1;
    const double C31586 = (C32361 - (C32380 * cnst548)) - (C34991 * C32343);
    const double cnst552 = C31586 * cnst1;
    const double C32337 = C28562 * cnst1;
    const double C35097 = (C28702 - C35037) * cnst76;
    const double C32373 = (C35097 - (((C28764 * C32328) * cnst2) +
                                     ((C32927 * C35025) * cnst39))) *
                          p;
    const double C32385 = C32373 * cnst4;
    const double C32382 =
        (((C32337 - ((C28672 * C32380) * cnst4)) - C32385) * p) * cnst4;
    const double C28337 = (cnst552 - ((C28328 * C32378) * cnst4)) - C32382;
    const double res0 = cnst0 * (C28337 + (zCD * C27860));
    gx[14] += res0;
    gy[11] += res0;
    const double res1 = cnst0 * (C28337 + (yCD * C28328));
    gx[16] += res1;
    gz[10] += res1;
    const double C32435 = C30416 * cnst4;
    const double C32405 = C30076 * p;
    const double C28355 =
        ((C29937 * cnst1) - (C32380 * C32435)) - (C32405 * cnst4);
    const double res2 = cnst0 * (C28337 + (xCD * C28355));
    gy[15] += res2;
    gz[12] += res2;
    const double C32415 = C30121 * cnst1;
    const double C33358 = -(((C33357 * C32325) * cnst2) + (C34989 * C35052));
    const double cnst578 = (C33358 * C32512) * cnst39;
    const double C29737 =
        C35108 - (((C29753 * C32325) * cnst2) + (C34989 * cnst578));
    const double C33844 = -(((C33830 * C32325) * cnst2) + (C34989 * C35054));
    const double cnst590 = (C33844 * C32512) * cnst39;
    const double C33385 =
        C35110 - (((C33358 * C32325) * cnst2) + (C34989 * cnst590));
    const double cnst594 = (C33385 * C32512) * cnst39;
    const double C29846 = -(((C29737 * C32333) * cnst2) + (C34995 * cnst594));
    const double C32394 = C29846 * p;
    const double C27337 = (C32415 - (C32377 * C32434)) - (C32394 * cnst4);
    const double cnst610 =
        (-(((C33218 * C32328) * cnst2) + ((C33309 * C35025) * cnst39))) *
        C35025;
    const double C33116 =
        C35103 - (((C33046 * C32328) * cnst2) + (cnst610 * cnst39));
    const double cnst620 =
        (-(((C32602 * C32333) * cnst2) + ((C33116 * C35026) * cnst39))) *
        C35021;
    const double C34091 =
        -(((C33214 * C32328) * cnst2) + ((C33305 * C35587) * cnst157));
    const double C33867 = -(((C32993 * C32328) * cnst2) + (C34993 * C35592));
    const double C33112 =
        C35599 - (((C33867 * C32328) * cnst2) + ((C34091 * C35587) * cnst157));
    const double cnst641 = (C33867 * q) * cnst157;
    const double C32598 =
        C35598 - (((C32720 * C32328) * cnst2) + (C34993 * cnst641));
    const double cnst647 =
        (-(((C32598 * C32333) * cnst2) + ((C33112 * C35588) * cnst157))) *
        C34986;
    const double C32370 = (((cnst647 * cnst110) - ((C28672 * C32325) * cnst2)) -
                           (cnst620 * cnst39)) *
                          p;
    const double cnst654 =
        (((C32355 - ((C28944 * C32378) * cnst4)) - (C32370 * cnst4)) * p) *
        cnst4;
    const double C27345 = (C32355 - ((C27337 * C32378) * cnst4)) - cnst654;
    const double C21797 = C27345 + (yCD * C27337);
    gx[31] += cnst0 * C21797;
    gy[28] += cnst0 * C21797;
    const double C32419 = C30416 * cnst1;
    const double C27859 = (C32419 - ((C27860 * C32377) * cnst4)) - cnst654;
    const double C23770 = C27859 + (xCD * C27860);
    gy[9] += cnst0 * C23770;
    gx[12] += cnst0 * C23770;
    const double C32369 = C28843 * cnst4;
    const double C35063 = (C32598 * C34986) * cnst110;
    const double C28579 =
        (C35063 - ((C28562 * C32325) * cnst2)) - (C34989 * C35036);
    const double C32338 = C28579 * p;
    const double C27704 = (C32351 - (C32378 * C32369)) - (C32338 * cnst4);
    const double C32420 = C30544 * cnst1;
    const double cnst667 = C29753 * cnst4;
    const double C32390 = C29737 * cnst1;
    const double C28455 = (C32420 - (C32377 * cnst667)) - (C34991 * C32390);
    const double C32872 =
        ((C32587 - cnst541) * cnst2) -
        (((C32602 * C32328) * cnst2) + ((C33116 * C35025) * cnst39));
    const double C32868 =
        ((C32720 - cnst641) * cnst2) -
        (((C32598 * C32328) * cnst2) + ((C33112 * C35587) * cnst157));
    const double C35072 = (C32868 * C34986) * cnst110;
    const double C28625 = ((C28624 - cnst470) * cnst2) -
                          (((C28562 * C32328) * cnst2) + (C34993 * C35036));
    const double cnst704 = ((C35072 - ((C28625 * C32325) * cnst2)) -
                            ((C32872 * C35021) * cnst39)) *
                           p;
    const double cnst706 =
        ((C32369 - ((C28579 * C32378) * cnst4)) - (cnst704 * cnst4)) * p;
    const double C27264 =
        (((C28455 * cnst1) - ((C27704 * C32378) * cnst4)) + C32348) -
        (cnst706 * cnst4);
    const double C18467 = C27264 + (yCD * C27704);
    gx[4] += cnst0 * C18467;
    gy[1] += cnst0 * C18467;
    const double cnst712 = (-(((C28809 * C32378) + C32371) * cnst4)) * cnst1;
    const double C32372 =
        (-(((C28625 * C32333) * cnst2) + ((C32872 * C35026) * cnst39))) * p;
    const double cnst727 =
        (((C32376 - ((C28672 * C32378) * cnst4)) - (C32372 * cnst4)) * p) *
        cnst4;
    const double C27426 =
        ((cnst712 - ((C27860 * C32378) * cnst4)) + C32360) - cnst727;
    const double C25127 = C27426 + (yCD * C27860);
    gx[13] += cnst0 * C25127;
    gy[10] += cnst0 * C25127;
    const double C32414 = C30285 * cnst1;
    const double C31071 = -(((C29753 * C32380) + (C30285 * p)) * cnst4);
    const double cnst732 = C31071 * cnst1;
    const double C33783 =
        ((C33492 - cnst153) * cnst2) -
        (((C33506 * C32333) * cnst2) + ((C33968 * C35026) * cnst39));
    const double C30122 = ((C30121 - cnst171) * cnst2) -
                          (((C30015 * C32333) * cnst2) + (C34995 * C35051));
    const double cnst759 =
        ((-(((C30122 * C32325) * cnst2) + ((C33783 * C35021) * cnst39))) * p) *
        cnst4;
    const double C27851 =
        ((cnst732 - ((C28277 * C32380) * cnst4)) + C32414) -
        ((((C32434 - ((C30031 * C32380) * cnst4)) - cnst759) * p) * cnst4);
    const double C23400 = C27851 + (zCD * C28277);
    gy[35] += cnst0 * C23400;
    gz[32] += cnst0 * C23400;
    const double cnst763 = C31239 * cnst4;
    const double C32452 = C31178 * cnst1;
    const double C29969 = (C32476 - (C32378 * cnst763)) - (C34991 * C32452);
    const double C32409 = C29969 * cnst1;
    const double cnst779 = ((C35074 - ((C30122 * C32328) * cnst2)) -
                            ((C33783 * C35025) * cnst39)) *
                           p;
    const double cnst781 =
        ((C32435 - ((C30076 * C32380) * cnst4)) - (cnst779 * cnst4)) * p;
    const double C27929 =
        ((C32409 - ((C28355 * C32380) * cnst4)) + C32419) - (cnst781 * cnst4);
    const double C26730 = C27929 + (zCD * C28355);
    gy[17] += cnst0 * C26730;
    gz[14] += cnst0 * C26730;
    const double cnst784 = C30121 * cnst4;
    const double C32402 = C30015 * cnst1;
    const double C31617 = (C32420 - (C32380 * cnst784)) - (C34991 * C32402);
    const double C32472 = C31617 * cnst1;
    const double C35109 = (C30015 - C35051) * cnst76;
    const double cnst799 =
        (-(((C33506 * C32325) * cnst2) + ((C33968 * C35021) * cnst39))) *
        C35021;
    const double C32440 =
        ((C35109 - (((C30031 * C32325) * cnst2) + (cnst799 * cnst39))) * p) *
        cnst4;
    const double cnst805 =
        (((C32390 - ((C29846 * C32380) * cnst4)) - C32440) * p) * cnst4;
    const double C28259 = (C32472 - ((C28277 * C32377) * cnst4)) - cnst805;
    const double res3 = cnst0 * (C28259 + (zCD * C27337));
    gy[29] += res3;
    gx[32] += res3;
    const double res4 = cnst0 * (C28259 + (xCD * C28277));
    gy[33] += res4;
    gz[30] += res4;
    const double res5 = cnst0 * (C28259 + (yCD * C28250));
    gx[34] += res5;
    gz[28] += res5;
    const double cnst809 = C28624 * cnst4;
    const double C30153 = (C32361 - (C32378 * cnst809)) - (C34991 * C32337);
    const double C32428 = C30154 * cnst4;
    const double C32510 = -(((C32529 * C32325) * cnst2) + (C34989 * C35591));
    const double C33015 = -(((C32993 * C32325) * cnst2) + (C34989 * C35592));
    const double cnst830 = (C33015 * q) * cnst157;
    const double C32543 =
        C35598 - (((C32510 * C32325) * cnst2) + (C34989 * cnst830));
    const double C35062 = (C32543 * C34986) * cnst110;
    const double C29801 =
        (C35062 - ((C29737 * C32328) * cnst2)) - (C34993 * cnst594);
    const double cnst846 =
        (-(((C34041 * C32325) * cnst2) + ((C34131 * C35021) * cnst39))) *
        C35021;
    const double cnst852 =
        ((C35111 - (((C33844 * C32325) * cnst2) + (cnst846 * cnst39))) *
         C35021) *
        cnst39;
    const double C33619 =
        ((C33358 - cnst590) * cnst2) - (((C33385 * C32325) * cnst2) + cnst852);
    const double C35586 = C34989 * q;
    const double C33255 =
        -(((C33214 * C32325) * cnst2) + ((C33305 * C35586) * cnst157));
    const double C33097 =
        C35599 - (((C33015 * C32325) * cnst2) + ((C33255 * C35586) * cnst157));
    const double C32783 =
        ((C32510 - cnst830) * cnst2) -
        (((C32543 * C32325) * cnst2) + ((C33097 * C35586) * cnst157));
    const double C35069 = (C32783 * C34986) * cnst110;
    const double C29754 = ((C29753 - cnst578) * cnst2) -
                          (((C29737 * C32325) * cnst2) + (C34989 * cnst594));
    const double C32422 = ((C35069 - ((C29754 * C32328) * cnst2)) -
                           ((C33619 * C35025) * cnst39)) *
                          p;
    const double C32379 =
        (((C32428 - ((C29801 * C32377) * cnst4)) - (C32422 * cnst4)) * p) *
        cnst4;
    const double C27703 =
        (((C30153 * cnst1) - ((C27704 * C32377) * cnst4)) + C32407) - C32379;
    const double C17110 = C27703 + (xCD * C27704);
    gy[0] += cnst0 * C17110;
    gx[3] += cnst0 * C17110;
    const double C32424 =
        (-(((C29754 * C32333) * cnst2) + ((C33619 * C35026) * cnst39))) * p;
    const double cnst900 =
        (((C32434 - ((C29846 * C32377) * cnst4)) - (C32424 * cnst4)) * p) *
        cnst4;
    const double C27781 =
        ((cnst712 - ((C27337 * C32377) * cnst4)) + C32414) - cnst900;
    const double C20440 = C27781 + (xCD * C27337);
    gy[27] += cnst0 * C20440;
    gx[30] += cnst0 * C20440;
    const double C32463 = C31456 * cnst1;
    const double C35115 = (C34651 - C35059) * cnst76;
    const double C34950 =
        ((((C34995 * C35106) * cnst20) - ((zCD * C35107) * cnst4)) * C35033) *
        cnst3;
    const double cnst922 =
        (-(((C34860 * C32328) * cnst2) + ((C34950 * C35025) * cnst39))) *
        C35025;
    const double C34760 =
        C35115 - (((C34692 * C32328) * cnst2) + (cnst922 * cnst39));
    const double C34523 =
        ((C34247 - cnst96) * cnst2) -
        (((C34261 * C32328) * cnst2) + ((C34760 * C35025) * cnst39));
    const double C31240 = ((C31239 - cnst71) * cnst2) -
                          (((C31178 * C32328) * cnst2) + (C34993 * C35056));
    const double cnst944 =
        ((-(((C31240 * C32325) * cnst2) + ((C34523 * C35021) * cnst39))) * p) *
        cnst4;
    const double C28207 =
        ((cnst732 - ((C27757 * C32378) * cnst4)) + C32463) -
        ((((C32484 - ((C31194 * C32378) * cnst4)) - cnst944) * p) * cnst4);
    const double C18713 = C28207 + (yCD * C27757);
    gz[4] += cnst0 * C18713;
    gy[7] += cnst0 * C18713;
    const double C32491 = C31718 * cnst4;
    const double C31287 =
        (C35063 - ((C31178 * C32333) * cnst2)) - (C34995 * C35056);
    const double C32487 = ((C35072 - ((C31240 * C32333) * cnst2)) -
                           ((C34523 * C35026) * cnst39)) *
                          p;
    const double C32438 =
        (((C32491 - ((C31287 * C32378) * cnst4)) - (C32487 * cnst4)) * p) *
        cnst4;
    const double C28363 =
        ((C32472 - ((C28355 * C32378) * cnst4)) + C32475) - C32438;
    const double C25373 = C28363 + (yCD * C28355);
    gz[13] += cnst0 * C25373;
    gy[16] += cnst0 * C25373;
    const double cnst971 = (C31178 - C35056) * cnst76;
    const double cnst977 =
        (-(((C34261 * C32325) * cnst2) + ((C34760 * C35021) * cnst39))) *
        C35021;
    const double C32495 =
        ((cnst971 - (((C31194 * C32325) * cnst2) + (cnst977 * cnst39))) * p) *
        cnst4;
    const double cnst982 =
        (((C32446 - ((C31103 * C32378) * cnst4)) - C32495) * p) * cnst4;
    const double C27722 = (C32409 - ((C27757 * C32377) * cnst4)) - cnst982;
    const double res6 = cnst0 * (C27722 + (yCD * C27283));
    gz[1] += res6;
    gx[7] += res6;
    const double res7 = cnst0 * (C27722 + (xCD * C27757));
    gz[3] += res7;
    gy[6] += res7;
    const double res8 = cnst0 * (C27722 + (zCD * C27704));
    gx[5] += res8;
    gy[2] += res8;
    const double cnst1000 =
        (-(((C34860 * C32325) * cnst2) + ((C34950 * C35021) * cnst39))) *
        C35021;
    const double cnst1006 =
        ((C35115 - (((C34665 * C32325) * cnst2) + (cnst1000 * cnst39))) *
         C35021) *
        cnst39;
    const double C34441 =
        ((C34180 - cnst456) * cnst2) - (((C34207 * C32325) * cnst2) + cnst1006);
    const double C31056 = ((C31055 - cnst354) * cnst2) -
                          (((C31039 * C32325) * cnst2) + (C34989 * cnst460));
    const double cnst1021 =
        ((-(((C31056 * C32328) * cnst2) + ((C34441 * C35025) * cnst39))) * p) *
        cnst4;
    const double C28171 =
        ((cnst429 - ((C27283 * C32377) * cnst4)) + C32463) -
        ((((C32484 - ((C31103 * C32377) * cnst4)) - cnst1021) * p) * cnst4);
    const double C17233 = C28171 + (xCD * C27283);
    gz[0] += cnst0 * C17233;
    gx[6] += cnst0 * C17233;
    const double C32490 = C31587 * cnst4;
    const double C31148 =
        (C35062 - ((C31039 * C32333) * cnst2)) - (C34995 * cnst460);
    const double C32480 = ((C35069 - ((C31056 * C32333) * cnst2)) -
                           ((C34441 * C35026) * cnst39)) *
                          p;
    const double C32381 =
        (((C32490 - ((C31148 * C32377) * cnst4)) - (C32480 * cnst4)) * p) *
        cnst4;
    const double C28249 =
        ((cnst552 - ((C28250 * C32377) * cnst4)) + C32470) - C32381;
    const double C20563 = C28249 + (xCD * C28250);
    gz[27] += cnst0 * C20563;
    gx[33] += cnst0 * C20563;
    const double C35309 = (cnst111 * C34999) * cnst3;
    const double C35585 = (C32529 * q) * cnst157;
    const double C29587 = -(((C35309 * C32328) * cnst2) + (C34993 * C35585));
    const double cnst1049 = (C32720 * q) * cnst157;
    const double C28856 = -(((C29587 * C32325) * cnst2) + (C34989 * cnst1049));
    const double cnst1052 = C28856 * de;
    const double C35080 = (C33214 * C34986) * cnst110;
    const double C34719 =
        (C35080 - ((C34651 * C32333) * cnst2)) - (C34995 * C35059);
    const double cnst1062 = (C34719 * C32512) * cnst39;
    const double cnst1066 =
        ((-(((C34314 * C32328) * cnst2) + (C34993 * cnst1062))) * C35021) *
        cnst39;
    const double C31556 = -(((C31718 * C32325) * cnst2) + cnst1066);
    const double C28225 =
        -(((cnst1052 + (C31456 * C32380)) + (C31556 * p)) * cnst4);
    const double C29233 = -(((C35309 * C32325) * cnst2) + (C34989 * C35585));
    const double C35297 = C29233 * cnst1;
    const double C35597 = (C35309 - C35585) * cnst76;
    const double C28575 =
        C35597 - (((C29587 * C32328) * cnst2) + (C34993 * cnst1049));
    const double C29368 =
        -(((C28575 * C32325) * cnst2) + ((C32598 * C35586) * cnst157));
    const double C35287 = C29368 * p;
    const double C27253 =
        (C35297 - ((C28856 * C32378) * cnst4)) - (C35287 * cnst4);
    gz[7] += cnst0 * ((C27773 - C27253) + (yCD * C28225));
    const double C29631 = -(((C35309 * C32333) * cnst2) + (C34995 * C35585));
    const double cnst1097 = (C32749 * q) * cnst157;
    const double C28988 = -(((C29631 * C32325) * cnst2) + (C34989 * cnst1097));
    const double cnst1100 = C28988 * de;
    const double C27809 =
        -(((cnst1100 + (C30285 * C32378)) + (C30254 * p)) * cnst4);
    const double C28715 =
        C35597 - (((C29631 * C32333) * cnst2) + (C34995 * cnst1097));
    const double C29485 =
        -(((C28715 * C32325) * cnst2) + ((C32666 * C35586) * cnst157));
    const double C35289 = C29485 * p;
    const double C27361 =
        (C35297 - ((C28988 * C32380) * cnst4)) - (C35289 * cnst4);
    gy[32] += cnst0 * ((zCD * C27809) - (C27361 - C28285));
    const double C29120 = -(((C29631 * C32328) * cnst2) + (C34993 * cnst1097));
    const double cnst1124 = C29120 * de;
    const double C27390 =
        -(((cnst1124 + (C29107 * C32377)) + (C28944 * p)) * cnst4);
    const double C29703 =
        -(((C29120 * C32325) * cnst2) + ((C32734 * C35586) * cnst157));
    const double C35292 = C29703 * p;
    const double C27386 = -(((C29120 * C32377) + C35292) * cnst4);
    const double cnst1143 = C29703 * de;
    const double C35082 = (C33305 * C34986) * cnst110;
    const double cnst1153 = ((C35082 - ((C33218 * C32325) * cnst2)) -
                             ((C33309 * C35021) * cnst39)) *
                            C35021;
    const double C33019 =
        (C35080 - ((C32997 * C32325) * cnst2)) - (C34989 * C35047);
    const double cnst1164 =
        (((C33255 * C34986) * cnst110) - ((C33019 * C32325) * cnst2)) -
        (cnst1153 * cnst39);
    const double C33101 = cnst1164 + C35103;
    const double cnst1168 = (C33019 * C32512) * cnst39;
    const double C32517 =
        (C35075 - ((C32518 * C32325) * cnst2)) - (C34989 * C35042);
    const double cnst1179 =
        (((C33015 * C34986) * cnst110) - ((C32517 * C32325) * cnst2)) -
        (C34989 * cnst1168);
    const double C32547 = cnst1179 + C35100;
    const double cnst1183 =
        (-(((C32547 * C32333) * cnst2) + ((C33101 * C35026) * cnst39))) *
        C35025;
    const double cnst1186 = (C32517 * C32512) * cnst39;
    const double cnst1193 =
        (((C32510 * C34986) * cnst110) - ((C28439 * C32325) * cnst2)) -
        (C34989 * cnst1186);
    const double C28422 = cnst1193 + C35094;
    const double cnst1197 = (C32547 * C32512) * cnst39;
    const double C28532 = -(((C28422 * C32333) * cnst2) + (C34995 * cnst1197));
    const double C29108 =
        (C32360 - ((cnst1143 + (C28944 * C32377)) * cnst4)) -
        (((-(((C28532 * C32328) * cnst2) + (cnst1183 * cnst39))) * p) * cnst4);
    const double C27389 =
        (C32360 - (((C27386 * de) + (C27390 * C32377)) * cnst4)) -
        ((C29108 * p) * cnst4);
    gx[9] += cnst0 * ((C27389 + C27386) + (xCD * C27390));
    const double cnst1210 = ((C28988 * C32378) + C35292) * cnst4;
    const double C27334 = -cnst1210;
    const double cnst1225 = ((C35082 - ((C34041 * C32328) * cnst2)) -
                             ((C34131 * C35025) * cnst39)) *
                            C35025;
    const double C33872 =
        (C35080 - ((C33830 * C32328) * cnst2)) - (C34993 * C35054);
    const double cnst1236 =
        (((C34091 * C34986) * cnst110) - ((C33872 * C32328) * cnst2)) -
        (cnst1225 * cnst39);
    const double C33941 = cnst1236 + C35111;
    const double cnst1240 = (C33872 * C32512) * cnst39;
    const double cnst1247 =
        (((C33867 * C34986) * cnst110) - ((C33425 * C32328) * cnst2)) -
        (C34993 * cnst1240);
    const double C33439 = cnst1247 + C35110;
    const double cnst1251 =
        (-(((C33439 * C32333) * cnst2) + ((C33941 * C35026) * cnst39))) *
        C35021;
    const double C29876 =
        ((C35065 - ((C29937 * C32328) * cnst2)) - (C34993 * cnst136)) + C35108;
    const double C35050 = (C33439 * C32512) * cnst39;
    const double C29985 = -(((C29876 * C32333) * cnst2) + (C34995 * C35050));
    const double C30359 =
        (C32414 - ((cnst1143 + (C30254 * C32378)) * cnst4)) -
        (((-(((C29985 * C32325) * cnst2) + (cnst1251 * cnst39))) * p) * cnst4);
    const double C27817 =
        (C32414 - (((C27334 * de) + (C27809 * C32378)) * cnst4)) -
        ((C30359 * p) * cnst4);
    gy[31] += cnst0 * ((C27817 + C27334) + (yCD * C27809));
    const double cnst1271 = ((C28856 * C32380) + C35292) * cnst4;
    const double C27280 = -cnst1271;
    const double cnst1286 = ((C35082 - ((C34860 * C32333) * cnst2)) -
                             ((C34950 * C35026) * cnst39)) *
                            C35026;
    const double cnst1293 =
        (((C34923 * C34986) * cnst110) - ((C34719 * C32333) * cnst2)) -
        (cnst1286 * cnst39);
    const double C34787 = cnst1293 + C35115;
    const double C34328 =
        ((C35087 - ((C34314 * C32333) * cnst2)) - (C34995 * cnst1062)) + C35114;
    const double C34577 =
        -(((C34328 * C32328) * cnst2) + ((C34787 * C35025) * cnst39));
    const double C31317 =
        ((C35066 - ((C31423 * C32333) * cnst2)) - (C34995 * cnst274)) + C35112;
    const double C35057 = (C34328 * C32512) * cnst39;
    const double C31378 = -(((C31317 * C32328) * cnst2) + (C34993 * C35057));
    const double cnst1318 =
        ((-(((C31378 * C32325) * cnst2) + ((C34577 * C35021) * cnst39))) * p) *
        cnst4;
    const double cnst1319 =
        (((C32463 - ((cnst1143 + (C31556 * C32380)) * cnst4)) - cnst1318) * p) *
        cnst4;
    const double cnst1320 =
        ((C32463 - (((C27280 * de) + (C28225 * C32380)) * cnst4)) - cnst1319) +
        C27280;
    gz[8] += cnst0 * (cnst1320 + (zCD * C28225));
    const double C28487 = -(((C28422 * C32328) * cnst2) + (C34993 * cnst1197));
    const double C27228 = (C32349 - ((cnst1052 + (C28843 * C32377)) * cnst4)) -
                          ((C28487 * p) * cnst4);
    const double C35296 = C29587 * cnst1;
    const double cnst1337 = (C32510 * q) * cnst157;
    const double C28435 =
        C35597 - (((C29233 * C32325) * cnst2) + (C34989 * cnst1337));
    const double C29602 =
        -(((C28435 * C32328) * cnst2) + ((C32543 * C35587) * cnst157));
    const double C35283 = C29602 * p;
    const double C27224 =
        (C35296 - ((C28856 * C32377) * cnst4)) - (C35283 * cnst4);
    const double cnst1346 = C29587 * de;
    const double cnst1356 =
        ((-(((cnst1346 + (C28624 * C32377)) + (C28843 * p)) * cnst4)) * cnst1) -
        (((C27224 * de) + (C27228 * C32377)) * cnst4);
    const double cnst1358 = C29602 * de;
    const double cnst1370 =
        (((C33097 * C34986) * cnst110) - ((C32547 * C32325) * cnst2)) -
        ((C33101 * C35021) * cnst39);
    const double C32787 = cnst1370 + ((C32517 - cnst1168) * cnst2);
    const double C28440 =
        ((C35062 - ((C28422 * C32325) * cnst2)) - (C34989 * cnst1197)) +
        ((C28439 - cnst1186) * cnst2);
    const double cnst1383 =
        ((-(((C28440 * C32328) * cnst2) + ((C32787 * C35025) * cnst39))) * p) *
        cnst4;
    const double cnst1385 =
        (((C32369 - ((cnst1358 + (C28487 * C32377)) * cnst4)) - cnst1383) * p) *
        cnst4;
    gx[0] +=
        cnst0 * ((((cnst1356 + C32348) - cnst1385) + C27224) + (xCD * C27228));
    const double C27309 = (C32356 - ((cnst1100 + (C28975 * C32377)) * cnst4)) -
                          ((C28532 * p) * cnst4);
    const double C35298 = C29631 * cnst1;
    const double C29646 =
        -(((C28435 * C32333) * cnst2) + ((C32543 * C35588) * cnst157));
    const double C35286 = C29646 * p;
    const double C27305 =
        (C35298 - ((C28988 * C32377) * cnst4)) - (C35286 * cnst4);
    const double cnst1402 = C29631 * de;
    const double cnst1412 =
        ((-(((cnst1402 + (C28809 * C32377)) + (C28975 * p)) * cnst4)) * cnst1) -
        (((C27305 * de) + (C27309 * C32377)) * cnst4);
    const double cnst1414 = C29646 * de;
    const double cnst1424 =
        ((-(((C28440 * C32333) * cnst2) + ((C32787 * C35026) * cnst39))) * p) *
        cnst4;
    const double cnst1426 =
        (((C32375 - ((cnst1414 + (C28532 * C32377)) * cnst4)) - cnst1424) * p) *
        cnst4;
    gx[27] +=
        cnst0 * ((((cnst1412 + C32355) - cnst1426) + C27305) + (xCD * C27309));
    const double C29892 = -(((C29876 * C32325) * cnst2) + (C34989 * C35050));
    const double C27731 = (C32410 - ((cnst1052 + (C30154 * C32378)) * cnst4)) -
                          ((C29892 * p) * cnst4);
    const double cnst1438 = C29233 * de;
    const double cnst1448 =
        ((-(((cnst1438 + (C29753 * C32378)) + (C30154 * p)) * cnst4)) * cnst1) -
        (((C27253 * de) + (C27731 * C32378)) * cnst4);
    const double cnst1450 = C29368 * de;
    const double C35078 = (C33112 * C34986) * cnst110;
    const double C33702 = ((C35078 - ((C33439 * C32328) * cnst2)) -
                           ((C33941 * C35025) * cnst39)) +
                          ((C33425 - cnst1240) * cnst2);
    const double C29938 =
        ((C35063 - ((C29876 * C32328) * cnst2)) - (C34993 * C35050)) +
        ((C29937 - cnst136) * cnst2);
    const double cnst1476 =
        ((-(((C29938 * C32325) * cnst2) + ((C33702 * C35021) * cnst39))) * p) *
        cnst4;
    const double cnst1477 =
        (((C32428 - ((cnst1450 + (C29892 * C32378)) * cnst4)) - cnst1476) * p) *
        cnst4;
    gy[4] +=
        cnst0 * ((((cnst1448 + C32407) - cnst1477) + C27253) + (yCD * C27731));
    const double C27887 = (C32415 - ((cnst1124 + (C30416 * C32378)) * cnst4)) -
                          ((C29985 * p) * cnst4);
    const double C31018 =
        -(((C28575 * C32333) * cnst2) + ((C32598 * C35588) * cnst157));
    const double C35288 = C31018 * p;
    const double C27415 =
        (C35298 - ((C29120 * C32378) * cnst4)) - (C35288 * cnst4);
    const double cnst1502 =
        ((-(((cnst1402 + (C30121 * C32378)) + (C30416 * p)) * cnst4)) * cnst1) -
        (((C27415 * de) + (C27887 * C32378)) * cnst4);
    const double cnst1504 = C31018 * de;
    const double cnst1514 =
        ((-(((C29938 * C32333) * cnst2) + ((C33702 * C35026) * cnst39))) * p) *
        cnst4;
    const double cnst1516 =
        (((C32435 - ((cnst1504 + (C29985 * C32378)) * cnst4)) - cnst1514) * p) *
        cnst4;
    gy[13] +=
        cnst0 * ((((cnst1502 + C32419) - cnst1516) + C27415) + (yCD * C27887));
    const double C31333 = -(((C31317 * C32325) * cnst2) + (C34989 * C35057));
    const double C28303 = (C32466 - ((cnst1100 + (C31587 * C32380)) * cnst4)) -
                          ((C31333 * p) * cnst4);
    const double cnst1536 =
        ((-(((cnst1438 + (C31055 * C32380)) + (C31587 * p)) * cnst4)) * cnst1) -
        (((C27361 * de) + (C28303 * C32380)) * cnst4);
    const double cnst1538 = C29485 * de;
    const double C34604 = ((C35079 - ((C34328 * C32333) * cnst2)) -
                           ((C34787 * C35026) * cnst39)) +
                          ((C34314 - cnst1062) * cnst2);
    const double C31424 =
        ((C35064 - ((C31317 * C32333) * cnst2)) - (C34995 * C35057)) +
        ((C31423 - cnst274) * cnst2);
    const double cnst1564 =
        ((-(((C31424 * C32325) * cnst2) + ((C34604 * C35021) * cnst39))) * p) *
        cnst4;
    const double cnst1565 =
        (((C32490 - ((cnst1538 + (C31333 * C32380)) * cnst4)) - cnst1564) * p) *
        cnst4;
    gz[35] +=
        cnst0 * ((((cnst1536 + C32470) - cnst1565) + C27361) + (zCD * C28303));
    const double C28381 = (C32464 - ((cnst1124 + (C31718 * C32380)) * cnst4)) -
                          ((C31378 * p) * cnst4);
    const double C30834 =
        -(((C28715 * C32328) * cnst2) + ((C32666 * C35587) * cnst157));
    const double C35290 = C30834 * p;
    const double C27442 =
        (C35296 - ((C29120 * C32380) * cnst4)) - (C35290 * cnst4);
    const double cnst1590 =
        ((-(((cnst1346 + (C31239 * C32380)) + (C31718 * p)) * cnst4)) * cnst1) -
        (((C27442 * de) + (C28381 * C32380)) * cnst4);
    const double cnst1592 = C30834 * de;
    const double cnst1603 =
        ((-(((C31424 * C32328) * cnst2) + ((C34604 * C35025) * cnst39))) * p) *
        cnst4;
    const double cnst1604 =
        (((C32491 - ((cnst1592 + (C31378 * C32380)) * cnst4)) - cnst1603) * p) *
        cnst4;
    gz[17] +=
        cnst0 * ((((cnst1590 + C32475) - cnst1604) + C27442) + (zCD * C28381));
    gz[33] += cnst0 * ((C27380 - C27305) + (xCD * C28303));
    gz[15] += cnst0 * ((xCD * C28381) - (C27386 - C27461));
    gz[6] += cnst0 * ((C27299 - C27224) + (xCD * C28225));
    gx[11] += cnst0 * ((zCD * C27390) - (C27442 - C28327));
    gy[30] += cnst0 * ((C27345 - C27305) + (xCD * C27809));
    gx[10] += cnst0 * ((yCD * C27390) - (C27415 - C27859));
    gy[3] += cnst0 * ((C27264 - C27224) + (xCD * C27731));
    gy[12] += cnst0 * ((xCD * C27887) - (C27386 - C27426));
    gz[34] += cnst0 * ((yCD * C28303) - (C27334 - C27851));
    gz[16] += cnst0 * ((C27929 - C27415) + (yCD * C28381));
    gx[1] += cnst0 * ((C27703 - C27253) + (yCD * C27228));
    const double cnst1622 = 0.5 * cnst0;
    const double C27548 =
        (cnst809 - ((C28562 * C32378) * cnst4)) - ((C28625 * p) * cnst4);
    const double cnst1638 = (C28562 - C35036) * cnst76;
    const double C29429 = (3 * cnst1638) - (((C28625 * C32328) * cnst2) +
                                            ((C32872 * C35025) * cnst39));
    const double cnst1647 = (((3 * C32337) - ((C28625 * C32378) * cnst4)) -
                             ((C29429 * p) * cnst4)) *
                            p;
    const double C27102 =
        (((C30153 * cnst4) - ((C27548 * C32378) * cnst4)) + C32337) -
        (cnst1647 * cnst4);
    const double C11807 = C27102 + (yCD * C27548);
    const double cnst1649 = cnst1622 * C11807;
    const double C27013 =
        (cnst667 - ((C29737 * C32377) * cnst4)) - ((C29754 * p) * cnst4);
    const double C32327 = C28422 * cnst1;
    const double C27021 = (C32327 - ((C27013 * C32378) * cnst4)) - C32379;
    const double C8477 = C27021 + (yCD * C27013);
    const double cnst1659 = cnst1622 * C8477;
    gx[40] += cnst1659 - cnst1649;
    gy[37] += cnst1659 - cnst1649;
    gx[28] += cnst0 * ((cnst1210 + C27781) + (yCD * C27309));
    gy[5] += cnst0 * ((cnst1271 + C28207) + (zCD * C27731));
    gy[14] += cnst0 * ((C28363 - C27442) + (zCD * C27887));
    const double C27965 = -(((C29737 * C32380) + C32394) * cnst4);
    const double C27539 = (C32390 - ((C27965 * C32380) * cnst4)) - cnst805;
    const double C10080 = C27539 + (zCD * C27965);
    const double cnst1670 = cnst1622 * C10080;
    const double C27601 =
        (cnst763 - ((C31178 * C32378) * cnst4)) - ((C31240 * p) * cnst4);
    const double C32396 = C29876 * cnst1;
    const double C27617 = (C32396 - ((C27601 * C32380) * cnst4)) - C32438;
    const double C13410 = C27617 + (zCD * C27601);
    const double cnst1680 = cnst1622 * C13410;
    gy[44] += cnst1670 - cnst1680;
    gz[41] += cnst1670 - cnst1680;
    const double C32036 = (3 * cnst971) - (((C31240 * C32328) * cnst2) +
                                           ((C34523 * C35025) * cnst39));
    const double cnst1699 = (((3 * C32452) - ((C31240 * C32378) * cnst4)) -
                             ((C32036 * p) * cnst4)) *
                            p;
    const double C28051 =
        (((C29969 * cnst4) - ((C27601 * C32378) * cnst4)) + C32452) -
        (cnst1699 * cnst4);
    const double C12053 = C28051 + (yCD * C27601);
    const double cnst1701 = cnst1622 * C12053;
    const double C27973 = (C32446 - ((C27965 * C32378) * cnst4)) - cnst982;
    const double C8723 = C27973 + (yCD * C27965);
    const double cnst1706 = cnst1622 * C8723;
    gz[40] += cnst1706 - cnst1701;
    gy[43] += cnst1706 - cnst1701;
    const double C28016 = -(((C28562 * C32380) + C32341) * cnst4);
    const double C28015 =
        (C32452 - ((C28016 * C32377) * cnst4)) -
        ((((C32452 - ((C31194 * C32377) * cnst4)) - C32495) * p) * cnst4);
    const double C10573 = C28015 + (xCD * C28016);
    const double cnst1718 = cnst1622 * C10573;
    const double C27040 =
        (cnst344 - ((C31039 * C32377) * cnst4)) - ((C31056 * p) * cnst4);
    const double C31861 =
        ((3 * (C31039 - cnst460)) * cnst76) -
        (((C31056 * C32325) * cnst2) + ((C34441 * C35021) * cnst39));
    const double cnst1744 = (((3 * C32446) - ((C31056 * C32377) * cnst4)) -
                             ((C31861 * p) * cnst4)) *
                            p;
    const double C27937 =
        (((C28471 * cnst4) - ((C27040 * C32377) * cnst4)) + C32446) -
        (cnst1744 * cnst4);
    const double C7243 = C27937 + (xCD * C27040);
    const double cnst1746 = cnst1622 * C7243;
    gz[36] += cnst1746 - cnst1718;
    gx[42] += cnst1746 - cnst1718;
    gx[2] += cnst0 * ((cnst1271 + C28171) + (zCD * C27228));
    gx[29] += cnst0 * ((C28249 - C27361) + (zCD * C27309));
    const double C27137 = (C32337 - ((C28016 * C32380) * cnst4)) - C32382;
    const double C13287 = C27137 + (zCD * C28016);
    const double cnst1753 = cnst1622 * C13287;
    const double C27056 = (C32327 - ((C27040 * C32380) * cnst4)) - C32381;
    const double C9957 = C27056 + (zCD * C27040);
    const double cnst1758 = cnst1622 * C9957;
    gx[44] += cnst1758 - cnst1753;
    gz[38] += cnst1758 - cnst1753;
    const double cnst1759 = C28575 * de;
    const double C28069 =
        -(((cnst1759 + (C31178 * C32380)) + (C31287 * p)) * cnst4);
    const double cnst1767 = ((C28575 * C32380) + C35288) * cnst4;
    const double C27118 = -cnst1767;
    const double C35113 = (C31317 - C35057) * cnst76;
    const double C32488 = (C35113 - (((C31378 * C32328) * cnst2) +
                                     ((C34577 * C35025) * cnst39))) *
                          p;
    const double C32457 = ((C32452 - ((cnst1504 + (C31287 * C32380)) * cnst4)) -
                           (C32488 * cnst4)) *
                          p;
    const double C28085 =
        (C32452 - (((C27118 * de) + (C28069 * C32380)) * cnst4)) -
        (C32457 * cnst4);
    const double C13533 = (C28085 + C27118) + (zCD * C28069);
    const double cnst1784 = C28435 * de;
    const double C27991 =
        -(((cnst1784 + (C31039 * C32380)) + (C31148 * p)) * cnst4);
    const double cnst1792 = ((C28435 * C32380) + C35286) * cnst4;
    const double C27037 = -cnst1792;
    const double cnst1807 =
        (-(((C34328 * C32325) * cnst2) + ((C34787 * C35021) * cnst39))) *
        C35021;
    const double C32496 =
        ((C35113 - (((C31333 * C32325) * cnst2) + (cnst1807 * cnst39))) * p) *
        cnst4;
    const double C32493 =
        (((C32446 - ((cnst1414 + (C31148 * C32380)) * cnst4)) - C32496) * p) *
        cnst4;
    const double cnst1812 =
        ((C32446 - (((C27037 * de) + (C27991 * C32380)) * cnst4)) - C32493) +
        C27037;
    const double C10203 = cnst1812 + (zCD * C27991);
    gz[44] += (cnst1622 * C10203) - (cnst1622 * C13533);
    const double C30559 =
        ((3 * (C29737 - cnst594)) * cnst76) -
        (((C29754 * C32325) * cnst2) + ((C33619 * C35021) * cnst39));
    const double cnst1834 = (((3 * C32390) - ((C29754 * C32377) * cnst4)) -
                             ((C30559 * p) * cnst4)) *
                            p;
    const double C27469 =
        (((C28455 * cnst4) - ((C27013 * C32377) * cnst4)) + C32390) -
        (cnst1834 * cnst4);
    const double C7120 = C27469 + (xCD * C27013);
    const double cnst1836 = cnst1622 * C7120;
    const double C30730 =
        ((C29587 - cnst1049) * cnst2) -
        (((C28575 * C32328) * cnst2) + ((C32598 * C35587) * cnst157));
    const double C27091 = ((C29587 * cnst4) - ((C28575 * C32378) * cnst4)) -
                          ((C30730 * p) * cnst4);
    const double cnst1851 = C27091 * de;
    const double cnst1855 = ((cnst1851 + (C27548 * C32377)) + cnst706) * cnst4;
    const double C10450 = (C27091 - cnst1855) + (xCD * C27548);
    const double cnst1856 = cnst1622 * C10450;
    gy[36] += cnst1836 - cnst1856;
    gx[39] += cnst1836 - cnst1856;
    const double C27066 = -(((cnst1759 + (C28562 * C32377)) + C32338) * cnst4);
    const double C10697 = (yCD * C27066) - cnst1855;
    const double C26985 =
        ((C28439 * cnst4) - ((cnst1784 + (C28422 * C32377)) * cnst4)) -
        ((C28440 * p) * cnst4);
    const double cnst1873 = ((C28435 * C32378) + C35283) * cnst4;
    const double C7367 = (cnst1873 + C27469) + (yCD * C26985);
    gx[37] += (cnst1622 * C7367) - (cnst1622 * C10697);
    const double C27575 =
        ((C29937 * cnst4) - ((cnst1759 + (C29876 * C32378)) * cnst4)) -
        ((C29938 * p) * cnst4);
    const double C27062 = -(((C28575 * C32377) + C35287) * cnst4);
    const double C11560 = (xCD * C27575) - (C27062 - C27102);
    const double C27497 =
        -(((cnst1784 + (C29737 * C32378)) + (C29801 * p)) * cnst4);
    const double C29249 =
        ((C29233 - cnst1337) * cnst2) -
        (((C28435 * C32325) * cnst2) + ((C32543 * C35586) * cnst157));
    const double C26981 = ((C29233 * cnst4) - ((C28435 * C32377) * cnst4)) -
                          ((C29249 * p) * cnst4);
    const double C8230 = (C27021 - C26981) + (xCD * C27497);
    gy[39] += (cnst1622 * C8230) - (cnst1622 * C11560);
    const double C27566 =
        ((C31455 * cnst4) - ((C28016 * C32378) * cnst4)) -
        (((-(((C28625 * C32380) + C32372) * cnst4)) * p) * cnst4);
    const double C11190 = C27566 + (zCD * C27548);
    const double C27030 =
        ((C31071 * cnst4) - ((C27965 * C32377) * cnst4)) -
        (((-(((C29754 * C32380) + C32424) * cnst4)) * p) * cnst4);
    const double C8847 = C27030 + (zCD * C27013);
    const double res9 = (cnst1622 * C8847) - (cnst1622 * C11190);
    gx[41] += res9;
    gy[38] += res9;
    const double C12670 = C27566 + (xCD * C27601);
    const double C8353 = C27030 + (xCD * C27965);
    const double res10 = (cnst1622 * C8353) - (cnst1622 * C12670);
    gz[39] += res10;
    gy[42] += res10;
    const double C10943 = C27566 + (yCD * C28016);
    const double C9587 = C27030 + (yCD * C27040);
    const double res11 = (cnst1622 * C9587) - (cnst1622 * C10943);
    gz[37] += res11;
    gx[43] += res11;
    const double C27010 = -cnst1873;
    const double C9833 = (yCD * C27991) - (C27010 - C27539);
    const double C13163 = (C27617 - C27091) + (yCD * C28069);
    gz[43] += (cnst1622 * C9833) - (cnst1622 * C13163);
    const double C12300 = (cnst1767 + C28051) + (zCD * C27575);
    const double C8970 = (zCD * C27497) - (C27037 - C27973);
    gy[41] += (cnst1622 * C8970) - (cnst1622 * C12300);
    const double C11067 = (zCD * C27066) - (C27118 - C28015);
    const double C7737 = (cnst1792 + C27937) + (zCD * C26985);
    gx[38] += (cnst1622 * C7737) - (cnst1622 * C11067);
    const double C12793 = (xCD * C28069) - (C27062 - C27137);
    const double C9463 = (C27056 - C26981) + (xCD * C27991);
    gz[42] += (cnst1622 * C9463) - (cnst1622 * C12793);
    const double cnst1972 = ((C35078 - ((C32602 * C32325) * cnst2)) -
                             ((C33116 * C35021) * cnst39)) *
                            C35021;
    const double cnst1979 =
        (-(((C32598 * C32325) * cnst2) + ((C33112 * C35586) * cnst157))) *
        C34986;
    const double cnst1984 =
        ((cnst1979 * cnst110) - ((C28579 * C32325) * cnst2)) -
        (cnst1972 * cnst39);
    const double C28563 = (C32337 - ((cnst1450 + (C28579 * C32377)) * cnst4)) -
                          (((cnst1984 + cnst1638) * p) * cnst4);
    const double C27065 =
        (C32337 - (((C27062 * de) + (C27066 * C32377)) * cnst4)) -
        ((C28563 * p) * cnst4);
    const double C10327 = (C27065 + C27062) + (xCD * C27066);
    const double cnst1995 =
        ((C32361 - ((cnst1438 + (C28439 * C32377)) * cnst4)) -
         (C34991 * C32327)) *
        cnst4;
    const double C29253 = ((C35069 - ((C28440 * C32325) * cnst2)) -
                           ((C32787 * C35021) * cnst39)) +
                          ((3 * (C28422 - cnst1197)) * cnst76);
    const double C28423 =
        ((3 * C32327) - (((C29249 * de) + (C28440 * C32377)) * cnst4)) -
        ((C29253 * p) * cnst4);
    const double C26984 =
        ((cnst1995 - (((C26981 * de) + (C26985 * C32377)) * cnst4)) + C32327) -
        ((C28423 * p) * cnst4);
    const double C6998 = (C26984 + C26981) + (xCD * C26985);
    gx[36] += (cnst1622 * C6998) - (cnst1622 * C10327);
    const double cnst2033 = (C29876 - C35050) * cnst76;
    const double cnst2039 =
        (-(((C33439 * C32325) * cnst2) + ((C33941 * C35021) * cnst39))) *
        C35021;
    const double C32439 =
        ((cnst2033 - (((C29892 * C32325) * cnst2) + (cnst2039 * cnst39))) * p) *
        cnst4;
    const double C32436 =
        (((C32390 - ((cnst1358 + (C29801 * C32378)) * cnst4)) - C32439) * p) *
        cnst4;
    const double cnst2044 =
        ((C32390 - (((C27010 * de) + (C27497 * C32378)) * cnst4)) - C32436) +
        C27010;
    const double C8600 = cnst2044 + (yCD * C27497);
    const double cnst2052 =
        ((C32420 - ((cnst1346 + (C29937 * C32378)) * cnst4)) -
         (C34991 * C32396)) *
        cnst4;
    const double C30735 = ((C35072 - ((C29938 * C32328) * cnst2)) -
                           ((C33702 * C35025) * cnst39)) +
                          (3 * cnst2033);
    const double C29954 =
        ((3 * C32396) - (((C30730 * de) + (C29938 * C32378)) * cnst4)) -
        ((C30735 * p) * cnst4);
    const double C27583 =
        ((cnst2052 - ((cnst1851 + (C27575 * C32378)) * cnst4)) + C32396) -
        ((C29954 * p) * cnst4);
    const double C11930 = (C27583 + C27091) + (yCD * C27575);
    gy[40] += (cnst1622 * C8600) - (cnst1622 * C11930);
    const double C28121 =
        (cnst784 - ((C30015 * C32380) * cnst4)) - ((C30122 * p) * cnst4);
    const double C30881 = (3 * C35109) - (((C30122 * C32333) * cnst2) +
                                          ((C33783 * C35026) * cnst39));
    const double cnst2100 = (((3 * C32402) - ((C30122 * C32380) * cnst4)) -
                             ((C30881 * p) * cnst4)) *
                            p;
    const double C27695 =
        (((C31617 * cnst4) - ((C28121 * C32380) * cnst4)) + C32402) -
        (cnst2100 * cnst4);
    const double C16740 = C27695 + (zCD * C28121);
    const double cnst2105 = (-(0.5 * C10080)) - (0.5 * C13410);
    gy[26] += cnst2105 + C16740;
    gz[23] += C16740 + cnst2105;
    const double C27626 = -(((C28702 * C32378) + C32346) * cnst4);
    const double C27625 =
        (C32402 - ((C27626 * C32377) * cnst4)) -
        ((((C32402 - ((C30031 * C32377) * cnst4)) - C32440) * p) * cnst4);
    const double C13780 = C27625 + (xCD * C27626);
    const double cnst2121 = (-(0.5 * C7120)) - (0.5 * C10450);
    gy[18] += cnst2121 + C13780;
    gx[21] += C13780 + cnst2121;
    const double C27183 =
        (C32343 - ((C27626 * C32378) * cnst4)) -
        ((((C32343 - ((C28764 * C32378) * cnst4)) - C32385) * p) * cnst4);
    const double C15137 = C27183 + (yCD * C27626);
    const double cnst2134 = (-(0.5 * C8477)) - (0.5 * C11807);
    gx[22] += cnst2134 + C15137;
    gy[19] += C15137 + cnst2134;
    const double C32176 =
        ((C29631 - cnst1097) * cnst2) -
        (((C28715 * C32333) * cnst2) + ((C32666 * C35588) * cnst157));
    const double C27199 = ((C29631 * cnst4) - ((C28715 * C32380) * cnst4)) -
                          ((C32176 * p) * cnst4);
    const double cnst2149 = C27199 * de;
    const double cnst2153 = ((cnst2149 + (C28121 * C32378)) + cnst781) * cnst4;
    const double C15383 = (C27199 - cnst2153) + (yCD * C28121);
    const double cnst2157 = (-(0.5 * C8723)) - (0.5 * C12053);
    gz[22] += cnst2157 + C15383;
    gy[25] += C15383 + cnst2157;
    const double C28094 =
        (cnst548 - ((C28702 * C32380) * cnst4)) - ((C28810 * p) * cnst4);
    const double cnst2167 = ((cnst2149 + (C28094 * C32377)) + cnst408) * cnst4;
    const double C13903 = (C27199 - cnst2167) + (xCD * C28094);
    const double cnst2171 = (-(0.5 * C7243)) - (0.5 * C10573);
    gz[18] += cnst2171 + C13903;
    gx[24] += C13903 + cnst2171;
    const double C29575 = (3 * C35097) - (((C28810 * C32333) * cnst2) +
                                          ((C32956 * C35026) * cnst39));
    const double cnst2190 = (((3 * C32343) - ((C28810 * C32380) * cnst4)) -
                             ((C29575 * p) * cnst4)) *
                            p;
    const double C27218 =
        (((C31586 * cnst4) - ((C28094 * C32380) * cnst4)) + C32343) -
        (cnst2190 * cnst4);
    const double C16617 = C27218 + (zCD * C28094);
    const double cnst2195 = (-(0.5 * C9957)) - (0.5 * C13287);
    gx[26] += cnst2195 + C16617;
    gz[20] += C16617 + cnst2195;
    const double cnst2197 = C28715 * de;
    const double C28147 =
        ((C31423 * cnst4) - ((cnst2197 + (C31317 * C32380)) * cnst4)) -
        ((C31424 * p) * cnst4);
    const double C32458 = C31317 * cnst1;
    const double cnst2210 =
        ((C32476 - ((cnst1402 + (C31423 * C32380)) * cnst4)) -
         (C34991 * C32458)) *
        cnst4;
    const double C32182 = ((C35074 - ((C31424 * C32333) * cnst2)) -
                           ((C34604 * C35026) * cnst39)) +
                          (3 * C35113);
    const double C31440 =
        ((3 * C32458) - (((C32176 * de) + (C31424 * C32380)) * cnst4)) -
        ((C32182 * p) * cnst4);
    const double C28163 =
        ((cnst2210 - ((cnst2149 + (C28147 * C32380)) * cnst4)) + C32458) -
        ((C31440 * p) * cnst4);
    gz[26] += ((-(0.5 * C10203)) - (0.5 * C13533)) +
              ((C28163 + C27199) + (zCD * C28147));
    const double C27653 = -(((cnst2197 + (C30015 * C32378)) + C32405) * cnst4);
    const double C27172 = -(((C28715 * C32378) + C35290) * cnst4);
    const double C30779 = ((C35073 - ((C30076 * C32328) * cnst2)) -
                           ((C33756 * C35025) * cnst39)) +
                          C35109;
    const double C30091 = (C32402 - ((cnst1592 + (C30076 * C32378)) * cnst4)) -
                          ((C30779 * p) * cnst4);
    const double C27661 =
        (C32402 - (((C27172 * de) + (C27653 * C32378)) * cnst4)) -
        ((C30091 * p) * cnst4);
    gy[22] += ((-(0.5 * C8600)) - (0.5 * C11930)) +
              ((C27661 + C27172) + (yCD * C27653));
    gz[25] += ((-(0.5 * C9833)) - (0.5 * C13163)) +
              ((yCD * C28147) - (C27172 - C27695));
    const double C27147 = -(((cnst2197 + (C28702 * C32377)) + C32344) * cnst4);
    gx[19] += ((-(0.5 * C7367)) - (0.5 * C10697)) +
              ((yCD * C27147) - (C27172 - C27625));
    const double C27143 = -(((C28715 * C32377) + C35289) * cnst4);
    gy[21] += ((-(0.5 * C8230)) - (0.5 * C11560)) +
              ((xCD * C27653) - (C27143 - C27183));
    const double C28103 = -(((C28094 * C32378) + C32347) * cnst4);
    const double res12 =
        ((-(0.5 * C8847)) - (0.5 * C11190)) + (C28103 + (zCD * C27626));
    gy[20] += res12;
    gx[23] += res12;
    const double res13 =
        ((-(0.5 * C8353)) - (0.5 * C12670)) + (C28103 + (xCD * C28121));
    gz[21] += res13;
    gy[24] += res13;
    const double res14 =
        ((-(0.5 * C9587)) - (0.5 * C10943)) + (C28103 + (yCD * C28094));
    gz[19] += res14;
    gx[25] += res14;
    gy[23] += ((-(0.5 * C8970)) - (0.5 * C12300)) + ((zCD * C27653) - cnst2153);
    gx[20] += ((-(0.5 * C7737)) - (0.5 * C11067)) + ((zCD * C27147) - cnst2167);
    gz[24] += ((-(0.5 * C9463)) - (0.5 * C12793)) +
              ((xCD * C28147) - (C27143 - C27218));
    const double cnst2342 = ((C35079 - ((C32670 * C32325) * cnst2)) -
                             ((C33144 * C35021) * cnst39)) *
                            C35021;
    const double cnst2349 =
        (-(((C32666 * C32325) * cnst2) + ((C33140 * C35586) * cnst157))) *
        C34986;
    const double cnst2354 =
        ((cnst2349 * cnst110) - ((C28719 * C32325) * cnst2)) -
        (cnst2342 * cnst39);
    const double C28703 = (C32343 - ((cnst1538 + (C28719 * C32377)) * cnst4)) -
                          (((cnst2354 + C35097) * p) * cnst4);
    const double C27146 =
        (C32343 - (((C27143 * de) + (C27147 * C32377)) * cnst4)) -
        ((C28703 * p) * cnst4);
    gx[18] += ((-(0.5 * C6998)) - (0.5 * C10327)) +
              ((C27146 + C27143) + (xCD * C27147));
}
