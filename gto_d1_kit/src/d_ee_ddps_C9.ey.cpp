/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2210_3(const double ae,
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
    const double xAB = xA - xB;
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst1 = 1 / p;
    const double C87318 = be * xAB;
    const double C87536 = p * q;
    const double C87537 = p + q;
    const double cnst2 = 1 / (C87536 * (std::sqrt(C87537)));
    const double C91910 = std::pow(Pi, 2.5);
    const double C91973 = 4 * C91910;
    const double cnst3 = 1 / q;
    const double yCD = yC - yD;
    const double C91908 = bs[0];
    const double C91909 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C91909 * cnst3) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double yAB = yA - yB;
    const double cnst16 =
        -(((ae * be) * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double C92038 = kcd * (kab * C91909);
    const double C92083 = C91908 * C92038;
    const double cnst19 = 1 / (q * C87537);
    const double C91897 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst3);
    const double C91905 = bs[1];
    const double C91889 = C87536 * ce;
    const double C92037 = kcd * (kab * C91889);
    const double C92082 = C91905 * C92037;
    const double C89060 =
        ((((C91897 * C92082) * cnst19) - ((yCD * C92083) * cnst3)) * C91973) *
        cnst2;
    const double C91892 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst3);
    const double cnst38 = 1 / (C87537 * p);
    const double C92085 = C91905 * C92038;
    const double C91912 = bs[2];
    const double C92084 = C91912 * C92037;
    const double C89061 =
        ((((C91897 * C92084) * cnst19) - ((yCD * C92085) * cnst3)) * C91973) *
        cnst2;
    const double C91989 = (C89061 * C87536) * cnst38;
    const double C84647 = -(((C89060 * C87318) * cnst1) + (C91892 * C91989));
    const double C87441 = C84647 * cnst0;
    const double C87321 = be * yAB;
    const double cnst47 = 2 * ((C91910 * kab) * kcd);
    const double C92156 = (cnst47 * C91908) * cnst2;
    const double cnst51 = 1 / C87537;
    const double C87599 = (cnst47 * C91905) * cnst2;
    const double C92666 = (C87599 * q) * cnst51;
    const double C92211 = -(((C92156 * C87321) * cnst1) + (C91897 * C92666));
    const double C88320 = (cnst47 * C91912) * cnst2;
    const double C92671 = (C88320 * q) * cnst51;
    const double C87735 = -(((C87599 * C87321) * cnst1) + (C91897 * C92671));
    const double cnst63 = (C87735 * q) * cnst51;
    const double cnst66 =
        (-(((C92211 * C87318) * cnst1) + (C91892 * cnst63))) * de;
    const double C87367 = C87321 + (de * yCD);
    const double cnst68 = 1 / (C87537 * C87536);
    const double C92017 = (C87599 * C91889) * cnst68;
    const double C85105 =
        (C92017 - ((C89060 * C87321) * cnst1)) - (C91897 * C91989);
    const double C92088 = C91912 * C92038;
    const double C91915 = bs[3];
    const double C92087 = C91915 * C92037;
    const double C89765 =
        ((((C91897 * C92087) * cnst19) - ((yCD * C92088) * cnst3)) * C91973) *
        cnst2;
    const double C91995 = (C89765 * C87536) * cnst38;
    const double C92034 = (C88320 * C91889) * cnst68;
    const double C89209 =
        (C92034 - ((C89061 * C87321) * cnst1)) - (C91897 * C91995);
    const double cnst85 = (C89209 * C87536) * cnst38;
    const double C84769 = -(((C85105 * C87318) * cnst1) + (C91892 * cnst85));
    const double C91893 = 2 * p;
    const double cnst92 = 1 / C91893;
    const double C92097 = (C89060 - C91989) * cnst92;
    const double C92020 = (C87735 * C91889) * cnst68;
    const double C85061 =
        ((C92020 - ((C85105 * C87321) * cnst1)) - (C91897 * cnst85)) + C92097;
    const double C92102 = (C89061 - C91995) * cnst92;
    const double C92091 = C91915 * C92038;
    const double C91917 = bs[4];
    const double C92090 = C91917 * C92037;
    const double C90153 =
        ((((C91897 * C92090) * cnst19) - ((yCD * C92091) * cnst3)) * C91973) *
        cnst2;
    const double C91999 = (C90153 * C87536) * cnst38;
    const double C88692 = (cnst47 * C91915) * cnst2;
    const double C92045 = (C88692 * C91889) * cnst68;
    const double C89836 =
        (C92045 - ((C89765 * C87321) * cnst1)) - (C91897 * C91999);
    const double cnst112 = (C89836 * C87536) * cnst38;
    const double C92676 = (C88692 * q) * cnst51;
    const double C89831 = -(((C88320 * C87321) * cnst1) + (C91897 * C92676));
    const double cnst123 =
        (((C89831 * C91889) * cnst68) - ((C89209 * C87321) * cnst1)) -
        (C91897 * cnst112);
    const double C89166 = cnst123 + C92102;
    const double C91990 = (C89166 * C87536) * cnst38;
    const double C84752 = -(((C85061 * C87318) * cnst1) + (C91892 * C91990));
    const double C81003 = (C87441 - ((cnst66 + (C84769 * C87367)) * cnst3)) -
                          ((C84752 * p) * cnst3);
    const double C87326 = be * zAB;
    const double C91899 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst3);
    const double C85530 = -(((C89060 * C87326) * cnst1) + (C91899 * C91989));
    const double C89309 = -(((C89061 * C87326) * cnst1) + (C91899 * C91995));
    const double cnst145 = (C89309 * C87536) * cnst38;
    const double C84860 = -(((C85530 * C87318) * cnst1) + (C91892 * cnst145));
    const double C92266 = -(((C92156 * C87326) * cnst1) + (C91899 * C92666));
    const double C87838 = -(((C87599 * C87326) * cnst1) + (C91899 * C92671));
    const double cnst160 = (C87838 * q) * cnst51;
    const double C84568 = -(((C92266 * C87321) * cnst1) + (C91897 * cnst160));
    const double C92665 = C91892 * q;
    const double C90035 = -(((C88320 * C87326) * cnst1) + (C91899 * C92676));
    const double cnst172 = (C90035 * q) * cnst51;
    const double C87896 = -(((C87838 * C87321) * cnst1) + (C91897 * cnst172));
    const double cnst178 =
        (-(((C84568 * C87318) * cnst1) + ((C87896 * C92665) * cnst51))) * de;
    const double C91944 = C91892 * C87536;
    const double C89944 = -(((C89765 * C87326) * cnst1) + (C91899 * C91999));
    const double cnst184 = (C89944 * C87536) * cnst38;
    const double C92062 = (C90035 * C91889) * cnst68;
    const double cnst190 =
        (((C92062 - ((C89309 * C87321) * cnst1)) - (C91897 * cnst184)) *
         C91944) *
        cnst38;
    const double C92024 = (C87838 * C91889) * cnst68;
    const double C85286 =
        (C92024 - ((C85530 * C87321) * cnst1)) - (C91897 * cnst145);
    const double C85018 = -(((C85286 * C87318) * cnst1) + cnst190);
    const double C92104 = (C89765 - C91999) * cnst92;
    const double C92094 = C91917 * C92038;
    const double C91919 = bs[5];
    const double C92093 = C91919 * C92037;
    const double C90324 =
        ((((C91897 * C92093) * cnst19) - ((yCD * C92094) * cnst3)) * C91973) *
        cnst2;
    const double C92000 = (C90324 * C87536) * cnst38;
    const double C88874 = (cnst47 * C91917) * cnst2;
    const double C92049 = (C88874 * C91889) * cnst68;
    const double C90209 =
        (C92049 - ((C90153 * C87321) * cnst1)) - (C91897 * C92000);
    const double cnst216 = (C90209 * C87536) * cnst38;
    const double C92677 = (C88874 * q) * cnst51;
    const double C90204 = -(((C88692 * C87321) * cnst1) + (C91897 * C92677));
    const double cnst227 =
        (((C90204 * C91889) * cnst68) - ((C89836 * C87321) * cnst1)) -
        (C91897 * cnst216);
    const double C89850 = cnst227 + C92104;
    const double C91996 = (C89850 * C87536) * cnst38;
    const double cnst231 =
        ((-(((C89166 * C87326) * cnst1) + (C91899 * C91996))) * C91944) *
        cnst38;
    const double C85136 = -(((C85061 * C87326) * cnst1) + (C91899 * C91990));
    const double C85121 = -(((C85136 * C87318) * cnst1) + cnst231);
    const double C81062 =
        ((C84860 * cnst0) - ((cnst178 + (C85018 * C87367)) * cnst3)) -
        ((C85121 * p) * cnst3);
    const double C79968 = C81062 + (zAB * C81003);
    const double C89017 = -(((C89061 * C87318) * cnst1) + (C91892 * C91995));
    const double cnst248 = (C89017 * C87536) * cnst38;
    const double C84632 =
        C92097 - (((C84647 * C87318) * cnst1) + (C91892 * cnst248));
    const double C87403 = C84632 * cnst0;
    const double C92687 = (C92156 - C92666) * cnst92;
    const double C92149 = -(((C92156 * C87318) * cnst1) + (C91892 * C92666));
    const double C87583 = -(((C87599 * C87318) * cnst1) + (C91892 * C92671));
    const double cnst262 = (C87583 * q) * cnst51;
    const double C83257 =
        C92687 - (((C92149 * C87318) * cnst1) + (C91892 * cnst262));
    const double C92689 = (C87599 - C92671) * cnst92;
    const double C88304 = -(((C88320 * C87318) * cnst1) + (C91892 * C92676));
    const double cnst274 = (C88304 * q) * cnst51;
    const double C87534 =
        C92689 - (((C87583 * C87318) * cnst1) + (C91892 * cnst274));
    const double cnst278 = (C87534 * q) * cnst51;
    const double cnst281 =
        (-(((C83257 * C87321) * cnst1) + (C91897 * cnst278))) * de;
    const double C89779 = -(((C89765 * C87318) * cnst1) + (C91892 * C91999));
    const double cnst289 = (C89779 * C87536) * cnst38;
    const double C89018 =
        C92102 - (((C89017 * C87318) * cnst1) + (C91892 * cnst289));
    const double cnst293 = (C89018 * C87536) * cnst38;
    const double C92012 = (C87534 * C91889) * cnst68;
    const double C84692 =
        (C92012 - ((C84632 * C87321) * cnst1)) - (C91897 * cnst293);
    const double cnst302 = (C85061 - C91990) * cnst92;
    const double C89180 = -(((C89166 * C87318) * cnst1) + (C91892 * C91996));
    const double C84753 =
        cnst302 - (((C84752 * C87318) * cnst1) + ((C89180 * C91944) * cnst38));
    const double C80401 = (C87403 - ((cnst281 + (C84692 * C87367)) * cnst3)) -
                          ((C84753 * p) * cnst3);
    const double C84737 = -(((C84632 * C87326) * cnst1) + (C91899 * cnst293));
    const double cnst317 = C84737 * cnst0;
    const double C83474 = -(((C83257 * C87326) * cnst1) + (C91899 * cnst278));
    const double C92668 = C91897 * q;
    const double C92691 = (C88320 - C92676) * cnst92;
    const double C88714 = -(((C88692 * C87318) * cnst1) + (C91892 * C92677));
    const double cnst333 = (C88714 * q) * cnst51;
    const double C88334 =
        C92691 - (((C88304 * C87318) * cnst1) + (C91892 * cnst333));
    const double cnst337 = (C88334 * q) * cnst51;
    const double C89248 = -(((C87534 * C87326) * cnst1) + (C91899 * cnst337));
    const double cnst343 =
        (-(((C83474 * C87321) * cnst1) + ((C89248 * C92668) * cnst51))) * de;
    const double C91950 = C91897 * C87536;
    const double C90167 = -(((C90153 * C87318) * cnst1) + (C91892 * C92000));
    const double cnst353 = (C90167 * C87536) * cnst38;
    const double C89793 =
        C92104 - (((C89779 * C87318) * cnst1) + (C91892 * cnst353));
    const double cnst357 = (C89793 * C87536) * cnst38;
    const double cnst361 =
        ((-(((C89018 * C87326) * cnst1) + (C91899 * cnst357))) * C91950) *
        cnst38;
    const double C84828 =
        (((C89248 * C91889) * cnst68) - ((C84737 * C87321) * cnst1)) - cnst361;
    const double C91951 = C91899 * C87536;
    const double cnst371 = (C89166 - C91996) * cnst92;
    const double C92105 = (C90153 - C92000) * cnst92;
    const double C92096 = C91919 * C92038;
    const double C92095 = (bs[6]) * C92037;
    const double C90414 =
        ((((C91897 * C92095) * cnst19) - ((yCD * C92096) * cnst3)) * C91973) *
        cnst2;
    const double C88965 = (cnst47 * C91919) * cnst2;
    const double C92051 = (C88965 * C91889) * cnst68;
    const double cnst384 = ((C92051 - ((C90324 * C87321) * cnst1)) -
                            ((C90414 * C91950) * cnst38)) *
                           C91950;
    const double C90361 =
        -(((C88874 * C87321) * cnst1) + ((C88965 * C92668) * cnst51));
    const double cnst396 =
        (((C90361 * C91889) * cnst68) - ((C90209 * C87321) * cnst1)) -
        (cnst384 * cnst38);
    const double C90223 = cnst396 + C92105;
    const double cnst402 =
        (-(((C89850 * C87318) * cnst1) + ((C90223 * C91944) * cnst38))) *
        C91944;
    const double cnst408 =
        ((cnst371 - (((C89180 * C87318) * cnst1) + (cnst402 * cnst38))) *
         C91951) *
        cnst38;
    const double C80536 =
        (cnst317 - ((cnst343 + (C84828 * C87367)) * cnst3)) -
        (((-(((C84753 * C87326) * cnst1) + cnst408)) * p) * cnst3);
    const double C79585 = C80536 + (zAB * C80401);
    gy[10] += 3 * (C79585 + (xAB * C79968));
    const double cnst416 =
        (-(((C92266 * C87318) * cnst1) + (C91892 * cnst160))) * de;
    const double C81114 =
        -(((cnst416 + (C84860 * C87367)) + (C85018 * p)) * cnst3);
    const double C80085 = C81062 + (yAB * C81114);
    const double cnst423 = C83474 * de;
    const double C80449 =
        -(((cnst423 + (C84737 * C87367)) + (C84828 * p)) * cnst3);
    gy[46] += 3 * ((C80536 + (yAB * C80449)) + (xAB * C80085));
    const double C87368 = C87326 + (de * zCD);
    const double C90505 =
        ((((C91899 * C92082) * cnst19) - ((zCD * C92083) * cnst3)) * C91973) *
        cnst2;
    const double C90506 =
        ((((C91899 * C92084) * cnst19) - ((zCD * C92085) * cnst3)) * C91973) *
        cnst2;
    const double C92002 = (C90506 * C87536) * cnst38;
    const double C86463 = -(((C90505 * C87321) * cnst1) + (C91897 * C92002));
    const double C91207 =
        ((((C91899 * C92087) * cnst19) - ((zCD * C92088) * cnst3)) * C91973) *
        cnst2;
    const double C92007 = (C91207 * C87536) * cnst38;
    const double C90653 = -(((C90506 * C87321) * cnst1) + (C91897 * C92007));
    const double cnst458 = (C90653 * C87536) * cnst38;
    const double C86127 = -(((C86463 * C87318) * cnst1) + (C91892 * cnst458));
    const double C90753 =
        (C92034 - ((C90506 * C87326) * cnst1)) - (C91899 * C92007);
    const double C91592 =
        ((((C91899 * C92090) * cnst19) - ((zCD * C92091) * cnst3)) * C91973) *
        cnst2;
    const double C92010 = (C91592 * C87536) * cnst38;
    const double C91385 =
        (C92045 - ((C91207 * C87326) * cnst1)) - (C91899 * C92010);
    const double cnst480 = (C91385 * C87536) * cnst38;
    const double cnst484 =
        ((-(((C90753 * C87321) * cnst1) + (C91897 * cnst480))) * C91944) *
        cnst38;
    const double C86888 =
        (C92017 - ((C90505 * C87326) * cnst1)) - (C91899 * C92002);
    const double cnst492 = (C90753 * C87536) * cnst38;
    const double C86644 = -(((C86888 * C87321) * cnst1) + (C91897 * cnst492));
    const double C86376 = -(((C86644 * C87318) * cnst1) + cnst484);
    const double C82899 =
        -(((cnst66 + (C86127 * C87368)) + (C86376 * p)) * cnst3);
    const double C92111 = (C90506 - C92007) * cnst92;
    const double C90711 =
        ((C92062 - ((C90753 * C87326) * cnst1)) - (C91899 * cnst480)) + C92111;
    const double C92113 = (C91207 - C92010) * cnst92;
    const double C91763 =
        ((((C91899 * C92093) * cnst19) - ((zCD * C92094) * cnst3)) * C91973) *
        cnst2;
    const double C92011 = (C91763 * C87536) * cnst38;
    const double C91702 =
        (C92049 - ((C91592 * C87326) * cnst1)) - (C91899 * C92011);
    const double cnst524 = (C91702 * C87536) * cnst38;
    const double C91696 = -(((C88692 * C87326) * cnst1) + (C91899 * C92677));
    const double cnst535 =
        (((C91696 * C91889) * cnst68) - ((C91385 * C87326) * cnst1)) -
        (C91899 * cnst524);
    const double C91399 = cnst535 + C92113;
    const double C92009 = (C91399 * C87536) * cnst38;
    const double C90968 = -(((C90711 * C87321) * cnst1) + (C91897 * C92009));
    const double C92106 = (C90505 - C92002) * cnst92;
    const double C86815 =
        ((C92024 - ((C86888 * C87326) * cnst1)) - (C91899 * cnst492)) + C92106;
    const double C92005 = (C90711 * C87536) * cnst38;
    const double C86628 = -(((C86815 * C87321) * cnst1) + (C91897 * C92005));
    const double C86844 =
        -(((C86628 * C87318) * cnst1) + ((C90968 * C91944) * cnst38));
    const double C82958 =
        ((C86127 * cnst0) - ((cnst178 + (C86376 * C87368)) * cnst3)) -
        ((C86844 * p) * cnst3);
    const double C81858 = C82958 + (zAB * C82899);
    const double C83695 =
        C92687 - (((C92211 * C87321) * cnst1) + (C91897 * cnst63));
    const double cnst563 = (C89831 * q) * cnst51;
    const double C87691 =
        C92689 - (((C87735 * C87321) * cnst1) + (C91897 * cnst563));
    const double C92667 = (C87691 * q) * cnst51;
    const double C83679 = -(((C83695 * C87318) * cnst1) + (C91892 * C92667));
    const double cnst568 = C83679 * de;
    const double C86419 =
        C92106 - (((C86463 * C87321) * cnst1) + (C91897 * cnst458));
    const double C91277 = -(((C91207 * C87321) * cnst1) + (C91897 * C92010));
    const double cnst582 = (C91277 * C87536) * cnst38;
    const double C90611 =
        C92111 - (((C90653 * C87321) * cnst1) + (C91897 * cnst582));
    const double C92003 = (C90611 * C87536) * cnst38;
    const double C86110 = -(((C86419 * C87318) * cnst1) + (C91892 * C92003));
    const double C91647 = -(((C91592 * C87321) * cnst1) + (C91897 * C92011));
    const double cnst596 = (C91647 * C87536) * cnst38;
    const double C91291 =
        C92113 - (((C91277 * C87321) * cnst1) + (C91897 * cnst596));
    const double C92008 = (C91291 * C87536) * cnst38;
    const double cnst603 = (C90204 * q) * cnst51;
    const double C88392 =
        C92691 - (((C89831 * C87321) * cnst1) + (C91897 * cnst603));
    const double C92039 = (C88392 * C91889) * cnst68;
    const double cnst610 =
        (((C92039 - ((C90611 * C87326) * cnst1)) - (C91899 * C92008)) *
         C91944) *
        cnst38;
    const double C92018 = (C87691 * C91889) * cnst68;
    const double C86494 =
        (C92018 - ((C86419 * C87326) * cnst1)) - (C91899 * C92003);
    const double C86479 = -(((C86494 * C87318) * cnst1) + cnst610);
    const double C82465 =
        -(((cnst568 + (C86110 * C87368)) + (C86479 * p)) * cnst3);
    const double cnst621 = C86110 * cnst0;
    const double C83879 = -(((C83695 * C87326) * cnst1) + (C91899 * C92667));
    const double C92674 = (C88392 * q) * cnst51;
    const double C87964 = -(((C87691 * C87326) * cnst1) + (C91899 * C92674));
    const double cnst635 =
        (-(((C83879 * C87318) * cnst1) + ((C87964 * C92665) * cnst51))) * de;
    const double C92112 = (C90711 - C92009) * cnst92;
    const double C92114 = (C91592 - C92011) * cnst92;
    const double C91853 =
        ((((C91899 * C92095) * cnst19) - ((zCD * C92096) * cnst3)) * C91973) *
        cnst2;
    const double cnst651 = ((C92051 - ((C91763 * C87326) * cnst1)) -
                            ((C91853 * C91951) * cnst38)) *
                           C91951;
    const double C92670 = C91899 * q;
    const double C91826 =
        -(((C88874 * C87326) * cnst1) + ((C88965 * C92670) * cnst51));
    const double cnst663 =
        (((C91826 * C91889) * cnst68) - ((C91702 * C87326) * cnst1)) -
        (cnst651 * cnst38);
    const double C91716 = cnst663 + C92114;
    const double cnst669 =
        (-(((C91399 * C87321) * cnst1) + ((C91716 * C91950) * cnst38))) *
        C91950;
    const double cnst675 =
        ((C92112 - (((C90968 * C87321) * cnst1) + (cnst669 * cnst38))) *
         C91944) *
        cnst38;
    const double C92109 = (C86815 - C92005) * cnst92;
    const double C86598 =
        C92109 - (((C86628 * C87321) * cnst1) + ((C90968 * C91950) * cnst38));
    const double C82617 =
        (cnst621 - ((cnst635 + (C86479 * C87368)) * cnst3)) -
        (((-(((C86598 * C87318) * cnst1) + cnst675)) * p) * cnst3);
    const double C81603 = C82617 + (zAB * C82465);
    gz[5] += 3 * (C81603 + (yAB * C81858));
    const double C87506 = C86463 * cnst0;
    const double cnst684 = C84568 * de;
    const double C83139 = (C87506 - ((cnst684 + (C86644 * C87368)) * cnst3)) -
                          ((C86628 * p) * cnst3);
    const double C87481 = C86419 * cnst0;
    const double cnst691 = C83879 * de;
    const double C82562 = (C87481 - ((cnst691 + (C86494 * C87368)) * cnst3)) -
                          ((C86598 * p) * cnst3);
    const double C82119 = C82562 + (yAB * C83139);
    const double C81974 = C82617 + (yAB * C82958);
    gz[17] += 3 * (C81974 + (xAB * C82119));
    const double C86005 = -(((C90505 * C87318) * cnst1) + (C91892 * C92002));
    const double C90462 = -(((C90506 * C87318) * cnst1) + (C91892 * C92007));
    const double cnst710 = (C90462 * C87536) * cnst38;
    const double C85990 =
        C92106 - (((C86005 * C87318) * cnst1) + (C91892 * cnst710));
    const double C91221 = -(((C91207 * C87318) * cnst1) + (C91892 * C92010));
    const double cnst722 = (C91221 * C87536) * cnst38;
    const double C90463 =
        C92111 - (((C90462 * C87318) * cnst1) + (C91892 * cnst722));
    const double cnst726 = (C90463 * C87536) * cnst38;
    const double C86050 = -(((C85990 * C87321) * cnst1) + (C91897 * cnst726));
    const double C91606 = -(((C91592 * C87318) * cnst1) + (C91892 * C92011));
    const double cnst738 = (C91606 * C87536) * cnst38;
    const double C91235 =
        C92113 - (((C91221 * C87318) * cnst1) + (C91892 * cnst738));
    const double cnst742 = (C91235 * C87536) * cnst38;
    const double C92035 = (C88334 * C91889) * cnst68;
    const double cnst748 =
        (((C92035 - ((C90463 * C87326) * cnst1)) - (C91899 * cnst742)) *
         C91950) *
        cnst38;
    const double C86095 =
        (C92012 - ((C85990 * C87326) * cnst1)) - (C91899 * cnst726);
    const double C86186 = -(((C86095 * C87321) * cnst1) + cnst748);
    const double C82298 =
        -(((cnst281 + (C86050 * C87368)) + (C86186 * p)) * cnst3);
    const double cnst759 = C86050 * cnst0;
    const double cnst769 =
        (-(((C91399 * C87318) * cnst1) + ((C91716 * C91944) * cnst38))) *
        C91944;
    const double C90725 = -(((C90711 * C87318) * cnst1) + (C91892 * C92009));
    const double cnst779 =
        ((C92112 - (((C90725 * C87318) * cnst1) + (cnst769 * cnst38))) *
         C91950) *
        cnst38;
    const double C86201 = -(((C86815 * C87318) * cnst1) + (C91892 * C92005));
    const double C86202 =
        C92109 - (((C86201 * C87318) * cnst1) + ((C90725 * C91944) * cnst38));
    const double C82425 =
        (cnst759 - ((cnst343 + (C86186 * C87368)) * cnst3)) -
        (((-(((C86202 * C87321) * cnst1) + cnst779)) * p) * cnst3);
    const double C81474 = C82425 + (zAB * C82298);
    gz[11] += 3 * (C81474 + (xAB * C81858));
    const double C87507 = C86005 * cnst0;
    const double C86218 = -(((C86888 * C87318) * cnst1) + (C91892 * cnst492));
    const double C83010 = (C87507 - ((cnst416 + (C86218 * C87368)) * cnst3)) -
                          ((C86201 * p) * cnst3);
    const double C81975 = C82958 + (yAB * C83010);
    const double C87469 = C85990 * cnst0;
    const double C82346 = (C87469 - ((cnst423 + (C86095 * C87368)) * cnst3)) -
                          ((C86202 * p) * cnst3);
    gz[47] += 3 * ((C82425 + (yAB * C82346)) + (xAB * C81975));
    const double C87366 = C87318 + (de * xCD);
    const double C87467 = C86127 * cnst3;
    const double cnst810 = C86050 * cnst3;
    const double C79137 = (C87506 - (C87366 * C87467)) - (p * cnst810);
    const double C87588 =
        ((((C91892 * C92084) * cnst19) - ((xCD * C92085) * cnst3)) * C91973) *
        cnst2;
    const double C88309 =
        ((((C91892 * C92087) * cnst19) - ((xCD * C92088) * cnst3)) * C91973) *
        cnst2;
    const double C91967 = (C88309 * C87536) * cnst38;
    const double C87739 = -(((C87588 * C87321) * cnst1) + (C91897 * C91967));
    const double cnst830 = (C87739 * C87536) * cnst38;
    const double C87587 =
        ((((C91892 * C92082) * cnst19) - ((xCD * C92083) * cnst3)) * C91973) *
        cnst2;
    const double C91948 = (C87588 * C87536) * cnst38;
    const double C83728 = -(((C87587 * C87321) * cnst1) + (C91897 * C91948));
    const double C83385 =
        (C92020 - ((C83728 * C87318) * cnst1)) - (C91892 * cnst830);
    const double C87842 = -(((C87588 * C87326) * cnst1) + (C91899 * C91967));
    const double C88696 =
        ((((C91892 * C92090) * cnst19) - ((xCD * C92091) * cnst3)) * C91973) *
        cnst2;
    const double C91982 = (C88696 * C87536) * cnst38;
    const double C88492 = -(((C88309 * C87326) * cnst1) + (C91899 * C91982));
    const double cnst863 = (C88492 * C87536) * cnst38;
    const double cnst867 =
        ((-(((C87842 * C87321) * cnst1) + (C91897 * cnst863))) * C91944) *
        cnst38;
    const double C84162 = -(((C87587 * C87326) * cnst1) + (C91899 * C91948));
    const double cnst877 = (C87842 * C87536) * cnst38;
    const double C83913 = -(((C84162 * C87321) * cnst1) + (C91897 * cnst877));
    const double C83639 =
        (((C87896 * C91889) * cnst68) - ((C83913 * C87318) * cnst1)) - cnst867;
    const double C87343 = C83639 * cnst3;
    const double C92081 = (C87588 - C91967) * cnst92;
    const double C87798 =
        C92081 - (((C87842 * C87326) * cnst1) + (C91899 * cnst863));
    const double C92089 = (C88309 - C91982) * cnst92;
    const double C88878 =
        ((((C91892 * C92093) * cnst19) - ((xCD * C92094) * cnst3)) * C91973) *
        cnst2;
    const double C91986 = (C88878 * C87536) * cnst38;
    const double C88815 = -(((C88696 * C87326) * cnst1) + (C91899 * C91986));
    const double cnst904 = (C88815 * C87536) * cnst38;
    const double C88507 =
        C92089 - (((C88492 * C87326) * cnst1) + (C91899 * cnst904));
    const double C91979 = (C88507 * C87536) * cnst38;
    const double C88062 = -(((C87798 * C87321) * cnst1) + (C91897 * C91979));
    const double C87794 =
        C92689 - (((C87838 * C87326) * cnst1) + (C91899 * cnst172));
    const double cnst920 = (C91696 * q) * cnst51;
    const double C88503 =
        C92691 - (((C90035 * C87326) * cnst1) + (C91899 * cnst920));
    const double C92675 = (C88503 * q) * cnst51;
    const double C88169 = -(((C87794 * C87321) * cnst1) + (C91897 * C92675));
    const double C92029 = (C88169 * C91889) * cnst68;
    const double C92076 = (C87587 - C91948) * cnst92;
    const double C84088 =
        C92076 - (((C84162 * C87326) * cnst1) + (C91899 * cnst877));
    const double C91957 = (C87798 * C87536) * cnst38;
    const double C83897 = -(((C84088 * C87321) * cnst1) + (C91897 * C91957));
    const double C84118 =
        (C92029 - ((C83897 * C87318) * cnst1)) - ((C88062 * C91944) * cnst38);
    const double C87358 = C84118 * p;
    const double C82928 =
        ((C83385 * cnst0) - (C87368 * C87343)) - (C87358 * cnst3);
    const double C81840 = C82928 + (zAB * C79137);
    const double cnst938 = C86110 * cnst3;
    const double cnst941 = (C86419 - C92003) * cnst92;
    const double C90625 = -(((C90611 * C87318) * cnst1) + (C91892 * C92008));
    const double C86111 =
        cnst941 - (((C86110 * C87318) * cnst1) + ((C90625 * C91944) * cnst38));
    const double C87512 = (C86111 * p) * cnst3;
    const double C78703 = (C87481 - (C87366 * cnst938)) - C87512;
    const double C88381 = -(((C88309 * C87321) * cnst1) + (C91897 * C91982));
    const double cnst959 = (C88381 * C87536) * cnst38;
    const double C87695 =
        C92081 - (((C87739 * C87321) * cnst1) + (C91897 * cnst959));
    const double C91953 = (C87695 * C87536) * cnst38;
    const double C83683 =
        C92076 - (((C83728 * C87321) * cnst1) + (C91897 * cnst830));
    const double C83367 =
        (C92018 - ((C83683 * C87318) * cnst1)) - (C91892 * C91953);
    const double cnst970 = C83367 * cnst0;
    const double C88760 = -(((C88696 * C87321) * cnst1) + (C91897 * C91986));
    const double cnst980 = (C88760 * C87536) * cnst38;
    const double C88396 =
        C92089 - (((C88381 * C87321) * cnst1) + (C91897 * cnst980));
    const double C91977 = (C88396 * C87536) * cnst38;
    const double cnst986 =
        ((-(((C87695 * C87326) * cnst1) + (C91899 * C91977))) * C91944) *
        cnst38;
    const double C83759 = -(((C83683 * C87326) * cnst1) + (C91899 * C91953));
    const double C83744 =
        (((C87964 * C91889) * cnst68) - ((C83759 * C87318) * cnst1)) - cnst986;
    const double C92086 = (C87798 - C91979) * cnst92;
    const double C92092 = (C88696 - C91986) * cnst92;
    const double C88969 =
        ((((C91892 * C92095) * cnst19) - ((xCD * C92096) * cnst3)) * C91973) *
        cnst2;
    const double cnst1010 =
        (-(((C88878 * C87326) * cnst1) + ((C88969 * C91951) * cnst38))) *
        C91951;
    const double C88830 =
        C92092 - (((C88815 * C87326) * cnst1) + (cnst1010 * cnst38));
    const double cnst1020 =
        (-(((C88507 * C87321) * cnst1) + ((C88830 * C91950) * cnst38))) *
        C91950;
    const double cnst1026 =
        ((C92086 - (((C88062 * C87321) * cnst1) + (cnst1020 * cnst38))) *
         C91944) *
        cnst38;
    const double C92690 = (C87794 - C92675) * cnst92;
    const double C92692 = (C88692 - C92677) * cnst92;
    const double C88826 =
        C92692 - (((C91696 * C87326) * cnst1) + ((C91826 * C92670) * cnst51));
    const double C90088 =
        -(((C88503 * C87321) * cnst1) + ((C88826 * C92668) * cnst51));
    const double cnst1042 = (C92690 - (((C88169 * C87321) * cnst1) +
                                       ((C90088 * C92668) * cnst51))) *
                            C91889;
    const double C92079 = (C84088 - C91957) * cnst92;
    const double C83866 =
        C92079 - (((C83897 * C87321) * cnst1) + ((C88062 * C91950) * cnst38));
    const double C87351 =
        (((cnst1042 * cnst68) - ((C83866 * C87318) * cnst1)) - cnst1026) * p;
    const double C87384 = C87351 * cnst3;
    const double C82601 = (cnst970 - ((C83744 * C87368) * cnst3)) - C87384;
    const double C81587 = C82601 + (zAB * C78703);
    const double res0 = 3 * (C81587 + (yAB * C81840));
    gx[5] += res0;
    gz[3] += res0;
    const double C87387 = C83728 * cnst0;
    const double C87353 = C83913 * cnst3;
    const double C87359 = C83897 * p;
    const double C83109 = (C87387 - (C87368 * C87353)) - (C87359 * cnst3);
    const double C87379 = C83683 * cnst0;
    const double cnst1056 = C83759 * cnst3;
    const double C87382 = (C83866 * p) * cnst3;
    const double C82530 = (C87379 - (C87368 * cnst1056)) - C87382;
    const double C82101 = C82530 + (yAB * C83109);
    const double C81956 = C82601 + (yAB * C82928);
    const double res1 = 3 * (C81956 + (xAB * C82101));
    gx[17] += res1;
    gz[15] += res1;
    const double C87443 = C85530 * cnst0;
    const double C87408 = C84860 * cnst3;
    const double C87399 = C84737 * p;
    const double C79233 = (C87443 - (C87366 * C87408)) - (C87399 * cnst3);
    const double C85457 =
        C92097 - (((C85530 * C87326) * cnst1) + (C91899 * cnst145));
    const double C87430 = C85457 * cnst0;
    const double C89267 =
        C92102 - (((C89309 * C87326) * cnst1) + (C91899 * cnst184));
    const double C91992 = (C89267 * C87536) * cnst38;
    const double C84843 = -(((C85457 * C87318) * cnst1) + (C91892 * C91992));
    const double cnst1077 = C84843 * cnst3;
    const double C92100 = (C85457 - C91992) * cnst92;
    const double C90263 = -(((C90153 * C87326) * cnst1) + (C91899 * C92000));
    const double cnst1089 = (C90263 * C87536) * cnst38;
    const double C89958 =
        C92104 - (((C89944 * C87326) * cnst1) + (C91899 * cnst1089));
    const double C91997 = (C89958 * C87536) * cnst38;
    const double C89281 = -(((C89267 * C87318) * cnst1) + (C91892 * C91997));
    const double C84844 =
        C92100 - (((C84843 * C87318) * cnst1) + ((C89281 * C91944) * cnst38));
    const double C87449 = (C84844 * p) * cnst3;
    const double C78903 = (C87430 - (C87366 * cnst1077)) - C87449;
    const double C78229 = C78903 + (zAB * C79233);
    const double C83478 =
        (C92024 - ((C84162 * C87318) * cnst1)) - (C91892 * cnst877);
    const double C87346 = C83744 * p;
    const double C81047 =
        ((C83478 * cnst0) - (C87367 * C87343)) - (C87346 * cnst3);
    const double C92022 = (C87794 * C91889) * cnst68;
    const double C83460 =
        (C92022 - ((C84088 * C87318) * cnst1)) - (C91892 * C91957);
    const double cnst1113 = C83460 * cnst0;
    const double C80909 = (cnst1113 - ((C84118 * C87367) * cnst3)) - C87384;
    const double C79958 = C80909 + (zAB * C81047);
    const double res2 = 3 * (C79958 + (yAB * C78229));
    gx[49] += res2;
    gy[48] += res2;
    const double C87389 = C84162 * cnst0;
    const double C87347 = C83759 * p;
    const double C81228 = (C87389 - (C87367 * C87353)) - (C87347 * cnst3);
    const double C87385 = C84088 * cnst0;
    const double cnst1121 = C83897 * cnst3;
    const double C80816 = (C87385 - (C87367 * cnst1121)) - C87382;
    const double C80246 = C80816 + (zAB * C81228);
    const double res3 = 3 * (C79958 + (xAB * C80246));
    gx[25] += res3;
    gy[24] += res3;
    const double C82995 = (C87441 - (C87368 * C87408)) - (p * cnst1077);
    const double C85531 = ((C85530 - cnst145) * cnst1) -
                          (((C85457 * C87326) * cnst1) + (C91899 * C91992));
    const double C89338 = ((C89309 - cnst184) * cnst1) -
                          (((C89267 * C87326) * cnst1) + (C91899 * C91997));
    const double C91993 = (C89338 * C87536) * cnst38;
    const double C85515 = -(((C85531 * C87318) * cnst1) + (C91892 * C91993));
    const double C82665 =
        (C87408 - (C87368 * cnst1077)) - ((C85515 * p) * cnst3);
    const double C81991 = C82665 + (zAB * C82995);
    const double C87414 = C85018 * cnst3;
    const double C92042 = (C88503 * C91889) * cnst68;
    const double C89526 =
        (C92042 - ((C89267 * C87321) * cnst1)) - (C91897 * C91997);
    const double C85270 =
        (C92022 - ((C85457 * C87321) * cnst1)) - (C91897 * C91992);
    const double C85486 =
        -(((C85270 * C87318) * cnst1) + ((C89526 * C91944) * cnst38));
    const double C87432 = C85486 * p;
    const double C82943 =
        ((C84769 * cnst0) - (C87368 * C87414)) - (C87432 * cnst3);
    const double cnst1177 =
        (-(((C90324 * C87326) * cnst1) + ((C90414 * C91951) * cnst38))) *
        C91951;
    const double C90277 =
        C92105 - (((C90263 * C87326) * cnst1) + (cnst1177 * cnst38));
    const double C90025 =
        ((C89944 - cnst1089) * cnst1) -
        (((C89958 * C87326) * cnst1) + ((C90277 * C91951) * cnst38));
    const double C88559 =
        ((C90035 - cnst920) * cnst1) -
        (((C88503 * C87326) * cnst1) + ((C88826 * C92670) * cnst51));
    const double C92044 = (C88559 * C91889) * cnst68;
    const double C89594 =
        (C92044 - ((C89338 * C87321) * cnst1)) - ((C90025 * C91950) * cnst38);
    const double C88183 = ((C87838 - cnst172) * cnst1) -
                          (((C87794 * C87326) * cnst1) + (C91899 * C92675));
    const double C92030 = (C88183 * C91889) * cnst68;
    const double C85574 =
        (C92030 - ((C85531 * C87321) * cnst1)) - (C91897 * C91993);
    const double C87438 =
        (-(((C85574 * C87318) * cnst1) + ((C89594 * C91944) * cnst38))) * p;
    const double C82798 =
        (C87414 - ((C85486 * C87368) * cnst3)) - (C87438 * cnst3);
    const double C81848 = C82798 + (zAB * C82943);
    const double res4 = 3 * (C81848 + (yAB * C81991));
    gy[50] += res4;
    gz[49] += res4;
    const double C87425 = C85286 * cnst3;
    const double C87433 = C85270 * p;
    const double C83124 =
        ((C85105 * cnst0) - (C87368 * C87425)) - (C87433 * cnst3);
    const double cnst1219 = C85270 * cnst3;
    const double C87435 = C85574 * p;
    const double C82712 = (C87425 - (C87368 * cnst1219)) - (C87435 * cnst3);
    const double C82135 = C82712 + (zAB * C83124);
    const double res5 = 3 * (C81848 + (xAB * C82135));
    gy[26] += res5;
    gz[25] += res5;
    const double C81018 = (C87507 - (C87367 * C87467)) - (p * cnst938);
    const double C81849 = C82943 + (zAB * C81018);
    const double C80417 = (C87469 - (C87367 * cnst810)) - C87512;
    const double cnst1232 = C84692 * cnst0;
    const double C92103 = (C89267 - C91997) * cnst92;
    const double cnst1241 =
        (-(((C89958 * C87318) * cnst1) + ((C90277 * C91944) * cnst38))) *
        C91944;
    const double cnst1247 =
        ((C92103 - (((C89281 * C87318) * cnst1) + (cnst1241 * cnst38))) *
         C91950) *
        cnst38;
    const double C88544 =
        -(((C88503 * C87318) * cnst1) + ((C88826 * C92665) * cnst51));
    const double C87809 = -(((C87794 * C87318) * cnst1) + (C91892 * C92675));
    const double cnst1262 = (C92690 - (((C87809 * C87318) * cnst1) +
                                       ((C88544 * C92665) * cnst51))) *
                            C91889;
    const double C87409 =
        (((cnst1262 * cnst68) - ((C84844 * C87321) * cnst1)) - cnst1247) * p;
    const double C82417 =
        (cnst1232 - ((C84828 * C87368) * cnst3)) - (C87409 * cnst3);
    const double C81466 = C82417 + (zAB * C80417);
    const double res6 = 3 * (C81466 + (xAB * C81849));
    gy[11] += res6;
    gz[10] += res6;
    const double C81966 = C82943 + (yAB * C82995);
    const double cnst1269 = C84737 * cnst3;
    const double C82330 = (C87403 - (C87368 * cnst1269)) - C87449;
    const double res7 = 3 * ((C82417 + (yAB * C82330)) + (xAB * C81966));
    gy[47] += res7;
    gz[46] += res7;
    const double C86464 = ((C86463 - cnst458) * cnst1) -
                          (((C86419 * C87321) * cnst1) + (C91897 * C92003));
    const double C90667 = ((C90653 - cnst582) * cnst1) -
                          (((C90611 * C87321) * cnst1) + (C91897 * C92008));
    const double C92004 = (C90667 * C87536) * cnst38;
    const double C86448 = -(((C86464 * C87318) * cnst1) + (C91892 * C92004));
    const double C80584 =
        (C87467 - (C87367 * cnst938)) - ((C86448 * p) * cnst3);
    const double C87480 = C86376 * cnst3;
    const double cnst1304 =
        (-(((C91763 * C87321) * cnst1) + ((C91853 * C91950) * cnst38))) *
        C91950;
    const double C91661 =
        C92114 - (((C91647 * C87321) * cnst1) + (cnst1304 * cnst38));
    const double C91344 =
        ((C91277 - cnst596) * cnst1) -
        (((C91291 * C87321) * cnst1) + ((C91661 * C91950) * cnst38));
    const double C88785 =
        C92692 - (((C90204 * C87321) * cnst1) + ((C90361 * C92668) * cnst51));
    const double C88433 =
        ((C89831 - cnst603) * cnst1) -
        (((C88392 * C87321) * cnst1) + ((C88785 * C92668) * cnst51));
    const double C92040 = (C88433 * C91889) * cnst68;
    const double C91009 =
        (C92040 - ((C90667 * C87326) * cnst1)) - ((C91344 * C91951) * cnst38);
    const double C87924 = ((C87735 - cnst563) * cnst1) -
                          (((C87691 * C87321) * cnst1) + (C91897 * C92674));
    const double C92026 = (C87924 * C91889) * cnst68;
    const double C86583 =
        (C92026 - ((C86464 * C87326) * cnst1)) - (C91899 * C92004);
    const double C87495 =
        (-(((C86583 * C87318) * cnst1) + ((C91009 * C91944) * cnst38))) * p;
    const double C80736 =
        (C87480 - ((C86479 * C87367) * cnst3)) - (C87495 * cnst3);
    const double C79722 = C80736 + (zAB * C80584);
    const double res8 = 3 * (C79722 + (yAB * C81849));
    gz[4] += res8;
    gy[5] += res8;
    const double C87491 = C86644 * cnst3;
    const double cnst1348 = C86494 * cnst3;
    const double C87488 = C86583 * p;
    const double C80681 = (C87491 - (C87367 * cnst1348)) - (C87488 * cnst3);
    const double C80238 = C80681 + (yAB * C83124);
    const double C80093 = C80736 + (yAB * C82943);
    const double res9 = 3 * (C80093 + (xAB * C80238));
    gz[16] += res9;
    gy[17] += res9;
    const double C85973 = ((C86005 - cnst710) * cnst1) -
                          (((C85990 * C87318) * cnst1) + (C91892 * cnst726));
    const double C90477 = ((C90462 - cnst722) * cnst1) -
                          (((C90463 * C87318) * cnst1) + (C91892 * cnst742));
    const double C92001 = (C90477 * C87536) * cnst38;
    const double C86035 = -(((C85973 * C87321) * cnst1) + (C91897 * C92001));
    const double C78536 =
        (C87467 - (C87366 * cnst810)) - ((C86035 * p) * cnst3);
    const double cnst1385 =
        (-(((C91763 * C87318) * cnst1) + ((C91853 * C91944) * cnst38))) *
        C91944;
    const double cnst1391 =
        ((C92114 - (((C91606 * C87318) * cnst1) + (cnst1385 * cnst38))) *
         C91944) *
        cnst38;
    const double C91249 =
        ((C91221 - cnst738) * cnst1) - (((C91235 * C87318) * cnst1) + cnst1391);
    const double C88889 =
        -(((C88874 * C87318) * cnst1) + ((C88965 * C92665) * cnst51));
    const double C88729 =
        C92692 - (((C88714 * C87318) * cnst1) + ((C88889 * C92665) * cnst51));
    const double C88349 =
        ((C88304 - cnst333) * cnst1) -
        (((C88334 * C87318) * cnst1) + ((C88729 * C92665) * cnst51));
    const double C92036 = (C88349 * C91889) * cnst68;
    const double C90739 =
        (C92036 - ((C90477 * C87326) * cnst1)) - ((C91249 * C91951) * cnst38);
    const double C87553 = ((C87583 - cnst274) * cnst1) -
                          (((C87534 * C87318) * cnst1) + (C91892 * cnst337));
    const double C92013 = (C87553 * C91889) * cnst68;
    const double C86080 =
        (C92013 - ((C85973 * C87326) * cnst1)) - (C91899 * C92001);
    const double C87479 =
        (-(((C86080 * C87321) * cnst1) + ((C90739 * C91950) * cnst38))) * p;
    const double C78663 =
        (C87480 - ((C86186 * C87366) * cnst3)) - (C87479 * cnst3);
    const double C77712 = C78663 + (zAB * C78536);
    const double res10 = 3 * (C77712 + (xAB * C81840));
    gz[9] += res10;
    gx[11] += res10;
    const double C83261 =
        (C92017 - ((C87587 * C87318) * cnst1)) - (C91892 * C91948);
    const double C87388 = C83261 * cnst0;
    const double C87338 = C83478 * cnst3;
    const double C87357 = C83460 * p;
    const double C82980 = (C87388 - (C87368 * C87338)) - (C87357 * cnst3);
    const double C81957 = C82928 + (yAB * C82980);
    const double C87474 = C86218 * cnst3;
    const double cnst1442 = C86095 * cnst3;
    const double C87464 = C86080 * p;
    const double C78584 = (C87474 - (C87366 * cnst1442)) - (C87464 * cnst3);
    const double res11 = 3 * ((C78663 + (yAB * C78584)) + (xAB * C81957));
    gz[45] += res11;
    gx[47] += res11;
    const double C87542 =
        (C92034 - ((C87588 * C87318) * cnst1)) - (C91892 * C91967);
    const double cnst1456 = (C87542 * C87536) * cnst38;
    const double cnst1463 =
        (((C87583 * C91889) * cnst68) - ((C83261 * C87318) * cnst1)) -
        (C91892 * cnst1456);
    const double C83245 = cnst1463 + C92076;
    const double C88308 =
        (C92045 - ((C88309 * C87318) * cnst1)) - (C91892 * C91982);
    const double cnst1471 = (C88308 * C87536) * cnst38;
    const double cnst1478 =
        (((C88304 * C91889) * cnst68) - ((C87542 * C87318) * cnst1)) -
        (C91892 * cnst1471);
    const double C87541 = cnst1478 + C92081;
    const double cnst1480 = (C87541 * C87536) * cnst38;
    const double C83351 = -(((C83245 * C87326) * cnst1) + (C91899 * cnst1480));
    const double cnst1483 = C83351 * cnst3;
    const double C79218 =
        (C87389 - ((cnst416 + (C83478 * C87366)) * cnst3)) - (p * cnst1483);
    const double C84100 =
        C92687 - (((C92266 * C87326) * cnst1) + (C91899 * cnst160));
    const double C92669 = (C87794 * q) * cnst51;
    const double C84084 = -(((C84100 * C87318) * cnst1) + (C91892 * C92669));
    const double cnst1494 = C84084 * de;
    const double C87813 =
        (C92042 - ((C87798 * C87318) * cnst1)) - (C91892 * C91979);
    const double cnst1510 =
        (((C87809 * C91889) * cnst68) - ((C83460 * C87318) * cnst1)) -
        ((C87813 * C91944) * cnst38);
    const double C83461 = cnst1510 + C92079;
    const double C78887 = (C87385 - ((cnst1494 + (C83460 * C87366)) * cnst3)) -
                          ((C83461 * p) * cnst3);
    const double C78221 = C78887 + (zAB * C79218);
    const double C88718 =
        (C92049 - ((C88696 * C87318) * cnst1)) - (C91892 * C91986);
    const double cnst1524 = (C88718 * C87536) * cnst38;
    const double cnst1531 =
        (((C88714 * C91889) * cnst68) - ((C88308 * C87318) * cnst1)) -
        (C91892 * cnst1524);
    const double C88338 = cnst1531 + C92089;
    const double cnst1533 = (C88338 * C87536) * cnst38;
    const double cnst1537 =
        ((-(((C87541 * C87326) * cnst1) + (C91899 * cnst1533))) * C91950) *
        cnst38;
    const double C83444 = -(((C83351 * C87321) * cnst1) + cnst1537);
    const double C79166 =
        ((C83913 * cnst0) - ((cnst178 + (C83639 * C87366)) * cnst3)) -
        ((C83444 * p) * cnst3);
    const double cnst1543 = C83897 * cnst0;
    const double C84175 = -(((C84100 * C87321) * cnst1) + (C91897 * C92669));
    const double cnst1553 =
        (-(((C84175 * C87318) * cnst1) + ((C88169 * C92665) * cnst51))) * de;
    const double C92048 = (C88826 * C91889) * cnst68;
    const double cnst1563 = ((C92048 - ((C88507 * C87318) * cnst1)) -
                             ((C88830 * C91944) * cnst38)) *
                            C91944;
    const double cnst1570 =
        (((C88544 * C91889) * cnst68) - ((C87813 * C87318) * cnst1)) -
        (cnst1563 * cnst38);
    const double C83493 = -(((C83461 * C87321) * cnst1) +
                            (((cnst1570 + C92086) * C91950) * cnst38));
    const double C79028 =
        (cnst1543 - ((cnst1553 + (C84118 * C87366)) * cnst3)) -
        ((C83493 * p) * cnst3);
    const double C78077 = C79028 + (zAB * C79166);
    gx[48] += 3 * (C78077 + (yAB * C78221));
    const double C79347 =
        -(((cnst684 + (C83913 * C87366)) + (C83639 * p)) * cnst3);
    const double cnst1581 = C84175 * de;
    const double C78935 = -(((cnst1581 + (C83897 * C87366)) + C87358) * cnst3);
    const double C78365 = C78935 + (zAB * C79347);
    gx[24] += 3 * (C78077 + (xAB * C78365));
    const double C83306 = -(((C83245 * C87321) * cnst1) + (C91897 * cnst1480));
    const double cnst1595 = C83306 * cnst3;
    const double C79107 =
        (C87387 - ((cnst66 + (C83385 * C87366)) * cnst3)) - (p * cnst1595);
    const double C78078 = C79166 + (zAB * C79107);
    const double cnst1603 = (C83683 - C91953) * cnst92;
    const double C87710 =
        (C92039 - ((C87695 * C87318) * cnst1)) - (C91892 * C91977);
    const double C87706 = -(((C87691 * C87318) * cnst1) + (C91892 * C92674));
    const double cnst1619 =
        (((C87706 * C91889) * cnst68) - ((C83367 * C87318) * cnst1)) -
        ((C87710 * C91944) * cnst38);
    const double C83368 = cnst1619 + cnst1603;
    const double C78671 = (C87379 - ((cnst568 + (C83367 * C87366)) * cnst3)) -
                          ((C83368 * p) * cnst3);
    const double cnst1621 = C83759 * cnst0;
    const double cnst1626 = (C87695 - C91977) * cnst92;
    const double cnst1632 =
        (-(((C88878 * C87321) * cnst1) + ((C88969 * C91950) * cnst38))) *
        C91950;
    const double C88774 =
        C92092 - (((C88760 * C87321) * cnst1) + (cnst1632 * cnst38));
    const double C92047 = (C88785 * C91889) * cnst68;
    const double cnst1642 = ((C92047 - ((C88396 * C87318) * cnst1)) -
                             ((C88774 * C91944) * cnst38)) *
                            C91944;
    const double C88461 =
        -(((C88392 * C87318) * cnst1) + ((C88785 * C92665) * cnst51));
    const double cnst1654 =
        (((C88461 * C91889) * cnst68) - ((C87710 * C87318) * cnst1)) -
        (cnst1642 * cnst38);
    const double cnst1659 = ((C83368 * C87326) * cnst1) +
                            (((cnst1654 + cnst1626) * C91951) * cnst38);
    const double C78839 = (cnst1621 - ((cnst635 + (C83744 * C87366)) * cnst3)) -
                          (((-cnst1659) * p) * cnst3);
    const double C77825 = C78839 + (zAB * C78671);
    gx[3] += 3 * (C77825 + (yAB * C78078));
    const double C78768 = -(((cnst691 + (C83759 * C87366)) + C87346) * cnst3);
    const double C78339 = C78768 + (yAB * C79347);
    const double C78194 = C78839 + (yAB * C79166);
    gx[15] += 3 * (C78194 + (xAB * C78339));
    const double C80784 = -(((cnst1494 + (C84843 * C87367)) + C87432) * cnst3);
    const double C80110 = C80784 + (zAB * C81114);
    const double cnst1674 = C84843 * cnst0;
    const double cnst1684 = ((C92048 - ((C89958 * C87321) * cnst1)) -
                             ((C90277 * C91950) * cnst38)) *
                            C91950;
    const double cnst1691 =
        (((C90088 * C91889) * cnst68) - ((C89526 * C87321) * cnst1)) -
        (cnst1684 * cnst38);
    const double C85240 = ((C92029 - ((C85270 * C87321) * cnst1)) -
                           ((C89526 * C91950) * cnst38)) +
                          C92100;
    const double C85241 = -(((C85240 * C87318) * cnst1) +
                            (((cnst1691 + C92103) * C91944) * cnst38));
    const double C80917 =
        (cnst1674 - ((cnst1553 + (C85486 * C87367)) * cnst3)) -
        ((C85241 * p) * cnst3);
    const double C79967 = C80917 + (zAB * C81062);
    gy[49] += 3 * (C79967 + (yAB * C80110));
    const double cnst1707 = C85136 * cnst3;
    const double C81243 =
        (C87443 - ((cnst684 + (C85286 * C87367)) * cnst3)) - (p * cnst1707);
    const double C80831 = (C87430 - ((cnst1581 + (C85270 * C87367)) * cnst3)) -
                          ((C85240 * p) * cnst3);
    const double C80254 = C80831 + (zAB * C81243);
    gy[25] += 3 * (C79967 + (xAB * C80254));
    const double C87332 = C83385 * cnst3;
    const double C83227 =
        ((C92012 - ((C83245 * C87318) * cnst1)) - (C91892 * cnst1480)) +
        ((C83261 - cnst1456) * cnst1);
    const double C87557 =
        ((C92035 - ((C87541 * C87318) * cnst1)) - (C91892 * cnst1533)) +
        ((C87542 - cnst1471) * cnst1);
    const double C91947 = (C87557 * C87536) * cnst38;
    const double C83291 = -(((C83227 * C87321) * cnst1) + (C91897 * C91947));
    const double C78504 = (C87332 - ((cnst281 + (C83306 * C87366)) * cnst3)) -
                          ((C83291 * p) * cnst3);
    const double cnst1751 = ((C92051 - ((C88878 * C87318) * cnst1)) -
                             ((C88969 * C91944) * cnst38)) *
                            C91944;
    const double cnst1758 =
        (((C88889 * C91889) * cnst68) - ((C88718 * C87318) * cnst1)) -
        (cnst1751 * cnst38);
    const double cnst1766 =
        (((C88729 * C91889) * cnst68) - ((C88338 * C87318) * cnst1)) -
        (((cnst1758 + C92092) * C91944) * cnst38);
    const double C88353 = cnst1766 + ((C88308 - cnst1524) * cnst1);
    const double C87827 =
        -(((C87557 * C87326) * cnst1) + ((C88353 * C91951) * cnst38));
    const double C83336 = -(((C83227 * C87326) * cnst1) + (C91899 * C91947));
    const double cnst1781 =
        ((-(((C83336 * C87321) * cnst1) + ((C87827 * C91950) * cnst38))) * p) *
        cnst3;
    const double C78647 =
        (C87343 - ((cnst343 + (C83444 * C87366)) * cnst3)) - cnst1781;
    const double C77696 = C78647 + (zAB * C78504);
    gx[9] += 3 * (C77696 + (xAB * C78078));
    const double C78195 = C79166 + (yAB * C79218);
    const double C78552 = (C87338 - ((cnst423 + (C83351 * C87366)) * cnst3)) -
                          ((C83336 * p) * cnst3);
    gx[45] += 3 * ((C78647 + (yAB * C78552)) + (xAB * C78195));
    const double cnst1792 = C83460 * cnst3;
    const double C92688 = (C84100 - C92669) * cnst92;
    const double cnst1798 = (C92688 - (((C84084 * C87318) * cnst1) +
                                       ((C87809 * C92665) * cnst51))) *
                            de;
    const double C92077 = (C83227 - C91947) * cnst92;
    const double C87337 = (C92077 - (((C83336 * C87326) * cnst1) +
                                     ((C87827 * C91951) * cnst38))) *
                          p;
    const double C78551 =
        (cnst1792 - ((cnst1798 + (C83461 * C87366)) * cnst3)) -
        (C87337 * cnst3);
    const double C77621 = C78551 + (zAB * C78552);
    gx[54] += 3 * (C77621 + (xAB * C78221));
    const double C78053 = C78671 + (yAB * C79107);
    const double cnst1811 = C83367 * cnst3;
    const double cnst1812 = (C83695 - C92667) * cnst92;
    const double cnst1818 = (cnst1812 - (((C83679 * C87318) * cnst1) +
                                         ((C87706 * C92665) * cnst51))) *
                            de;
    const double cnst1828 =
        (-(((C87557 * C87321) * cnst1) + ((C88353 * C91950) * cnst38))) *
        C91950;
    const double C87369 =
        ((C92077 - (((C83291 * C87321) * cnst1) + (cnst1828 * cnst38))) * p) *
        cnst3;
    const double C78503 =
        (cnst1811 - ((cnst1818 + (C83368 * C87366)) * cnst3)) - C87369;
    const double C77594 = C78503 + (yAB * C78504);
    gx[0] += 3 * (C77594 + (xAB * C78053));
    const double C87401 = C84769 * cnst3;
    const double C85106 =
        ((C92018 - ((C85061 * C87321) * cnst1)) - (C91897 * C91990)) +
        ((C85105 - cnst85) * cnst1);
    const double C89223 =
        ((C92039 - ((C89166 * C87321) * cnst1)) - (C91897 * C91996)) +
        ((C89209 - cnst112) * cnst1);
    const double C91991 = (C89223 * C87536) * cnst38;
    const double C85090 = -(((C85106 * C87318) * cnst1) + (C91892 * C91991));
    const double C80568 = (C87401 - ((cnst568 + (C84752 * C87367)) * cnst3)) -
                          ((C85090 * p) * cnst3);
    const double C89903 = ((C92047 - ((C89850 * C87321) * cnst1)) -
                           ((C90223 * C91950) * cnst38)) +
                          ((C89836 - cnst216) * cnst1);
    const double C89567 =
        -(((C89223 * C87326) * cnst1) + ((C89903 * C91951) * cnst38));
    const double C85225 = -(((C85106 * C87326) * cnst1) + (C91899 * C91991));
    const double cnst1884 =
        ((-(((C85225 * C87318) * cnst1) + ((C89567 * C91944) * cnst38))) * p) *
        cnst3;
    const double C80728 =
        (C87414 - ((cnst635 + (C85121 * C87367)) * cnst3)) - cnst1884;
    const double C79714 = C80728 + (zAB * C80568);
    gy[4] += 3 * (C79714 + (yAB * C79968));
    const double C80665 = (C87425 - ((cnst691 + (C85136 * C87367)) * cnst3)) -
                          ((C85225 * p) * cnst3);
    const double C80229 = C80665 + (yAB * C81243);
    const double C80084 = C80728 + (yAB * C81062);
    gy[16] += 3 * (C80084 + (xAB * C80229));
    const double cnst1900 = (C92688 - (((C84175 * C87321) * cnst1) +
                                       ((C88169 * C92668) * cnst51))) *
                            de;
    const double C92099 = (C85106 - C91991) * cnst92;
    const double C87424 = (C92099 - (((C85225 * C87326) * cnst1) +
                                     ((C89567 * C91951) * cnst38))) *
                          p;
    const double C80664 =
        (cnst1219 - ((cnst1900 + (C85240 * C87367)) * cnst3)) -
        (C87424 * cnst3);
    const double C79664 = C80664 + (zAB * C80665);
    gy[19] += 3 * (C79664 + (yAB * C80254));
    const double C79942 = C80568 + (yAB * C81003);
    const double cnst1913 = C84692 * cnst3;
    const double cnst1923 =
        (-(((C89223 * C87318) * cnst1) + ((C89903 * C91944) * cnst38))) *
        C91944;
    const double C87445 =
        ((C92099 - (((C85090 * C87318) * cnst1) + (cnst1923 * cnst38))) * p) *
        cnst3;
    const double C80400 =
        (cnst1913 - ((cnst1818 + (C84753 * C87367)) * cnst3)) - C87445;
    const double C79484 = C80400 + (yAB * C80401);
    gy[1] += 3 * (C79484 + (xAB * C79942));
    const double C86889 =
        ((C92022 - ((C86815 * C87326) * cnst1)) - (C91899 * C92005)) +
        ((C86888 - cnst492) * cnst1);
    const double C90781 =
        ((C92042 - ((C90711 * C87326) * cnst1)) - (C91899 * C92009)) +
        ((C90753 - cnst480) * cnst1);
    const double C92006 = (C90781 * C87536) * cnst38;
    const double C86873 = -(((C86889 * C87318) * cnst1) + (C91892 * C92006));
    const double C82681 = (C87474 - ((cnst1494 + (C86201 * C87368)) * cnst3)) -
                          ((C86873 * p) * cnst3);
    const double C81999 = C82681 + (zAB * C83010);
    const double C91466 = ((C92048 - ((C91399 * C87326) * cnst1)) -
                           ((C91716 * C91951) * cnst38)) +
                          ((C91385 - cnst524) * cnst1);
    const double C91036 =
        -(((C90781 * C87321) * cnst1) + ((C91466 * C91950) * cnst38));
    const double C86932 = -(((C86889 * C87321) * cnst1) + (C91897 * C92006));
    const double cnst1980 =
        ((-(((C86932 * C87318) * cnst1) + ((C91036 * C91944) * cnst38))) * p) *
        cnst3;
    const double C82806 =
        (C87480 - ((cnst1553 + (C86844 * C87368)) * cnst3)) - cnst1980;
    const double C81857 = C82806 + (zAB * C82958);
    gz[50] += 3 * (C81857 + (yAB * C81999));
    const double C82727 = (C87491 - ((cnst1581 + (C86628 * C87368)) * cnst3)) -
                          ((C86932 * p) * cnst3);
    const double C82143 = C82727 + (zAB * C83139);
    gz[26] += 3 * (C81857 + (xAB * C82143));
    const double C92110 = (C86889 - C92006) * cnst92;
    const double C87492 = (C92110 - (((C86932 * C87321) * cnst1) +
                                     ((C91036 * C91950) * cnst38))) *
                          p;
    const double C82561 =
        (cnst1348 - ((cnst1900 + (C86598 * C87368)) * cnst3)) -
        (C87492 * cnst3);
    const double C81554 = C82561 + (zAB * C82562);
    gz[20] += 3 * (C81554 + (yAB * C82143));
    const double cnst2010 =
        (-(((C90781 * C87318) * cnst1) + ((C91466 * C91944) * cnst38))) *
        C91944;
    const double C87514 =
        ((C92110 - (((C86873 * C87318) * cnst1) + (cnst2010 * cnst38))) * p) *
        cnst3;
    const double C82345 =
        (cnst1442 - ((cnst1798 + (C86202 * C87368)) * cnst3)) - C87514;
    const double C81401 = C82345 + (zAB * C82346);
    gz[56] += 3 * (C81401 + (xAB * C81999));
    const double C87872 = ((C87842 - cnst863) * cnst1) -
                          (((C87798 * C87326) * cnst1) + (C91899 * C91979));
    const double C91959 = (C87872 * C87536) * cnst38;
    const double C84163 = ((C84162 - cnst877) * cnst1) -
                          (((C84088 * C87326) * cnst1) + (C91899 * C91957));
    const double C84147 =
        (C92030 - ((C84163 * C87318) * cnst1)) - (C91892 * C91959);
    const double C87360 = C84147 * p;
    const double C82649 = (C87338 - (C87368 * cnst1792)) - (C87360 * cnst3);
    const double C81983 = C82649 + (zAB * C82980);
    const double C88563 =
        ((C88492 - cnst904) * cnst1) -
        (((C88507 * C87326) * cnst1) + ((C88830 * C91951) * cnst38));
    const double C88131 =
        -(((C87872 * C87321) * cnst1) + ((C88563 * C91950) * cnst38));
    const double C91966 =
        (-(((C88183 * C87321) * cnst1) + ((C88559 * C92668) * cnst51))) *
        C91889;
    const double C92032 = C91966 * cnst68;
    const double C84207 = -(((C84163 * C87321) * cnst1) + (C91897 * C91959));
    const double C87364 = ((C92032 - ((C84207 * C87318) * cnst1)) -
                           ((C88131 * C91944) * cnst38)) *
                          p;
    const double C82790 =
        (C87343 - ((C84118 * C87368) * cnst3)) - (C87364 * cnst3);
    const double C81839 = C82790 + (zAB * C82928);
    const double res12 = 3 * (C81839 + (yAB * C81983));
    gx[50] += res12;
    gz[48] += res12;
    const double C87361 = C84207 * p;
    const double C82697 = (C87353 - (C87368 * cnst1121)) - (C87361 * cnst3);
    const double C82127 = C82697 + (zAB * C83109);
    const double res13 = 3 * (C81839 + (xAB * C82127));
    gx[26] += res13;
    gz[24] += res13;
    const double C92080 = (C84163 - C91959) * cnst92;
    const double C87354 = (C92080 - (((C84207 * C87321) * cnst1) +
                                     ((C88131 * C91950) * cnst38))) *
                          p;
    const double C87381 = C87354 * cnst3;
    const double C82529 = (cnst1056 - ((C83866 * C87368) * cnst3)) - C87381;
    const double C81536 = C82529 + (zAB * C82530);
    const double res14 = 3 * (C81536 + (yAB * C82127));
    gx[20] += res14;
    gz[18] += res14;
    const double C87344 = C83367 * p;
    const double C80988 = (C87388 - (C87367 * C87332)) - (C87344 * cnst3);
    const double C79959 = C81047 + (zAB * C80988);
    const double C87755 = ((C87739 - cnst959) * cnst1) -
                          (((C87695 * C87321) * cnst1) + (C91897 * C91977));
    const double C91955 = (C87755 * C87536) * cnst38;
    const double C83729 = ((C83728 - cnst830) * cnst1) -
                          (((C83683 * C87321) * cnst1) + (C91897 * C91953));
    const double C83713 =
        (C92026 - ((C83729 * C87318) * cnst1)) - (C91892 * C91955);
    const double C87345 = C83713 * p;
    const double C80552 = (C87332 - (C87367 * cnst1811)) - (C87345 * cnst3);
    const double C88437 =
        ((C88381 - cnst980) * cnst1) -
        (((C88396 * C87321) * cnst1) + ((C88774 * C91950) * cnst38));
    const double C88104 =
        -(((C87755 * C87326) * cnst1) + ((C88437 * C91951) * cnst38));
    const double C91962 =
        (-(((C87924 * C87326) * cnst1) + ((C88433 * C92670) * cnst51))) *
        C91889;
    const double C92028 = C91962 * cnst68;
    const double C83850 = -(((C83729 * C87326) * cnst1) + (C91899 * C91955));
    const double C87356 = ((C92028 - ((C83850 * C87318) * cnst1)) -
                           ((C88104 * C91944) * cnst38)) *
                          p;
    const double C80720 =
        (C87343 - ((C83744 * C87367) * cnst3)) - (C87356 * cnst3);
    const double C79706 = C80720 + (zAB * C80552);
    const double res15 = 3 * (C79706 + (yAB * C79959));
    gx[4] += res15;
    gy[3] += res15;
    const double C87350 = C83850 * p;
    const double C80649 = (C87353 - (C87367 * cnst1056)) - (C87350 * cnst3);
    const double C80220 = C80649 + (yAB * C81228);
    const double C80075 = C80720 + (yAB * C81047);
    const double res16 = 3 * (C80075 + (xAB * C80220));
    gx[16] += res16;
    gy[15] += res16;
    const double C92078 = (C83729 - C91955) * cnst92;
    const double C87352 = (C92078 - (((C83850 * C87326) * cnst1) +
                                     ((C88104 * C91951) * cnst38))) *
                          p;
    const double C87380 = C87352 * cnst3;
    const double C80648 = (cnst1121 - ((C83866 * C87367) * cnst3)) - C87380;
    const double C79655 = C80648 + (zAB * C80649);
    const double res17 = 3 * (C79655 + (yAB * C80246));
    gx[19] += res17;
    gy[18] += res17;
    const double C92101 = (C85531 - C91993) * cnst92;
    const double cnst2163 =
        (-(((C89338 * C87318) * cnst1) + ((C90025 * C91944) * cnst38))) *
        C91944;
    const double C87448 =
        ((C92101 - (((C85515 * C87318) * cnst1) + (cnst2163 * cnst38))) * p) *
        cnst3;
    const double C82329 = (cnst1269 - ((C84844 * C87368) * cnst3)) - C87448;
    const double C81392 = C82329 + (zAB * C82330);
    const double res18 = 3 * (C81392 + (xAB * C81991));
    gy[56] += res18;
    gz[55] += res18;
    const double C89032 = ((C89017 - cnst289) * cnst1) -
                          (((C89018 * C87318) * cnst1) + (C91892 * cnst357));
    const double C91988 = (C89032 * C87536) * cnst38;
    const double C84615 = ((C84647 - cnst248) * cnst1) -
                          (((C84632 * C87318) * cnst1) + (C91892 * cnst293));
    const double C84677 =
        (C92013 - ((C84615 * C87321) * cnst1)) - (C91897 * C91988);
    const double C87395 = C84677 * p;
    const double C78520 = (C87401 - (C87366 * cnst1913)) - (C87395 * cnst3);
    const double cnst2199 =
        (-(((C90324 * C87318) * cnst1) + ((C90414 * C91944) * cnst38))) *
        C91944;
    const double cnst2205 =
        ((C92105 - (((C90167 * C87318) * cnst1) + (cnst2199 * cnst38))) *
         C91944) *
        cnst38;
    const double C89807 =
        ((C89779 - cnst353) * cnst1) - (((C89793 * C87318) * cnst1) + cnst2205);
    const double C89295 =
        -(((C89032 * C87326) * cnst1) + ((C89807 * C91951) * cnst38));
    const double C91994 =
        (-(((C87553 * C87326) * cnst1) + ((C88349 * C92670) * cnst51))) *
        C91889;
    const double C92058 = C91994 * cnst68;
    const double C84722 = -(((C84615 * C87326) * cnst1) + (C91899 * C91988));
    const double C87413 = ((C92058 - ((C84722 * C87321) * cnst1)) -
                           ((C89295 * C91950) * cnst38)) *
                          p;
    const double C78655 =
        (C87414 - ((C84828 * C87366) * cnst3)) - (C87413 * cnst3);
    const double C77704 = C78655 + (zAB * C78520);
    const double res19 = 3 * (C77704 + (xAB * C79959));
    gy[9] += res19;
    gx[10] += res19;
    const double C80076 = C81047 + (yAB * C79233);
    const double C87398 = C84722 * p;
    const double C78568 = (C87408 - (C87366 * cnst1269)) - (C87398 * cnst3);
    const double res20 = 3 * ((C78655 + (yAB * C78568)) + (xAB * C80076));
    gy[45] += res20;
    gx[46] += res20;
    const double C92098 = (C84615 - C91988) * cnst92;
    const double C87407 = (C92098 - (((C84722 * C87326) * cnst1) +
                                     ((C89295 * C91951) * cnst38))) *
                          p;
    const double C87447 = C87407 * cnst3;
    const double C78567 = (cnst1077 - ((C84844 * C87366) * cnst3)) - C87447;
    const double C77630 = C78567 + (zAB * C78568);
    const double res21 = 3 * (C77630 + (xAB * C78229));
    gy[54] += res21;
    gx[55] += res21;
    const double C79950 = C80584 + (yAB * C81018);
    const double C92108 = (C86464 - C92004) * cnst92;
    const double cnst2256 =
        (-(((C90667 * C87318) * cnst1) + ((C91344 * C91944) * cnst38))) *
        C91944;
    const double C87511 =
        ((C92108 - (((C86448 * C87318) * cnst1) + (cnst2256 * cnst38))) * p) *
        cnst3;
    const double C80416 = (cnst810 - ((C86111 * C87367) * cnst3)) - C87511;
    const double C79493 = C80416 + (yAB * C80417);
    const double res22 = 3 * (C79493 + (xAB * C79950));
    gz[1] += res22;
    gy[2] += res22;
    const double C78069 = C78703 + (yAB * C79137);
    const double C92107 = (C85973 - C92001) * cnst92;
    const double cnst2272 =
        (-(((C90477 * C87321) * cnst1) + ((C91249 * C91950) * cnst38))) *
        C91950;
    const double C87510 =
        ((C92107 - (((C86035 * C87321) * cnst1) + (cnst2272 * cnst38))) * p) *
        cnst3;
    const double C78535 = (cnst938 - ((C86111 * C87366) * cnst3)) - C87510;
    const double C77612 = C78535 + (yAB * C78536);
    const double res23 = 3 * (C77612 + (xAB * C78069));
    gz[0] += res23;
    gx[2] += res23;
    const double cnst2287 = ((C92044 - ((C87872 * C87318) * cnst1)) -
                             ((C88563 * C91944) * cnst38)) *
                            C91944;
    const double cnst2294 =
        (-(((C88183 * C87318) * cnst1) + ((C88559 * C92665) * cnst51))) *
        C91889;
    const double cnst2299 =
        ((cnst2294 * cnst68) - ((C84147 * C87318) * cnst1)) -
        (cnst2287 * cnst38);
    const double C87374 = ((cnst2299 + C92080) * p) * cnst3;
    const double C82313 = (cnst1483 - ((C83461 * C87368) * cnst3)) - C87374;
    const double C81383 = C82313 + (zAB * C78584);
    const double res24 = 3 * (C81383 + (xAB * C81983));
    gx[56] += res24;
    gz[54] += res24;
    const double C78767 = -(((cnst1900 + (C83866 * C87366)) + C87351) * cnst3);
    const double C77774 = C78767 + (zAB * C78768);
    gx[18] += 3 * (C77774 + (yAB * C78365));
    const double C79934 = C80552 + (yAB * C80988);
    const double cnst2317 = ((C92040 - ((C87755 * C87318) * cnst1)) -
                             ((C88437 * C91944) * cnst38)) *
                            C91944;
    const double cnst2324 =
        (-(((C87924 * C87318) * cnst1) + ((C88433 * C92665) * cnst51))) *
        C91889;
    const double cnst2329 =
        ((cnst2324 * cnst68) - ((C83713 * C87318) * cnst1)) -
        (cnst2317 * cnst38);
    const double C87370 = ((cnst2329 + C92078) * p) * cnst3;
    const double C80384 = (cnst1595 - ((C83368 * C87367) * cnst3)) - C87370;
    const double C79475 = C80384 + (yAB * C78520);
    const double res25 = 3 * (C79475 + (xAB * C79934));
    gx[1] += res25;
    gy[0] += res25;
    const double C85301 = ((C92032 - ((C85574 * C87321) * cnst1)) -
                           ((C89594 * C91950) * cnst38)) +
                          C92101;
    const double C87453 = (C85301 * p) * cnst3;
    const double C82545 = (cnst1707 - ((C85240 * C87368) * cnst3)) - C87453;
    const double C81545 = C82545 + (zAB * C80681);
    const double res26 = 3 * (C81545 + (yAB * C82135));
    gy[20] += res26;
    gz[19] += res26;
    const double C80448 = -(((cnst1798 + (C84844 * C87367)) + C87409) * cnst3);
    const double C79511 = C80448 + (zAB * C80449);
    gy[55] += 3 * (C79511 + (xAB * C80110));
    const double C81831 = C82465 + (yAB * C82899);
    const double cnst2352 = (C90611 - C92008) * cnst92;
    const double cnst2358 =
        (-(((C91291 * C87318) * cnst1) + ((C91661 * C91944) * cnst38))) *
        C91944;
    const double cnst2363 =
        (cnst2352 - (((C90625 * C87318) * cnst1) + (cnst2358 * cnst38))) *
        C91951;
    const double cnst2365 = (C87691 - C92674) * cnst92;
    const double cnst2371 = (cnst2365 - (((C87706 * C87318) * cnst1) +
                                         ((C88461 * C92665) * cnst51))) *
                            C91889;
    const double C86171 = ((cnst2371 * cnst68) - ((C86111 * C87326) * cnst1)) -
                          (cnst2363 * cnst38);
    const double C82297 =
        -(((cnst1818 + (C86111 * C87368)) + (C86171 * p)) * cnst3);
    const double C81374 = C82297 + (yAB * C82298);
    gz[2] += 3 * (C81374 + (xAB * C81831));
    const double cnst2378 = C83695 * de;
    const double C78679 = -(((cnst2378 + (C83683 * C87366)) + C87344) * cnst3);
    const double C77775 = C78768 + (zAB * C78679);
    const double C34661 = C77825 + (xAB * C77775);
    const double cnst2387 = C83257 * de;
    const double C78461 =
        ((C83261 * cnst3) - ((cnst2387 + (C83245 * C87366)) * cnst3)) -
        ((C83227 * p) * cnst3);
    const double C77622 = C78552 + (zAB * C78461);
    const double C83241 = ((C92149 - cnst262) * cnst1) -
                          (((C83257 * C87318) * cnst1) + (C91892 * cnst278));
    const double cnst2404 = C83241 * de;
    const double C83228 =
        ((C92013 - ((C83227 * C87318) * cnst1)) - (C91892 * C91947)) +
        ((3 * (C83245 - cnst1480)) * cnst92);
    const double C78453 =
        (((3 * C83245) * cnst0) - ((cnst2404 + (C83227 * C87366)) * cnst3)) -
        ((C83228 * p) * cnst3);
    const double cnst2426 =
        (-(((C83241 * C87326) * cnst1) + ((C87553 * C92670) * cnst51))) * de;
    const double C87572 = ((C92036 - ((C87557 * C87318) * cnst1)) -
                           ((C88353 * C91944) * cnst38)) +
                          ((3 * (C87541 - cnst1533)) * cnst92);
    const double cnst2445 =
        ((-(((C83228 * C87326) * cnst1) + ((C87572 * C91951) * cnst38))) * p) *
        cnst3;
    const double C78623 =
        ((1.5 * cnst1483) - ((cnst2426 + (C83336 * C87366)) * cnst3)) -
        cnst2445;
    const double C24761 = (C78623 + (zAB * C78453)) + (xAB * C77622);
    gx[69] += (1.5 * C24761) - (1.5 * C34661);
    const double C59411 = C78194 + (yAB * C78195);
    const double C57761 =
        (C78623 + (xAB * C78552)) + (xAB * (C78552 + (xAB * C79218)));
    gx[57] += (1.5 * C57761) - (1.5 * C59411);
    const double C80359 =
        -(((cnst2387 + (C84632 * C87367)) + (C84692 * p)) * cnst3);
    const double C79512 = C80449 + (zAB * C80359);
    const double C27144 = C79585 + (yAB * C79512);
    const double C80576 =
        ((C85105 * cnst3) - ((cnst2378 + (C85061 * C87367)) * cnst3)) -
        ((C85106 * p) * cnst3);
    const double C79665 = C80665 + (zAB * C80576);
    const double C83788 = ((C92211 - cnst63) * cnst1) -
                          (((C83695 * C87321) * cnst1) + (C91897 * C92667));
    const double cnst2477 = C83788 * de;
    const double C85151 =
        ((C92026 - ((C85106 * C87321) * cnst1)) - (C91897 * C91991)) +
        (3 * cnst302);
    const double C80617 =
        (((3 * C85061) * cnst0) - ((cnst2477 + (C85106 * C87367)) * cnst3)) -
        ((C85151 * p) * cnst3);
    const double cnst2497 =
        (-(((C83788 * C87326) * cnst1) + ((C87924 * C92670) * cnst51))) * de;
    const double C89473 = ((C92040 - ((C89223 * C87321) * cnst1)) -
                           ((C89903 * C91950) * cnst38)) +
                          (3 * cnst371);
    const double cnst2514 =
        ((-(((C85151 * C87326) * cnst1) + ((C89473 * C91951) * cnst38))) * p) *
        cnst3;
    const double C80752 =
        ((1.5 * cnst1707) - ((cnst2497 + (C85225 * C87367)) * cnst3)) -
        cnst2514;
    const double C37044 = (C80752 + (zAB * C80617)) + (yAB * C79665);
    gy[64] += (1.5 * C27144) - (1.5 * C37044);
    const double C68394 =
        (C80536 + (xAB * C81062)) + (xAB * (C81062 + (xAB * C81243)));
    const double C70044 = (C80752 + (yAB * C80665)) + (yAB * C80229);
    gy[28] += (1.5 * C68394) - (1.5 * C70044);
    const double C87478 = C85973 * cnst0;
    const double C78495 =
        ((C86005 * cnst3) - ((C85990 * C87366) * cnst3)) - (C91893 * C87478);
    const double C77640 = C78584 + (zAB * C78495);
    const double C27511 = C77712 + (yAB * C77640);
    const double C82441 = -(((C83683 * C87368) + C87347) * cnst3);
    const double C81537 = C82530 + (zAB * C82441);
    const double C82482 = -(((C83729 * C87368) + C87350) * cnst3);
    const double C87383 = C83729 * cnst0;
    const double C82625 = (C87383 - ((C83850 * C87368) * cnst3)) - C87380;
    const double C36677 = (C82625 + (zAB * C82482)) + (yAB * C81537);
    const double res27 = (1.5 * C27511) - (1.5 * C36677);
    gx[65] += res27;
    gz[63] += res27;
    const double C68761 =
        (C78663 + (xAB * C82928)) + (xAB * (C82928 + (xAB * C83109)));
    const double C69677 = (C82625 + (yAB * C82530)) + (yAB * C82101);
    const double res28 = (1.5 * C68761) - (1.5 * C69677);
    gx[29] += res28;
    gz[27] += res28;
    const double C80560 =
        ((C83728 * cnst3) - ((C83683 * C87367) * cnst3)) - (C91893 * C87383);
    const double C79656 = C80649 + (zAB * C80560);
    const double C83775 =
        (3 * cnst1603) - (((C83729 * C87321) * cnst1) + (C91897 * C91955));
    const double C80601 =
        ((3 * C87379) - ((C83729 * C87367) * cnst3)) - ((C83775 * p) * cnst3);
    const double C88009 = (3 * cnst1626) - (((C87755 * C87321) * cnst1) +
                                            ((C88437 * C91950) * cnst38));
    const double C87349 =
        (-(((C83775 * C87326) * cnst1) + ((C88009 * C91951) * cnst38))) * p;
    const double C80744 =
        ((3 * cnst1621) - ((C83850 * C87367) * cnst3)) - (C87349 * cnst3);
    const double C36494 = (C80744 + (zAB * C80601)) + (yAB * C79656);
    const double C87412 = C84615 * cnst0;
    const double C78478 =
        ((C84647 * cnst3) - ((C84632 * C87366) * cnst3)) - (C91893 * C87412);
    const double C77631 = C78568 + (zAB * C78478);
    const double C26961 = C77704 + (yAB * C77631);
    const double res29 = (1.5 * C26961) - (1.5 * C36494);
    gx[64] += res29;
    gy[63] += res29;
    const double C69494 = (C80744 + (yAB * C80649)) + (yAB * C80220);
    const double C68211 =
        (C78655 + (xAB * C81047)) + (xAB * (C81047 + (xAB * C81228)));
    const double res30 = (1.5 * C68211) - (1.5 * C69494);
    gx[28] += res30;
    gy[27] += res30;
    const double C87494 = C86464 * cnst0;
    const double C80592 =
        ((C86463 * cnst3) - ((C86419 * C87367) * cnst3)) - (C91893 * C87494);
    const double C79674 = C80681 + (zAB * C80592);
    const double C35944 = C79722 + (xAB * C79674);
    const double C82240 = -(((C84632 * C87368) + C87399) * cnst3);
    const double C81393 = C82330 + (zAB * C82240);
    const double C82232 = -(((C84615 * C87368) + C87398) * cnst3);
    const double C82393 = (C87412 - ((C84722 * C87368) * cnst3)) - C87447;
    const double C25677 = (C82393 + (zAB * C82232)) + (xAB * C81393);
    const double res31 = (1.5 * C25677) - (1.5 * C35944);
    gy[71] += res31;
    gz[70] += res31;
    const double C60694 = C80093 + (yAB * C81966);
    const double C58677 =
        (C82393 + (xAB * C82330)) + (xAB * (C82330 + (xAB * C82995)));
    const double res32 = (1.5 * C58677) - (1.5 * C60694);
    gy[59] += res32;
    gz[58] += res32;
    const double C79629 = C80601 + (yAB * C80560);
    const double C88005 = (3 * cnst2365) - (((C87924 * C87321) * cnst1) +
                                            ((C88433 * C92668) * cnst51));
    const double C92027 = (C88005 * C91889) * cnst68;
    const double C87348 = ((C92027 - ((C83775 * C87318) * cnst1)) -
                           ((C88009 * C91944) * cnst38)) *
                          p;
    const double C79682 =
        (((3 * cnst970) - ((C83713 * C87367) * cnst3)) - (C87348 * cnst3)) +
        (yAB * C80552);
    const double C33194 = C79682 + (xAB * C79629);
    const double C77604 = C78520 + (yAB * C78478);
    const double C84616 = ((3 * (C84632 - cnst293)) * cnst92) -
                          (((C84615 * C87318) * cnst1) + (C91892 * C91988));
    const double C78470 =
        ((3 * C87403) - ((C84615 * C87366) * cnst3)) - ((C84616 * p) * cnst3);
    const double C89046 =
        ((3 * (C89018 - cnst357)) * cnst92) -
        (((C89032 * C87318) * cnst1) + ((C89807 * C91944) * cnst38));
    const double C87568 =
        ((3 * (C87534 - cnst337)) * cnst92) -
        (((C87553 * C87318) * cnst1) + ((C88349 * C92665) * cnst51));
    const double C92014 = (C87568 * C91889) * cnst68;
    const double C87394 = ((C92014 - ((C84616 * C87321) * cnst1)) -
                           ((C89046 * C91950) * cnst38)) *
                          p;
    const double C78607 =
        ((3 * cnst1232) - ((C84677 * C87366) * cnst3)) - (C87394 * cnst3);
    const double C23661 = (C78607 + (yAB * C78470)) + (xAB * C77604);
    const double res33 = (1.5 * C23661) - (1.5 * C33194);
    gx[61] += res33;
    gy[60] += res33;
    const double C49694 = C79682 + (yAB * C79934);
    const double C48411 =
        (C78607 + (xAB * C78520)) + (xAB * (C78520 + (xAB * C80988)));
    const double res34 = (1.5 * C48411) - (1.5 * C49694);
    gx[13] += res34;
    gy[12] += res34;
    const double C34844 = C79706 + (xAB * C79656);
    const double C87397 =
        (-(((C84616 * C87326) * cnst1) + ((C89046 * C91951) * cnst38))) * p;
    const double C78631 =
        ((3 * cnst317) - ((C84722 * C87366) * cnst3)) - (C87397 * cnst3);
    const double C25311 = (C78631 + (zAB * C78470)) + (xAB * C77631);
    const double res35 = (1.5 * C25311) - (1.5 * C34844);
    gy[69] += res35;
    gx[70] += res35;
    const double C59594 = C80075 + (yAB * C80076);
    const double C58311 =
        (C78631 + (xAB * C78568)) + (xAB * (C78568 + (xAB * C79233)));
    const double res36 = (1.5 * C58311) - (1.5 * C59594);
    gy[57] += res36;
    gx[58] += res36;
    const double C27327 = C81466 + (yAB * C81393);
    const double C86509 =
        (3 * cnst941) - (((C86464 * C87321) * cnst1) + (C91897 * C92004));
    const double C80633 =
        ((3 * C87481) - ((C86464 * C87367) * cnst3)) - ((C86509 * p) * cnst3);
    const double C90915 = (3 * cnst2352) - (((C90667 * C87321) * cnst1) +
                                            ((C91344 * C91950) * cnst38));
    const double C87487 = ((C92027 - ((C86509 * C87326) * cnst1)) -
                           ((C90915 * C91951) * cnst38)) *
                          p;
    const double C80760 =
        ((1.5 * cnst1348) - ((C86583 * C87367) * cnst3)) - (C87487 * cnst3);
    const double C37594 = (C80760 + (zAB * C80633)) + (yAB * C79674);
    const double res37 = (1.5 * C27327) - (1.5 * C37594);
    gz[64] += res37;
    gy[65] += res37;
    const double C68577 =
        (C82417 + (xAB * C82943)) + (xAB * (C82943 + (xAB * C83124)));
    const double C70594 = (C80760 + (yAB * C80681)) + (yAB * C80238);
    const double res38 = (1.5 * C68577) - (1.5 * C70594);
    gz[28] += res38;
    gy[29] += res38;
    const double C79647 = C80633 + (yAB * C80592);
    const double cnst2770 =
        ((-(((C86509 * C87318) * cnst1) + ((C90915 * C91944) * cnst38))) * p) *
        cnst3;
    const double C79698 =
        (((3 * cnst621) - ((C86448 * C87367) * cnst3)) - cnst2770) +
        (yAB * C80584);
    const double C34294 = C79698 + (xAB * C79647);
    const double C79494 = C80417 + (yAB * C82240);
    const double C80496 = (C87478 - ((C86035 * C87367) * cnst3)) - C87510;
    const double C24394 = (C80496 + (yAB * C82232)) + (xAB * C79494);
    const double res39 = (1.5 * C24394) - (1.5 * C34294);
    gz[61] += res39;
    gy[62] += res39;
    const double C50794 = C79698 + (yAB * C79950);
    const double C49144 =
        (C80496 + (xAB * C80417)) + (xAB * (C80417 + (xAB * C81018)));
    const double res40 = (1.5 * C49144) - (1.5 * C50794);
    gz[13] += res40;
    gy[14] += res40;
    const double C81510 = C82482 + (yAB * C82441);
    const double C77817 =
        ((C87494 - ((C86448 * C87366) * cnst3)) - C87511) + (yAB * C78703);
    const double C34111 = C77817 + (xAB * C81510);
    const double C77613 = C78536 + (yAB * C78495);
    const double C85974 = ((3 * (C85990 - cnst726)) * cnst92) -
                          (((C85973 * C87318) * cnst1) + (C91892 * C92001));
    const double C78487 =
        ((3 * C87469) - ((C85973 * C87366) * cnst3)) - ((C85974 * p) * cnst3);
    const double C90491 =
        ((3 * (C90463 - cnst742)) * cnst92) -
        (((C90477 * C87318) * cnst1) + ((C91249 * C91944) * cnst38));
    const double cnst2825 =
        ((-(((C85974 * C87321) * cnst1) + ((C90491 * C91950) * cnst38))) * p) *
        cnst3;
    const double C78615 =
        ((3 * cnst759) - ((C86035 * C87366) * cnst3)) - cnst2825;
    const double C24211 = (C78615 + (yAB * C78487)) + (xAB * C77613);
    const double res41 = (1.5 * C24211) - (1.5 * C34111);
    gz[60] += res41;
    gx[62] += res41;
    const double C50611 = C77817 + (yAB * C78069);
    const double C48961 =
        (C78615 + (xAB * C78536)) + (xAB * (C78536 + (xAB * C79137)));
    const double res42 = (1.5 * C48961) - (1.5 * C50611);
    gz[12] += res42;
    gx[14] += res42;
    const double C35027 = C81587 + (xAB * C81537);
    const double C87463 = ((C92014 - ((C85974 * C87326) * cnst1)) -
                           ((C90491 * C91951) * cnst38)) *
                          p;
    const double C78639 =
        ((1.5 * cnst1442) - ((C86080 * C87366) * cnst3)) - (C87463 * cnst3);
    const double C25861 = (C78639 + (zAB * C78487)) + (xAB * C77640);
    const double res43 = (1.5 * C25861) - (1.5 * C35027);
    gz[69] += res43;
    gx[71] += res43;
    const double C59777 = C81956 + (yAB * C81957);
    const double C58861 =
        (C78639 + (xAB * C78584)) + (xAB * (C78584 + (xAB * C82980)));
    const double res44 = (1.5 * C58861) - (1.5 * C59777);
    gz[57] += res44;
    gx[59] += res44;
    const double C77595 = C78504 + (yAB * C78461);
    const double cnst2863 =
        (-(((C83241 * C87321) * cnst1) + ((C87553 * C92668) * cnst51))) * de;
    const double cnst2873 =
        ((-(((C83228 * C87321) * cnst1) + ((C87572 * C91950) * cnst38))) * p) *
        cnst3;
    const double C78599 =
        ((1.5 * cnst1595) - ((cnst2863 + (C83291 * C87366)) * cnst3)) -
        cnst2873;
    const double C23111 = (C78599 + (yAB * C78453)) + (xAB * C77595);
    const double C78720 = -(((cnst2477 + (C83729 * C87366)) + C87345) * cnst3);
    const double C77748 = C78720 + (yAB * C78679);
    const double cnst2887 =
        (-(((C83788 * C87318) * cnst1) + ((C87924 * C92665) * cnst51))) * de;
    const double C77801 =
        ((C87383 - ((cnst2887 + (C83713 * C87366)) * cnst3)) - C87370) +
        (yAB * C78671);
    const double C33011 = C77801 + (xAB * C77748);
    gx[60] += (1.5 * C23111) - (1.5 * C33011);
    const double C47861 =
        (C78599 + (xAB * C78504)) + (xAB * (C78504 + (xAB * C79107)));
    const double C49511 = C77801 + (yAB * C78053);
    gx[12] += (1.5 * C47861) - (1.5 * C49511);
    const double C79638 = C80617 + (yAB * C80576);
    const double cnst2913 =
        ((-(((C85151 * C87318) * cnst1) + ((C89473 * C91944) * cnst38))) * p) *
        cnst3;
    const double C80704 =
        (((3 * C84752) * cnst0) - ((cnst2887 + (C85090 * C87367)) * cnst3)) -
        cnst2913;
    const double C79690 = C80704 + (yAB * C80568);
    const double C33744 = C79690 + (xAB * C79638);
    const double C79485 = C80401 + (yAB * C80359);
    const double C80351 = -(((cnst2404 + (C84615 * C87367)) + C87395) * cnst3);
    const double cnst2931 = ((C92036 - ((C89032 * C87321) * cnst1)) -
                             ((C89807 * C91950) * cnst38)) *
                            C91950;
    const double cnst2938 =
        (-(((C87553 * C87321) * cnst1) + ((C88349 * C92668) * cnst51))) *
        C91889;
    const double cnst2943 =
        ((cnst2938 * cnst68) - ((C84677 * C87321) * cnst1)) -
        (cnst2931 * cnst38);
    const double C80488 = (C87412 - ((cnst2863 + (C84677 * C87367)) * cnst3)) -
                          (((cnst2943 + C92098) * p) * cnst3);
    const double C23844 = (C80488 + (yAB * C80351)) + (xAB * C79485);
    gy[61] += (1.5 * C23844) - (1.5 * C33744);
    const double C50244 = C79690 + (yAB * C79942);
    const double C48594 =
        (C80488 + (xAB * C80401)) + (xAB * (C80401 + (xAB * C81003)));
    gy[13] += (1.5 * C48594) - (1.5 * C50244);
    const double C82257 =
        -(((cnst2387 + (C85990 * C87368)) + (C86095 * p)) * cnst3);
    const double C81402 = C82346 + (zAB * C82257);
    const double C27877 = C81474 + (yAB * C81402);
    const double C82473 =
        -(((cnst2378 + (C86419 * C87368)) + (C86494 * p)) * cnst3);
    const double C81555 = C82562 + (zAB * C82473);
    const double C82514 = -(((cnst2477 + (C86464 * C87368)) + C87488) * cnst3);
    const double C86629 = ((C92028 - ((C86583 * C87326) * cnst1)) -
                           ((C91009 * C91951) * cnst38)) +
                          C92108;
    const double C82641 = (C87494 - ((cnst2497 + (C86583 * C87368)) * cnst3)) -
                          ((C86629 * p) * cnst3);
    const double C37777 = (C82641 + (zAB * C82514)) + (yAB * C81555);
    gz[65] += (1.5 * C27877) - (1.5 * C37777);
    const double C69127 =
        (C82425 + (xAB * C82958)) + (xAB * (C82958 + (xAB * C83139)));
    const double C70777 = (C82641 + (yAB * C82562)) + (yAB * C82119);
    gz[29] += (1.5 * C69127) - (1.5 * C70777);
    const double C81528 = C82514 + (yAB * C82473);
    const double C81579 =
        (yAB * C82465) - (((cnst2887 + (C86448 * C87368)) + C87495) * cnst3);
    const double C34477 = C81579 + (xAB * C81528);
    const double C81375 = C82298 + (yAB * C82257);
    const double C82249 = -(((cnst2404 + (C85973 * C87368)) + C87464) * cnst3);
    const double C82377 = -(((cnst2863 + (C86035 * C87368)) + C87479) * cnst3);
    const double C24577 = (C82377 + (yAB * C82249)) + (xAB * C81375);
    gz[62] += (1.5 * C24577) - (1.5 * C34477);
    const double C50977 = C81579 + (yAB * C81831);
    const double C49327 =
        (C82377 + (xAB * C82298)) + (xAB * (C82298 + (xAB * C82899)));
    gz[14] += (1.5 * C49327) - (1.5 * C50977);
    const double C36127 = C81603 + (xAB * C81555);
    const double C86203 = ((C92058 - ((C86080 * C87326) * cnst1)) -
                           ((C90739 * C91951) * cnst38)) +
                          C92107;
    const double C82401 = (C87478 - ((cnst2426 + (C86080 * C87368)) * cnst3)) -
                          ((C86203 * p) * cnst3);
    const double C26227 = (C82401 + (zAB * C82249)) + (xAB * C81402);
    gz[71] += (1.5 * C26227) - (1.5 * C36127);
    const double C60877 = C81974 + (yAB * C81975);
    const double C59227 =
        (C82401 + (xAB * C82346)) + (xAB * (C82346 + (xAB * C83010)));
    gz[59] += (1.5 * C59227) - (1.5 * C60877);
    const double cnst3034 = std::sqrt(3);
    const double cnst3035 = C84100 * de;
    const double C78895 = -(((cnst3035 + (C84088 * C87366)) + C87357) * cnst3);
    const double C84236 = ((C92266 - cnst160) * cnst1) -
                          (((C84100 * C87326) * cnst1) + (C91899 * C92669));
    const double cnst3047 = C84236 * de;
    const double C78981 = -(((cnst3047 + (C84163 * C87366)) + C87360) * cnst3);
    const double C77928 = C78981 + (zAB * C78895);
    const double C87386 = C84163 * cnst0;
    const double cnst3059 =
        (-(((C84236 * C87318) * cnst1) + ((C88183 * C92665) * cnst51))) * de;
    const double C77978 =
        ((C87386 - ((cnst3059 + (C84147 * C87366)) * cnst3)) - C87374) +
        (zAB * C78887);
    const double cnst3065 = 0.5 * cnst3034;
    gx[39] += (cnst3034 * (C77978 + (xAB * C77928))) -
              ((cnst3065 * C34661) + (cnst3065 * C24761));
    gx[51] += (cnst3034 * (C77978 + (zAB * C78221))) -
              ((cnst3065 * C59411) + (cnst3065 * C57761));
    const double C80792 = -(((cnst3035 + (C85457 * C87367)) + C87433) * cnst3);
    const double C80878 = -(((cnst3047 + (C85531 * C87367)) + C87435) * cnst3);
    const double C79818 = C80878 + (zAB * C80792);
    const double C87439 = C85531 * cnst0;
    const double cnst3090 =
        (-(((C84236 * C87321) * cnst1) + ((C88183 * C92668) * cnst51))) * de;
    const double C79891 =
        ((C87439 - ((cnst3090 + (C85574 * C87367)) * cnst3)) - C87453) +
        (zAB * C80831);
    gy[34] += (cnst3034 * (C79891 + (yAB * C79818))) -
              ((cnst3065 * C37044) + (cnst3065 * C27144));
    gy[22] += (cnst3034 * (C79891 + (zAB * C80254))) -
              ((cnst3065 * C70044) + (cnst3065 * C68394));
    const double C26411 = C77696 + (yAB * C77622);
    const double C78863 = -(((cnst2497 + (C83850 * C87366)) + C87356) * cnst3);
    const double C36311 = (C78863 + (zAB * C78720)) + (yAB * C77775);
    gx[63] += (1.5 * C26411) - (1.5 * C36311);
    const double C67661 =
        (C78647 + (xAB * C79166)) + (xAB * (C79166 + (xAB * C79347)));
    const double C69311 = (C78863 + (yAB * C78768)) + (yAB * C78339);
    gx[27] += (1.5 * C67661) - (1.5 * C69311);
    const double C82657 =
        ((C84162 * cnst3) - ((C84088 * C87368) * cnst3)) - (C91893 * C87386);
    const double C84223 =
        (3 * C92079) - (((C84163 * C87326) * cnst1) + (C91899 * C91959));
    const double C82743 =
        ((3 * C87385) - ((C84163 * C87368) * cnst3)) - ((C84223 * p) * cnst3);
    const double C81690 = C82743 + (zAB * C82657);
    const double C88253 = (3 * C92086) - (((C87872 * C87326) * cnst1) +
                                          ((C88563 * C91951) * cnst38));
    const double C87363 =
        (-(((C84223 * C87321) * cnst1) + ((C88253 * C91950) * cnst38))) * p;
    const double C81764 =
        (((3 * cnst1543) - ((C84207 * C87368) * cnst3)) - (C87363 * cnst3)) +
        (zAB * C82697);
    const double res45 = (cnst3034 * (C81764 + (yAB * C81690))) -
                         ((cnst3065 * C36677) + (cnst3065 * C27511));
    gx[35] += res45;
    gz[33] += res45;
    const double res46 = (cnst3034 * (C81764 + (zAB * C82127))) -
                         ((cnst3065 * C69677) + (cnst3065 * C68761));
    gx[23] += res46;
    gz[21] += res46;
    const double C35394 = C79714 + (xAB * C79665);
    const double C80512 = -(((cnst2426 + (C84722 * C87367)) + C87413) * cnst3);
    const double C25494 = (C80512 + (zAB * C80351)) + (xAB * C79512);
    gy[70] += (1.5 * C25494) - (1.5 * C35394);
    const double C60144 = C80084 + (yAB * C80085);
    const double C58494 =
        (C80512 + (xAB * C80449)) + (xAB * (C80449 + (xAB * C81114)));
    gy[58] += (1.5 * C58494) - (1.5 * C60144);
    const double C80776 = -(((C84088 * C87367) + C87359) * cnst3);
    const double C80862 = -(((C84163 * C87367) + C87361) * cnst3);
    const double C79809 = C80862 + (zAB * C80776);
    const double C79883 =
        ((C87386 - ((C84207 * C87367) * cnst3)) - C87381) + (zAB * C80816);
    const double res47 = (cnst3034 * (C79883 + (yAB * C79809))) -
                         ((cnst3065 * C36494) + (cnst3065 * C26961));
    gx[34] += res47;
    gy[33] += res47;
    const double res48 = (cnst3034 * (C79883 + (zAB * C80246))) -
                         ((cnst3065 * C69494) + (cnst3065 * C68211));
    gx[22] += res48;
    gy[21] += res48;
    const double C82673 =
        ((C85530 * cnst3) - ((C85457 * C87368) * cnst3)) - (C91893 * C87439);
    const double C85589 =
        (3 * C92100) - (((C85531 * C87326) * cnst1) + (C91899 * C91993));
    const double C82759 =
        ((3 * C87430) - ((C85531 * C87368) * cnst3)) - ((C85589 * p) * cnst3);
    const double C81699 = C82759 + (zAB * C82673);
    const double C89712 = (3 * C92103) - (((C89338 * C87326) * cnst1) +
                                          ((C90025 * C91951) * cnst38));
    const double cnst3234 =
        ((-(((C85589 * C87318) * cnst1) + ((C89712 * C91944) * cnst38))) * p) *
        cnst3;
    const double C81748 =
        (((3 * cnst1674) - ((C85515 * C87368) * cnst3)) - cnst3234) +
        (zAB * C82665);
    const double res49 = (cnst3034 * (C81748 + (xAB * C81699))) -
                         ((cnst3065 * C35944) + (cnst3065 * C25677));
    gy[41] += res49;
    gz[40] += res49;
    const double res50 = (cnst3034 * (C81748 + (zAB * C81991))) -
                         ((cnst3065 * C60694) + (cnst3065 * C58677));
    gy[53] += res50;
    gz[52] += res50;
    const double C79782 = C80816 + (yAB * C80776);
    const double res51 =
        (cnst3034 * ((C80909 + (yAB * C78903)) + (xAB * C79782))) -
        ((cnst3065 * C33194) + (cnst3065 * C23661));
    gx[31] += res51;
    gy[30] += res51;
    const double res52 = (cnst3034 * (C79958 + (zAB * C79959))) -
                         ((cnst3065 * C49694) + (cnst3065 * C48411));
    gx[7] += res52;
    gy[6] += res52;
    const double C77986 =
        ((C87439 - ((C85515 * C87366) * cnst3)) - C87448) + (zAB * C78903);
    const double res53 = (cnst3034 * (C77986 + (xAB * C79809))) -
                         ((cnst3065 * C34844) + (cnst3065 * C25311));
    gy[39] += res53;
    gx[40] += res53;
    const double res54 = (cnst3034 * (C77986 + (zAB * C78229))) -
                         ((cnst3065 * C59594) + (cnst3065 * C58311));
    gy[51] += res54;
    gx[52] += res54;
    const double C88249 = (3 * C92690) - (((C88183 * C87326) * cnst1) +
                                          ((C88559 * C92670) * cnst51));
    const double C92031 = (C88249 * C91889) * cnst68;
    const double C87437 = ((C92031 - ((C85589 * C87321) * cnst1)) -
                           ((C89712 * C91950) * cnst38)) *
                          p;
    const double C81772 =
        (((1.5 * cnst1219) - ((C85574 * C87368) * cnst3)) - (C87437 * cnst3)) +
        (zAB * C82712);
    const double res55 = (cnst3034 * (C81772 + (yAB * C81699))) -
                         ((cnst3065 * C37594) + (cnst3065 * C27327));
    gz[34] += res55;
    gy[35] += res55;
    const double res56 = (cnst3034 * (C81772 + (zAB * C82135))) -
                         ((cnst3065 * C70594) + (cnst3065 * C68577));
    gz[22] += res56;
    gy[23] += res56;
    const double C81672 = C82712 + (yAB * C82673);
    const double res57 =
        (cnst3034 * ((C82798 + (yAB * C82665)) + (xAB * C81672))) -
        ((cnst3065 * C34294) + (cnst3065 * C24394));
    gz[31] += res57;
    gy[32] += res57;
    const double res58 = (cnst3034 * (C81848 + (zAB * C81849))) -
                         ((cnst3065 * C50794) + (cnst3065 * C49144));
    gz[7] += res58;
    gy[8] += res58;
    const double C81663 = C82697 + (yAB * C82657);
    const double res59 =
        (cnst3034 * ((C82790 + (yAB * C82649)) + (xAB * C81663))) -
        ((cnst3065 * C34111) + (cnst3065 * C24211));
    gz[30] += res59;
    gx[32] += res59;
    const double res60 = (cnst3034 * (C81839 + (zAB * C81840))) -
                         ((cnst3065 * C50611) + (cnst3065 * C48961));
    gz[6] += res60;
    gx[8] += res60;
    const double C87362 = ((C92031 - ((C84223 * C87318) * cnst1)) -
                           ((C88253 * C91944) * cnst38)) *
                          p;
    const double C81740 =
        (((3 * cnst1113) - ((C84147 * C87368) * cnst3)) - (C87362 * cnst3)) +
        (zAB * C82649);
    const double res61 = (cnst3034 * (C81740 + (xAB * C81690))) -
                         ((cnst3065 * C35027) + (cnst3065 * C25861));
    gz[39] += res61;
    gx[41] += res61;
    const double res62 = (cnst3034 * (C81740 + (zAB * C81983))) -
                         ((cnst3065 * C59777) + (cnst3065 * C58861));
    gz[51] += res62;
    gx[53] += res62;
    const double C77901 = C78935 + (yAB * C78895);
    gx[30] += (cnst3034 * ((C79028 + (yAB * C78887)) + (xAB * C77901))) -
              ((cnst3065 * C33011) + (cnst3065 * C23111));
    gx[6] += (cnst3034 * (C78077 + (zAB * C78078))) -
             ((cnst3065 * C49511) + (cnst3065 * C47861));
    const double C79791 = C80831 + (yAB * C80792);
    gy[31] += (cnst3034 * ((C80917 + (yAB * C80784)) + (xAB * C79791))) -
              ((cnst3065 * C33744) + (cnst3065 * C23844));
    gy[7] += (cnst3034 * (C79967 + (zAB * C79968))) -
             ((cnst3065 * C50244) + (cnst3065 * C48594));
    const double C82689 =
        ((C86888 * cnst3) - ((cnst3035 + (C86815 * C87368)) * cnst3)) -
        ((C86889 * p) * cnst3);
    const double C86947 =
        ((C92030 - ((C86889 * C87326) * cnst1)) - (C91899 * C92006)) +
        (3 * C92109);
    const double C82775 =
        (((3 * C86815) * cnst0) - ((cnst3047 + (C86889 * C87368)) * cnst3)) -
        ((C86947 * p) * cnst3);
    const double C81708 = C82775 + (zAB * C82689);
    const double C91154 = ((C92044 - ((C90781 * C87326) * cnst1)) -
                           ((C91466 * C91951) * cnst38)) +
                          (3 * C92112);
    const double cnst3408 =
        ((-(((C86947 * C87321) * cnst1) + ((C91154 * C91950) * cnst38))) * p) *
        cnst3;
    const double C82854 =
        (((3 * C86628) * cnst0) - ((cnst3090 + (C86932 * C87368)) * cnst3)) -
        cnst3408;
    const double C81780 = C82854 + (zAB * C82727);
    gz[35] += (cnst3034 * (C81780 + (yAB * C81708))) -
              ((cnst3065 * C37777) + (cnst3065 * C27877));
    gz[23] += (cnst3034 * (C81780 + (zAB * C82143))) -
              ((cnst3065 * C70777) + (cnst3065 * C69127));
    const double C81681 = C82727 + (yAB * C82689);
    gz[32] += (cnst3034 * ((C82806 + (yAB * C82681)) + (xAB * C81681))) -
              ((cnst3065 * C34477) + (cnst3065 * C24577));
    gz[8] += (cnst3034 * (C81857 + (zAB * C81858))) -
             ((cnst3065 * C50977) + (cnst3065 * C49327));
    const double cnst3443 =
        ((-(((C86947 * C87318) * cnst1) + ((C91154 * C91944) * cnst38))) * p) *
        cnst3;
    const double C82830 =
        (((3 * C86201) * cnst0) - ((cnst3059 + (C86873 * C87368)) * cnst3)) -
        cnst3443;
    const double C81756 = C82830 + (zAB * C82681);
    gz[41] += (cnst3034 * (C81756 + (xAB * C81708))) -
              ((cnst3065 * C36127) + (cnst3065 * C26227));
    gz[53] += (cnst3034 * (C81756 + (zAB * C81999))) -
              ((cnst3065 * C60877) + (cnst3065 * C59227));
    const double C78002 =
        (zAB * C78935) - (((cnst3090 + (C84207 * C87366)) + C87364) * cnst3);
    gx[33] += (cnst3034 * (C78002 + (yAB * C77928))) -
              ((cnst3065 * C36311) + (cnst3065 * C26411));
    gx[21] += (cnst3034 * (C78002 + (zAB * C78365))) -
              ((cnst3065 * C69311) + (cnst3065 * C67661));
    const double C79867 =
        (zAB * C80784) - (((cnst3059 + (C85515 * C87367)) + C87438) * cnst3);
    gy[40] += (cnst3034 * (C79867 + (xAB * C79818))) -
              ((cnst3065 * C35394) + (cnst3065 * C25494));
    gy[52] += (cnst3034 * (C79867 + (zAB * C80110))) -
              ((cnst3065 * C60144) + (cnst3065 * C58494));
    const double C83771 = (3 * cnst1812) - (((C83788 * C87321) * cnst1) +
                                            ((C87924 * C92668) * cnst51));
    const double cnst3493 = C83771 * de;
    const double C85181 = ((C92027 - ((C85151 * C87321) * cnst1)) -
                           ((C89473 * C91950) * cnst38)) +
                          (4 * C92099);
    const double C80616 =
        (((2 * C85106) * cnst3) - ((cnst3493 + (C85151 * C87367)) * cnst3)) -
        ((C85181 * p) * cnst3);
    const double C30444 = (C80616 + (yAB * C80617)) + (yAB * C79638);
    const double C28794 =
        (C80400 + (xAB * C80568)) + (xAB * (C80568 + (xAB * C80576)));
    const double C20544 = C79484 + (yAB * C79485);
    const double C83223 =
        ((3 * (C83257 - cnst278)) * cnst92) -
        (((C83241 * C87318) * cnst1) + ((C87553 * C92665) * cnst51));
    const double cnst3525 = C83223 * de;
    const double C18894 =
        ((xAB * C80351) - (((cnst3525 + (C84616 * C87367)) + C87394) * cnst3)) +
        (xAB * (C80351 + (xAB * C80359)));
    gy[73] += (((0.75 * C18894) - (0.75 * C20544)) - (0.75 * C28794)) +
              (0.75 * C30444);
    const double C86539 = (4 * C92108) - (((C86509 * C87321) * cnst1) +
                                          ((C90915 * C91950) * cnst38));
    const double C79646 = (((4 * C87494) - ((C86509 * C87367) * cnst3)) -
                           ((C86539 * p) * cnst3)) +
                          (yAB * C80633);
    const double C30994 = C79646 + (yAB * C79647);
    const double C29344 =
        (C80416 + (xAB * C80584)) + (xAB * (C80584 + (xAB * C80592)));
    const double C19077 =
        ((xAB * C82232) - (((C84616 * C87368) + C87397) * cnst3)) +
        (xAB * (C82232 + (xAB * C82240)));
    const double C21094 = C79493 + (yAB * C79494);
    const double res63 =
        (((0.75 * C19077) - (0.75 * C21094)) - (0.75 * C29344)) +
        (0.75 * C30994);
    gz[73] += res63;
    gy[74] += res63;
    const double C30077 =
        ((yAB * C82482) - (((C83775 * C87368) + C87349) * cnst3)) +
        (yAB * C81510);
    const double C29161 =
        (C78535 + (xAB * C78703)) + (xAB * (C78703 + (xAB * C82441)));
    const double C20911 = C77612 + (yAB * C77613);
    const double C85975 = (4 * C92107) - (((C85974 * C87318) * cnst1) +
                                          ((C90491 * C91944) * cnst38));
    const double C77585 = (((4 * C87478) - ((C85974 * C87366) * cnst3)) -
                           ((C85975 * p) * cnst3)) +
                          (xAB * C78487);
    const double C19261 = C77585 + (xAB * (C78487 + (xAB * C78495)));
    const double res64 =
        (((0.75 * C19261) - (0.75 * C20911)) - (0.75 * C29161)) +
        (0.75 * C30077);
    gz[72] += res64;
    gx[74] += res64;
    const double C83806 = (4 * C92078) - (((C83775 * C87321) * cnst1) +
                                          ((C88009 * C91950) * cnst38));
    const double C79628 = (((4 * C87383) - ((C83775 * C87367) * cnst3)) -
                           ((C83806 * p) * cnst3)) +
                          (yAB * C80601);
    const double C29894 = C79628 + (yAB * C79629);
    const double C28244 =
        (C80384 + (xAB * C80552)) + (xAB * (C80552 + (xAB * C80560)));
    const double C84617 = (4 * C92098) - (((C84616 * C87318) * cnst1) +
                                          ((C89046 * C91944) * cnst38));
    const double C77576 = (((4 * C87412) - ((C84616 * C87366) * cnst3)) -
                           ((C84617 * p) * cnst3)) +
                          (xAB * C78470);
    const double C18711 = C77576 + (xAB * (C78470 + (xAB * C78478)));
    const double C19994 = C79475 + (yAB * C77604);
    const double res65 =
        (((0.75 * C18711) - (0.75 * C19994)) - (0.75 * C28244)) +
        (0.75 * C29894);
    gy[72] += res65;
    gx[73] += res65;
    const double C31177 =
        ((yAB * C82514) - (((cnst3493 + (C86509 * C87368)) + C87487) * cnst3)) +
        (yAB * C81528);
    const double C29527 =
        (C82297 + (xAB * C82465)) + (xAB * (C82465 + (xAB * C82473)));
    const double C19627 =
        ((xAB * C82249) - (((cnst3525 + (C85974 * C87368)) + C87463) * cnst3)) +
        (xAB * (C82249 + (xAB * C82257)));
    const double C21277 = C81374 + (yAB * C81375);
    gz[74] += (((0.75 * C19627) - (0.75 * C21277)) - (0.75 * C29527)) +
              (0.75 * C31177);
    const double C29711 =
        ((yAB * C78720) - (((cnst3493 + (C83775 * C87366)) + C87348) * cnst3)) +
        (yAB * C77748);
    const double C28061 =
        (C78503 + (xAB * C78671)) + (xAB * (C78671 + (xAB * C78679)));
    const double C19811 = C77594 + (yAB * C77595);
    const double C83229 = ((C92014 - ((C83228 * C87318) * cnst1)) -
                           ((C87572 * C91944) * cnst38)) +
                          (4 * C92077);
    const double C78452 =
        (((2 * C83227) * cnst3) - ((cnst3525 + (C83228 * C87366)) * cnst3)) -
        ((C83229 * p) * cnst3);
    const double C18162 =
        (C78452 + (xAB * C78453)) + (xAB * (C78453 + (xAB * C78461)));
    gx[72] += (((0.75 * C18162) - (0.75 * C19811)) - (0.75 * C28061)) +
              (0.75 * C29711);
    const double C40344 = (C80664 + (yAB * C80831)) + (yAB * C79791);
    const double C38694 =
        (C80448 + (xAB * C80784)) + (xAB * (C80784 + (xAB * C80792)));
    const double cnst3696 = 0.25 * cnst3034;
    const double cnst3697 = cnst3696 * C30444;
    const double cnst3698 = cnst3696 * C28794;
    const double cnst3699 = cnst3696 * C20544;
    const double cnst3700 = cnst3696 * C18894;
    gy[43] += ((((cnst3699 - cnst3700) - cnst3698) + cnst3697) +
               (cnst3065 * C38694)) -
              (cnst3065 * C40344);
    const double C32094 = C79664 + (zAB * C79665);
    const double C22194 = C79511 + (zAB * C79512);
    gy[67] += ((((cnst3065 * C22194) - (cnst3699 + cnst3700)) + cnst3698) +
               cnst3697) -
              (cnst3065 * C32094);
    const double C40527 = (C82545 + (yAB * C82712)) + (yAB * C81672);
    const double C38877 =
        (C82329 + (xAB * C82665)) + (xAB * (C82665 + (xAB * C82673)));
    const double cnst3720 = cnst3696 * C30994;
    const double cnst3721 = cnst3696 * C29344;
    const double cnst3722 = cnst3696 * C19077;
    const double cnst3723 = cnst3696 * C21094;
    const double res66 = ((((cnst3723 - cnst3722) - cnst3721) + cnst3720) +
                          (cnst3065 * C38877)) -
                         (cnst3065 * C40527);
    gz[43] += res66;
    gy[44] += res66;
    const double C32277 = C81545 + (zAB * C79674);
    const double C22377 = C81392 + (zAB * C81393);
    const double res67 =
        ((((cnst3065 * C22377) - (cnst3723 + cnst3722)) + cnst3721) +
         cnst3720) -
        (cnst3065 * C32277);
    gz[67] += res67;
    gy[68] += res67;
    const double C39977 = (C82529 + (yAB * C82697)) + (yAB * C81663);
    const double C38327 =
        (C82313 + (xAB * C82649)) + (xAB * (C82649 + (xAB * C82657)));
    const double cnst3743 = cnst3696 * C30077;
    const double cnst3744 = cnst3696 * C29161;
    const double cnst3745 = cnst3696 * C20911;
    const double cnst3746 = cnst3696 * C19261;
    const double res68 = ((((cnst3745 - cnst3746) - cnst3744) + cnst3743) +
                          (cnst3065 * C38327)) -
                         (cnst3065 * C39977);
    gz[42] += res68;
    gx[44] += res68;
    const double C31727 = C81536 + (zAB * C81537);
    const double C21827 = C81383 + (zAB * C77640);
    const double res69 =
        ((((cnst3065 * C21827) - (cnst3745 + cnst3746)) + cnst3744) +
         cnst3743) -
        (cnst3065 * C31727);
    gz[66] += res69;
    gx[68] += res69;
    const double C39794 = (C80648 + (yAB * C80816)) + (yAB * C79782);
    const double C38511 =
        (C78567 + (xAB * C78903)) + (xAB * (C78903 + (xAB * C80776)));
    const double cnst3766 = cnst3696 * C29894;
    const double cnst3767 = cnst3696 * C28244;
    const double cnst3768 = cnst3696 * C18711;
    const double cnst3769 = cnst3696 * C19994;
    const double res70 = ((((cnst3769 - cnst3768) - cnst3767) + cnst3766) +
                          (cnst3065 * C38511)) -
                         (cnst3065 * C39794);
    gy[42] += res70;
    gx[43] += res70;
    const double C31544 = C79655 + (zAB * C79656);
    const double C22011 = C77630 + (zAB * C77631);
    const double res71 =
        ((((cnst3065 * C22011) - (cnst3769 + cnst3768)) + cnst3767) +
         cnst3766) -
        (cnst3065 * C31544);
    gy[66] += res71;
    gx[67] += res71;
    const double C41077 = (C82561 + (yAB * C82727)) + (yAB * C81681);
    const double C39427 =
        (C82345 + (xAB * C82681)) + (xAB * (C82681 + (xAB * C82689)));
    const double cnst3789 = cnst3696 * C31177;
    const double cnst3790 = cnst3696 * C29527;
    const double cnst3791 = cnst3696 * C19627;
    const double cnst3792 = cnst3696 * C21277;
    gz[44] += ((((cnst3792 - cnst3791) - cnst3790) + cnst3789) +
               (cnst3065 * C39427)) -
              (cnst3065 * C41077);
    const double C32827 = C81554 + (zAB * C81555);
    const double C22927 = C81401 + (zAB * C81402);
    gz[68] += ((((cnst3065 * C22927) - (cnst3792 + cnst3791)) + cnst3790) +
               cnst3789) -
              (cnst3065 * C32827);
    const double C39611 = (C78767 + (yAB * C78935)) + (yAB * C77901);
    const double C37961 =
        (C78551 + (xAB * C78887)) + (xAB * (C78887 + (xAB * C78895)));
    const double cnst3812 = cnst3696 * C29711;
    const double cnst3813 = cnst3696 * C28061;
    const double cnst3814 = cnst3696 * C19811;
    const double cnst3815 = cnst3696 * C18162;
    gx[42] += ((((cnst3814 - cnst3815) - cnst3813) + cnst3812) +
               (cnst3065 * C37961)) -
              (cnst3065 * C39611);
    const double C31361 = C77774 + (zAB * C77775);
    const double C21461 = C77621 + (zAB * C77622);
    gx[66] += ((((cnst3065 * C21461) - (cnst3814 + cnst3815)) + cnst3813) +
               cnst3812) -
              (cnst3065 * C31361);
    const double C84219 = (3 * C92688) - (((C84236 * C87326) * cnst1) +
                                          ((C88183 * C92670) * cnst51));
    const double cnst3836 = C84219 * de;
    const double C41994 =
        ((zAB * C80878) - (((cnst3836 + (C85589 * C87367)) + C87437) * cnst3)) +
        (zAB * C79818);
    const double cnst3851 =
        (((0.25 * C18894) + (0.25 * C20544)) - (0.5 * C22194)) +
        (0.25 * C28794);
    const double cnst3855 =
        (((cnst3851 + (0.25 * C30444)) - (0.5 * C32094)) - (0.5 * C38694)) -
        (0.5 * C40344);
    gy[37] += cnst3855 + C41994;
    const double C85648 = (4 * C92101) - (((C85589 * C87326) * cnst1) +
                                          ((C89712 * C91951) * cnst38));
    const double C81698 = (((4 * C87439) - ((C85589 * C87368) * cnst3)) -
                           ((C85648 * p) * cnst3)) +
                          (zAB * C82759);
    const double cnst3880 =
        (((0.25 * C19077) + (0.25 * C21094)) - (0.5 * C22377)) +
        (0.25 * C29344);
    const double cnst3884 =
        (((cnst3880 + (0.25 * C30994)) - (0.5 * C32277)) - (0.5 * C38877)) -
        (0.5 * C40527);
    const double res72 = cnst3884 + (C81698 + (zAB * C81699));
    gz[37] += res72;
    gy[38] += res72;
    const double C84283 = (4 * C92080) - (((C84223 * C87326) * cnst1) +
                                          ((C88253 * C91951) * cnst38));
    const double C81689 = (((4 * C87386) - ((C84223 * C87368) * cnst3)) -
                           ((C84283 * p) * cnst3)) +
                          (zAB * C82743);
    const double cnst3909 =
        (((0.25 * C19261) + (0.25 * C20911)) - (0.5 * C21827)) +
        (0.25 * C29161);
    const double cnst3913 =
        (((cnst3909 + (0.25 * C30077)) - (0.5 * C31727)) - (0.5 * C38327)) -
        (0.5 * C39977);
    const double res73 = cnst3913 + (C81689 + (zAB * C81690));
    gz[36] += res73;
    gx[38] += res73;
    const double C41444 =
        ((zAB * C80862) - (((C84223 * C87367) + C87363) * cnst3)) +
        (zAB * C79809);
    const double cnst3929 =
        (((0.25 * C18711) + (0.25 * C19994)) - (0.5 * C22011)) +
        (0.25 * C28244);
    const double cnst3933 =
        (((cnst3929 + (0.25 * C29894)) - (0.5 * C31544)) - (0.5 * C38511)) -
        (0.5 * C39794);
    const double res74 = cnst3933 + C41444;
    gy[36] += res74;
    gx[37] += res74;
    const double C87006 = ((C92031 - ((C86947 * C87326) * cnst1)) -
                           ((C91154 * C91951) * cnst38)) +
                          (4 * C92110);
    const double C82774 =
        (((2 * C86889) * cnst3) - ((cnst3836 + (C86947 * C87368)) * cnst3)) -
        ((C87006 * p) * cnst3);
    const double cnst3961 =
        (((0.25 * C19627) + (0.25 * C21277)) - (0.5 * C22927)) +
        (0.25 * C29527);
    const double cnst3965 =
        (((cnst3961 + (0.25 * C31177)) - (0.5 * C32827)) - (0.5 * C39427)) -
        (0.5 * C41077);
    gz[38] += cnst3965 + ((C82774 + (zAB * C82775)) + (zAB * C81708));
    const double C41261 =
        ((zAB * C78981) - (((cnst3836 + (C84223 * C87366)) + C87362) * cnst3)) +
        (zAB * C77928);
    const double cnst3982 =
        (((0.25 * C18162) + (0.25 * C19811)) - (0.5 * C21461)) +
        (0.25 * C28061);
    const double cnst3986 =
        (((cnst3982 + (0.25 * C29711)) - (0.5 * C31361)) - (0.5 * C37961)) -
        (0.5 * C39611);
    gx[36] += cnst3986 + C41261;
}
