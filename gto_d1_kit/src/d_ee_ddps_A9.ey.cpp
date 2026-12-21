/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2210_1(const double ae,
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
    const double C89447 = p + q;
    const double C94132 = C89447 * p;
    const double cnst1 = 1 / C94132;
    const double C89446 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C94120 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C94175 = C94120 * C89446;
    const double cnst10 = 1 / (C89446 * (std::sqrt(C89447)));
    const double C94133 = std::pow(Pi, 2.5);
    const double C94198 = 4 * C94133;
    const double C94130 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst17 =
        -(((ce * de) * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst17);
    const double C94129 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C94129 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C94280 = kcd * (kab * C94129);
    const double C94343 = C94130 * C94280;
    const double C94115 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C94135 = bs[2];
    const double C94197 = kcd * (kab * C89446);
    const double C94344 = (C94135 * C94197) * ae;
    const double cnst36 =
        ((((xAB * C94343) * cnst2) + ((C94115 * C94344) * cnst1)) * C94198) *
        cnst10;
    const double C89502 = -cnst36;
    const double C89230 = be * yAB;
    const double C94128 = bs[0];
    const double C94341 = C94128 * C94280;
    const double C94342 = (C94130 * C94197) * ae;
    const double cnst45 =
        ((((xAB * C94341) * cnst2) + ((C94115 * C94342) * cnst1)) * C94198) *
        cnst10;
    const double C89501 = -cnst45;
    const double C86556 =
        -(((C89501 * C89230) * cnst2) + ((C89502 * C94175) * cnst1));
    const double C89350 = C86556 * cnst0;
    const double C89235 = be * zAB;
    const double C89277 = C89235 + (de * zCD);
    const double C94122 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C94176 = C94122 * C89446;
    const double C87914 =
        -(((C89501 * C89235) * cnst2) + ((C89502 * C94176) * cnst1));
    const double C94346 = C94135 * C94280;
    const double C94138 = bs[3];
    const double C94347 = (C94138 * C94197) * ae;
    const double cnst68 =
        ((((xAB * C94346) * cnst2) + ((C94115 * C94347) * cnst1)) * C94198) *
        cnst10;
    const double C90278 = -cnst68;
    const double C92582 =
        -(((C89502 * C89235) * cnst2) + ((C90278 * C94176) * cnst1));
    const double cnst75 = (C92582 * C89446) * cnst1;
    const double C89376 =
        (-(((C87914 * C89230) * cnst2) + (C94120 * cnst75))) * cnst6;
    const double C89227 = be * xAB;
    const double cnst80 = 2 * ((C94133 * kab) * kcd);
    const double C89514 = (cnst80 * C94128) * cnst10;
    const double cnst84 = 1 / C89447;
    const double C89515 = (cnst80 * C94130) * cnst10;
    const double C95616 = (C89515 * q) * cnst84;
    const double cnst87 = ((C89514 * C89227) * cnst2) + (C94115 * C95616);
    const double C89496 = -cnst87;
    const double C90290 = (cnst80 * C94135) * cnst10;
    const double C95621 = (C90290 * q) * cnst84;
    const double C89497 = -(((C89515 * C89227) * cnst2) + (C94115 * C95621));
    const double cnst94 = (C89497 * q) * cnst84;
    const double cnst96 = (C89496 - cnst94) * cnst2;
    const double C94335 = ae * cnst96;
    const double C85997 =
        C94335 - (((C87914 * C89235) * cnst2) + (C94122 * cnst75));
    const double C94116 = 2 * p;
    const double cnst103 = 1 / (p * C94132);
    const double C94113 = ae * C89446;
    const double cnst104 = 1 / C94116;
    const double C95639 = (C89515 - C95621) * cnst104;
    const double C89773 = -(((C89515 * C89235) * cnst2) + (C94122 * C95621));
    const double C90688 = (cnst80 * C94138) * cnst10;
    const double C95626 = (C90688 * q) * cnst84;
    const double C92126 = -(((C90290 * C89235) * cnst2) + (C94122 * C95626));
    const double cnst117 = (C92126 * q) * cnst84;
    const double C89725 =
        C95639 - (((C89773 * C89235) * cnst2) + (C94122 * cnst117));
    const double C95641 = (C90290 - C95626) * cnst104;
    const double C94140 = bs[4];
    const double C90882 = (cnst80 * C94140) * cnst10;
    const double C95627 = (C90882 * q) * cnst84;
    const double C93906 = -(((C90688 * C89235) * cnst2) + (C94122 * C95627));
    const double cnst130 = (C93906 * q) * cnst84;
    const double C90485 =
        C95641 - (((C92126 * C89235) * cnst2) + (C94122 * cnst130));
    const double C95625 = (C90485 * q) * cnst84;
    const double C89741 = -(((C89725 * C89227) * cnst2) + (C94115 * C95625));
    const double cnst136 = (C89741 * C94113) * cnst103;
    const double C94182 = C94116 * cnst136;
    const double C86752 = -(((C85997 * C89230) * cnst2) + (C94120 * C94182));
    const double C89340 = C86752 * p;
    const double C82768 = (C89350 - (C89277 * C89376)) - (C89340 * cnst6);
    const double cnst141 = C86752 * cnst6;
    const double C95615 = C94115 * q;
    const double cnst145 = (C92126 - cnst130) * cnst2;
    const double C95620 = C94122 * q;
    const double C95642 = (C90688 - C95627) * cnst104;
    const double C94142 = bs[5];
    const double C90979 = (cnst80 * C94142) * cnst10;
    const double C94045 =
        -(((C90882 * C89235) * cnst2) + ((C90979 * C95620) * cnst84));
    const double C90831 =
        C95642 - (((C93906 * C89235) * cnst2) + ((C94045 * C95620) * cnst84));
    const double C90545 =
        cnst145 - (((C90485 * C89235) * cnst2) + ((C90831 * C95620) * cnst84));
    const double cnst165 = (C89773 - cnst117) * cnst2;
    const double C90143 =
        cnst165 - (((C89725 * C89235) * cnst2) + (C94122 * C95625));
    const double cnst173 =
        (-(((C90143 * C89227) * cnst2) + ((C90545 * C95615) * cnst84))) *
        C94113;
    const double cnst174 = cnst173 * cnst103;
    const double C94184 = C94116 * cnst174;
    const double cnst177 = (C87914 - cnst75) * cnst2;
    const double C86072 =
        cnst177 - (((C85997 * C89235) * cnst2) + (C94122 * C94182));
    const double C87424 = -(((C86072 * C89230) * cnst2) + (C94120 * C94184));
    const double C82393 =
        (C89376 - (C89277 * cnst141)) - ((C87424 * p) * cnst6);
    const double C81622 = C82393 + (zAB * C82768);
    const double cnst190 = ((C89514 * C89230) * cnst2) + (C94120 * C95616);
    const double C89661 = -cnst190;
    const double C89662 = -(((C89515 * C89230) * cnst2) + (C94120 * C95621));
    const double cnst196 = (C89662 * q) * cnst84;
    const double cnst198 = (C89661 - cnst196) * cnst2;
    const double C94356 = ae * cnst198;
    const double C91034 =
        -(((C89502 * C89230) * cnst2) + ((C90278 * C94175) * cnst1));
    const double cnst207 = (C91034 * C89446) * cnst1;
    const double C86541 =
        C94356 - (((C86556 * C89227) * cnst2) + (C94115 * cnst207));
    const double C91907 = -(((C90290 * C89230) * cnst2) + (C94120 * C95626));
    const double cnst217 = (C91907 * q) * cnst84;
    const double cnst219 = (C89662 - cnst217) * cnst2;
    const double C94361 = ae * cnst219;
    const double C94349 = C94138 * C94280;
    const double C94350 = (C94140 * C94197) * ae;
    const double cnst228 =
        ((((xAB * C94349) * cnst2) + ((C94115 * C94350) * cnst1)) * C94198) *
        cnst10;
    const double C90692 = -cnst228;
    const double C91852 =
        -(((C90278 * C89230) * cnst2) + ((C90692 * C94175) * cnst1));
    const double cnst235 = (C91852 * C89446) * cnst1;
    const double C91035 =
        C94361 - (((C91034 * C89227) * cnst2) + (C94115 * cnst235));
    const double cnst239 = (C91035 * C89446) * cnst1;
    const double C87959 = -(((C86541 * C89235) * cnst2) + (C94122 * cnst239));
    const double cnst242 = C87959 * cnst6;
    const double cnst251 =
        ((((yAB * C94343) * cnst2) + ((C94120 * C94344) * cnst1)) * C94198) *
        cnst10;
    const double C91081 = -cnst251;
    const double cnst260 =
        ((((yAB * C94341) * cnst2) + ((C94120 * C94342) * cnst1)) * C94198) *
        cnst10;
    const double C91080 = -cnst260;
    const double C88372 =
        -(((C91080 * C89235) * cnst2) + ((C91081 * C94176) * cnst1));
    const double cnst272 =
        ((((yAB * C94346) * cnst2) + ((C94120 * C94347) * cnst1)) * C94198) *
        cnst10;
    const double C91837 = -cnst272;
    const double C92787 =
        -(((C91081 * C89235) * cnst2) + ((C91837 * C94176) * cnst1));
    const double cnst279 = (C92787 * C89446) * cnst1;
    const double C87366 =
        C94356 - (((C88372 * C89235) * cnst2) + (C94122 * cnst279));
    const double C90128 = -(((C89725 * C89230) * cnst2) + (C94120 * C95625));
    const double C94266 = (C90128 * C94113) * cnst103;
    const double C94217 = C94116 * C94266;
    const double C94359 = (C87366 - C94217) * cnst104;
    const double C94169 = C94115 * C89446;
    const double C90273 = -(((C90290 * C89227) * cnst2) + (C94115 * C95626));
    const double cnst291 = (C90273 * q) * cnst84;
    const double cnst293 = (C89497 - cnst291) * cnst2;
    const double C94340 = ae * cnst293;
    const double C93397 =
        -(((C90278 * C89235) * cnst2) + ((C90692 * C94176) * cnst1));
    const double cnst302 = (C93397 * C89446) * cnst1;
    const double C89729 =
        C94340 - (((C92582 * C89235) * cnst2) + (C94122 * cnst302));
    const double C90529 =
        -(((C90485 * C89227) * cnst2) + ((C90831 * C95615) * cnst84));
    const double cnst313 = (C90529 * C94113) * cnst103;
    const double C94204 = C94116 * cnst313;
    const double C91317 = -(((C89729 * C89230) * cnst2) + (C94120 * C94204));
    const double C86753 =
        C94359 - (((C86752 * C89227) * cnst2) + ((C91317 * C94169) * cnst1));
    const double C89358 = (C86753 * p) * cnst6;
    const double cnst321 = ((C86541 * cnst0) - (C89277 * cnst242)) - C89358;
    const double cnst327 = (C88372 - cnst279) * cnst2;
    const double C87440 =
        cnst327 - (((C87366 * C89235) * cnst2) + (C94122 * C94217));
    const double C95618 = C94120 * q;
    const double C94191 =
        (-(((C90143 * C89230) * cnst2) + ((C90545 * C95618) * cnst84))) *
        C94113;
    const double C94272 = C94191 * cnst103;
    const double C94218 = C94116 * C94272;
    const double C94360 = (C87440 - C94218) * cnst104;
    const double C90898 =
        -(((C90882 * C89227) * cnst2) + ((C90979 * C95615) * cnst84));
    const double cnst345 = (C90898 * C94113) * cnst103;
    const double C94211 = C94116 * cnst345;
    const double C93809 = -(((C90692 * C89235) * cnst2) + (C94122 * C94211));
    const double cnst349 = (C93809 * C89446) * cnst1;
    const double cnst351 = (C93397 - cnst349) * cnst2;
    const double C94351 = (C90692 - C94211) * cnst104;
    const double C94354 = C94142 * C94280;
    const double C94355 = ((bs[6]) * C94197) * ae;
    const double cnst358 =
        ((((xAB * C94354) * cnst2) + ((C94115 * C94355) * cnst1)) * C94198) *
        cnst10;
    const double C90983 = -cnst358;
    const double C94352 = C94140 * C94280;
    const double C94353 = (C94142 * C94197) * ae;
    const double cnst367 =
        ((((xAB * C94352) * cnst2) + ((C94115 * C94353) * cnst1)) * C94198) *
        cnst10;
    const double C90886 = -cnst367;
    const double C93992 =
        -(((C90886 * C89235) * cnst2) + ((C90983 * C94176) * cnst1));
    const double C90835 =
        C94351 - (((C93809 * C89235) * cnst2) + ((C93992 * C94176) * cnst1));
    const double C90711 = -(((C90688 * C89227) * cnst2) + (C94115 * C95627));
    const double cnst383 = (C90711 * q) * cnst84;
    const double cnst385 = (C90273 - cnst383) * cnst2;
    const double C94348 = ae * cnst385;
    const double C90489 =
        C94348 - (((C93397 * C89235) * cnst2) + (C94122 * cnst349));
    const double C90549 =
        cnst351 - (((C90489 * C89235) * cnst2) + ((C90835 * C94176) * cnst1));
    const double cnst396 = (C92582 - cnst302) * cnst2;
    const double C89809 =
        cnst396 - (((C89729 * C89235) * cnst2) + (C94122 * C94204));
    const double C91379 =
        -(((C89809 * C89230) * cnst2) + ((C90549 * C94175) * cnst1));
    const double C89319 =
        (C94360 - (((C87424 * C89227) * cnst2) + ((C91379 * C94169) * cnst1))) *
        p;
    const double C89357 = C89319 * cnst6;
    const double C82012 = (cnst242 - ((C86753 * C89277) * cnst6)) - C89357;
    const double cnst409 = C82012 + (zAB * cnst321);
    const double C76457 = cnst409 + (xAB * C81622);
    const double res0 = 3 * C76457;
    gy[56] += res0;
    gx[26] += res0;
    gz[11] += 3 * C76457;
    const double C85592 =
        C94335 - (((C86556 * C89230) * cnst2) + (C94120 * cnst207));
    const double C89614 =
        C95639 - (((C89662 * C89230) * cnst2) + (C94120 * cnst217));
    const double C92307 = -(((C90688 * C89230) * cnst2) + (C94120 * C95627));
    const double cnst430 = (C92307 * q) * cnst84;
    const double C90366 =
        C95641 - (((C91907 * C89230) * cnst2) + (C94120 * cnst430));
    const double C95624 = (C90366 * q) * cnst84;
    const double C89630 = -(((C89614 * C89227) * cnst2) + (C94115 * C95624));
    const double cnst436 = (C89630 * C94113) * cnst103;
    const double C94178 = C94116 * cnst436;
    const double C88019 = -(((C85592 * C89235) * cnst2) + (C94122 * C94178));
    const double cnst439 = C88019 * cnst6;
    const double C94338 = (C85997 - C94182) * cnst104;
    const double C85775 =
        C94338 - (((C86752 * C89230) * cnst2) + ((C91317 * C94175) * cnst1));
    const double C89291 = (C85775 * p) * cnst6;
    const double cnst447 = ((C85592 * cnst0) - (C89277 * cnst439)) - C89291;
    const double C94339 = (C86072 - C94184) * cnst104;
    const double C89263 =
        (C94339 - (((C87424 * C89230) * cnst2) + ((C91379 * C94175) * cnst1))) *
        p;
    const double C89290 = C89263 * cnst6;
    const double cnst457 = (cnst439 - ((C85775 * C89277) * cnst6)) - C89290;
    const double cnst458 = cnst457 + (zAB * cnst447);
    const double C68390 = cnst458 + (yAB * C81622);
    const double res1 = 3 * C68390;
    gx[20] += res1;
    gy[50] += res1;
    gz[5] += 3 * C68390;
    const double C89416 = C87914 * cnst0;
    const double C89276 = C89230 + (de * yCD);
    const double C89391 = C88019 * p;
    const double C84749 = (C89416 - (C89276 * C89376)) - (C89391 * cnst6);
    const double cnst466 = (C91907 - cnst430) * cnst2;
    const double C92475 =
        -(((C90882 * C89230) * cnst2) + ((C90979 * C95618) * cnst84));
    const double C90787 =
        C95642 - (((C92307 * C89230) * cnst2) + ((C92475 * C95618) * cnst84));
    const double C90410 =
        cnst466 - (((C90366 * C89230) * cnst2) + ((C90787 * C95618) * cnst84));
    const double C89865 =
        cnst219 - (((C89614 * C89230) * cnst2) + (C94120 * C95624));
    const double cnst491 =
        (-(((C89865 * C89227) * cnst2) + ((C90410 * C95615) * cnst84))) *
        C94113;
    const double cnst492 = cnst491 * cnst103;
    const double C94180 = C94116 * cnst492;
    const double cnst495 = (C86556 - cnst207) * cnst2;
    const double C85638 =
        cnst495 - (((C85592 * C89230) * cnst2) + (C94120 * C94178));
    const double C88357 = -(((C85638 * C89235) * cnst2) + (C94122 * C94180));
    const double C84256 =
        (C89376 - (C89276 * cnst439)) - ((C88357 * p) * cnst6);
    const double C83551 = C84256 + (yAB * C84749);
    const double cnst508 = ((C89514 * C89235) * cnst2) + (C94122 * C95616);
    const double C89772 = -cnst508;
    const double cnst510 = (C89773 * q) * cnst84;
    const double cnst512 = (C89772 - cnst510) * cnst2;
    const double C94365 = ae * cnst512;
    const double C87899 =
        C94365 - (((C87914 * C89227) * cnst2) + (C94115 * cnst75));
    const double C88328 =
        C94365 - (((C88372 * C89230) * cnst2) + (C94120 * cnst279));
    const double C94370 = ae * cnst165;
    const double cnst531 =
        ((((yAB * C94349) * cnst2) + ((C94120 * C94350) * cnst1)) * C94198) *
        cnst10;
    const double C92252 = -cnst531;
    const double C93456 =
        -(((C91837 * C89235) * cnst2) + ((C92252 * C94176) * cnst1));
    const double cnst538 = (C93456 * C89446) * cnst1;
    const double C92742 =
        C94370 - (((C92787 * C89230) * cnst2) + (C94120 * cnst538));
    const double C94228 = (C92742 * C89446) * cnst1;
    const double cnst541 = (C88328 - C94228) * cnst104;
    const double C89618 =
        C94340 - (((C91034 * C89230) * cnst2) + (C94120 * cnst235));
    const double C90440 =
        -(((C90366 * C89227) * cnst2) + ((C90787 * C95615) * cnst84));
    const double cnst554 = (C90440 * C94113) * cnst103;
    const double C94202 = C94116 * cnst554;
    const double C92757 = -(((C89618 * C89235) * cnst2) + (C94122 * C94202));
    const double C88020 =
        cnst541 - (((C88019 * C89227) * cnst2) + ((C92757 * C94169) * cnst1));
    const double C89421 = (C88020 * p) * cnst6;
    const double cnst562 = ((C87899 * cnst0) - (C89276 * cnst242)) - C89421;
    const double C88373 =
        cnst327 - (((C88328 * C89230) * cnst2) + (C94120 * C94228));
    const double C94187 =
        (-(((C89865 * C89235) * cnst2) + ((C90410 * C95620) * cnst84))) *
        C94113;
    const double C94264 = C94187 * cnst103;
    const double C94229 = C94116 * C94264;
    const double C94367 = (C88373 - C94229) * cnst104;
    const double C92267 = -(((C90692 * C89230) * cnst2) + (C94120 * C94211));
    const double cnst581 = (C92267 * C89446) * cnst1;
    const double cnst583 = (C91852 - cnst581) * cnst2;
    const double C92450 =
        -(((C90886 * C89230) * cnst2) + ((C90983 * C94175) * cnst1));
    const double C90775 =
        C94351 - (((C92267 * C89230) * cnst2) + ((C92450 * C94175) * cnst1));
    const double C90370 =
        C94348 - (((C91852 * C89230) * cnst2) + (C94120 * cnst581));
    const double C90414 =
        cnst583 - (((C90370 * C89230) * cnst2) + ((C90775 * C94175) * cnst1));
    const double cnst606 = (C91034 - cnst235) * cnst2;
    const double C89683 =
        cnst606 - (((C89618 * C89230) * cnst2) + (C94120 * C94202));
    const double C92803 =
        -(((C89683 * C89235) * cnst2) + ((C90414 * C94176) * cnst1));
    const double C89377 =
        (C94367 - (((C88357 * C89227) * cnst2) + ((C92803 * C94169) * cnst1))) *
        p;
    const double C89420 = C89377 * cnst6;
    const double C84067 = (cnst242 - ((C88020 * C89276) * cnst6)) - C89420;
    const double cnst619 = C84067 + (yAB * cnst562);
    const double C74257 = cnst619 + (xAB * C83551);
    const double res2 = 3 * C74257;
    gz[1] += res2;
    gx[16] += res2;
    gy[46] += 3 * C74257;
    const double cnst623 = ((C85997 * cnst0) - (C89276 * cnst141)) - C89291;
    const double C83580 = cnst623 + (zAB * C84749);
    const double C94337 = (C85638 - C94180) * cnst104;
    const double C89261 =
        (C94337 - (((C88357 * C89235) * cnst2) + ((C92803 * C94176) * cnst1))) *
        p;
    const double C89289 = C89261 * cnst6;
    const double cnst634 = (cnst141 - ((C85775 * C89276) * cnst6)) - C89289;
    const double C83296 = cnst634 + (zAB * C84256);
    const double C58123 = C83296 + (yAB * C83580);
    const double res3 = 3 * C58123;
    gx[19] += res3;
    gz[4] += res3;
    gy[49] += 3 * C58123;
    const double C89415 = C88372 * cnst0;
    const double C89275 = C89227 + (de * xCD);
    const double C89371 = C87959 * p;
    const double C84732 = (C89415 - (C89275 * C89376)) - (C89371 * cnst6);
    const double cnst641 = ((C88328 * cnst0) - (C89275 * cnst439)) - C89421;
    const double C81575 = cnst641 + (yAB * C84732);
    const double C86524 =
        cnst495 - (((C86541 * C89227) * cnst2) + (C94115 * cnst239));
    const double C90727 =
        C95642 - (((C90711 * C89227) * cnst2) + ((C90898 * C95615) * cnst84));
    const double C90305 =
        C95641 - (((C90273 * C89227) * cnst2) + (C94115 * cnst383));
    const double C90321 =
        cnst385 - (((C90305 * C89227) * cnst2) + ((C90727 * C95615) * cnst84));
    const double C89444 =
        C95639 - (((C89497 * C89227) * cnst2) + (C94115 * cnst291));
    const double cnst674 = (C90305 * q) * cnst84;
    const double C89464 =
        cnst293 - (((C89444 * C89227) * cnst2) + (C94115 * cnst674));
    const double cnst680 =
        (-(((C89464 * C89230) * cnst2) + ((C90321 * C95618) * cnst84))) *
        C94113;
    const double cnst681 = cnst680 * cnst103;
    const double C94213 = C94116 * cnst681;
    const double C87944 = -(((C86524 * C89235) * cnst2) + (C94122 * C94213));
    const double C84050 =
        (C89376 - (C89275 * cnst242)) - ((C87944 * p) * cnst6);
    const double C92583 =
        C94370 - (((C92582 * C89227) * cnst2) + (C94115 * cnst302));
    const double cnst696 = (C92583 * C89446) * cnst1;
    const double C87882 =
        cnst177 - (((C87899 * C89227) * cnst2) + (C94115 * cnst696));
    const double C94219 =
        (-(((C89464 * C89235) * cnst2) + ((C90321 * C95620) * cnst84))) *
        C94113;
    const double C94316 = C94219 * cnst103;
    const double C94226 = C94116 * C94316;
    const double C94366 = (C87882 - C94226) * cnst104;
    const double cnst705 = (C92475 * C94113) * cnst103;
    const double C94225 = C94116 * cnst705;
    const double C94364 = (C92252 - C94225) * cnst104;
    const double cnst711 =
        (C94364 - (((C92267 * C89227) * cnst2) + ((C92450 * C94169) * cnst1))) *
        C94169;
    const double C94363 = ae * cnst466;
    const double C91867 =
        C94363 - (((C91852 * C89227) * cnst2) + (C94115 * cnst581));
    const double C91882 =
        cnst583 - (((C91867 * C89227) * cnst2) + (cnst711 * cnst1));
    const double cnst725 = (C91867 * C89446) * cnst1;
    const double C91050 =
        cnst606 - (((C91035 * C89227) * cnst2) + (C94115 * cnst725));
    const double C92772 =
        -(((C91050 * C89235) * cnst2) + ((C91882 * C94176) * cnst1));
    const double C89375 =
        (C94366 - (((C87944 * C89230) * cnst2) + ((C92772 * C94175) * cnst1))) *
        p;
    const double C89419 = C89375 * cnst6;
    const double cnst736 = (cnst439 - ((C88020 * C89275) * cnst6)) - C89419;
    const double C81631 = cnst736 + (yAB * C84050);
    const double C63990 = C81631 + (xAB * C81575);
    const double res4 = 3 * C63990;
    gz[0] += res4;
    gy[45] += res4;
    gx[15] += 3 * C63990;
    const double cnst740 = ((C87366 * cnst0) - (C89275 * cnst141)) - C89358;
    const double C83570 = cnst740 + (zAB * C84732);
    const double C94357 = (C86524 - C94213) * cnst104;
    const double C89316 =
        (C94357 - (((C87944 * C89235) * cnst2) + ((C92772 * C94176) * cnst1))) *
        p;
    const double C89356 = C89316 * cnst6;
    const double cnst751 = (cnst141 - ((C86753 * C89275) * cnst6)) - C89356;
    const double C83143 = cnst751 + (zAB * C84050);
    const double C55923 = C83143 + (xAB * C83570);
    const double res5 = 3 * C55923;
    gy[54] += res5;
    gz[9] += res5;
    gx[24] += 3 * C55923;
    const double C94111 = ae * cnst2;
    const double C94246 = C94111 * C95616;
    const double C94166 = C94111 - 1;
    const double C94245 = C94166 * C89514;
    const double C85170 = ((C94245 - ((C89501 * C89227) * cnst2)) - C94246) -
                          ((C89502 * C94169) * cnst1);
    const double C89297 = C85170 * cnst0;
    const double C85387 = cnst508 + C87899;
    const double C89247 = C85387 * cnst6;
    const double C95619 = (C89725 * q) * cnst84;
    const double C94254 = C94111 * C95619;
    const double C95637 = (C89514 - C95616) * cnst104;
    const double C86009 =
        C95637 - (((C89772 * C89235) * cnst2) + (C94122 * cnst510));
    const double C94253 = C94166 * C86009;
    const double C85369 =
        ((C94253 - ((C85997 * C89227) * cnst2)) - C94254) - (C94115 * C94182);
    const double C89266 = C85369 * p;
    const double C80638 = (C89297 - (C89277 * C89247)) - (C89266 * cnst6);
    const double cnst771 = C85369 * cnst6;
    const double C94268 = (C90143 * C94113) * cnst103;
    const double C86145 =
        cnst512 - (((C86009 * C89235) * cnst2) + (C94122 * C95619));
    const double C94267 = C94166 * C86145;
    const double C86056 =
        ((C94267 - ((C86072 * C89227) * cnst2)) - C94268) - (C94115 * C94184);
    const double C89269 = C86056 * p;
    const double C80253 = (C89247 - (C89277 * cnst771)) - (C89269 * cnst6);
    const double C79453 = C80253 + (zAB * C80638);
    const double C95084 = C89661 * cnst0;
    const double cnst788 = ((C89772 * C89230) * cnst2) + (C94120 * cnst510);
    const double C86477 = -cnst788;
    const double C95075 = C86477 * cnst6;
    const double cnst794 = ((C86009 * C89230) * cnst2) + (C94120 * C95619);
    const double C86084 = -cnst794;
    const double C95068 = C86084 * p;
    const double C80788 = (C95084 - (C89277 * C95075)) - (C95068 * cnst6);
    const double C86305 =
        -(((C86145 * C89230) * cnst2) + ((C90143 * C95618) * cnst84));
    const double C95076 = C86305 * p;
    const double C82445 =
        (C95075 - ((C86084 * C89277) * cnst6)) - (C95076 * cnst6);
    const double C79676 = C82445 + (zAB * C80788);
    const double C79284 = cnst409 - C79676;
    gx[50] += 3 * (C79284 + (yAB * C79453));
    const double cnst812 =
        ((((zAB * C94343) * cnst2) + ((C94122 * C94344) * cnst1)) * C94198) *
        cnst10;
    const double C92629 = -cnst812;
    const double cnst821 =
        ((((zAB * C94341) * cnst2) + ((C94122 * C94342) * cnst1)) * C94198) *
        cnst10;
    const double C88797 =
        ((C94245 - (((-cnst821) * C89235) * cnst2)) - C94246) -
        ((C92629 * C94176) * cnst1);
    const double C89418 = C88797 * cnst0;
    const double C88127 = cnst87 + C85997;
    const double C89383 = C88127 * cnst6;
    const double cnst830 = (C89444 * q) * cnst84;
    const double C94238 = C94111 * cnst830;
    const double C85166 =
        C95637 - (((C89496 * C89227) * cnst2) + (C94115 * cnst94));
    const double C94237 = C94166 * C85166;
    const double C88004 =
        ((C94237 - ((C87899 * C89235) * cnst2)) - C94238) - (C94122 * cnst696);
    const double C89374 = C88004 * p;
    const double C84858 = (C89418 - (C89275 * C89383)) - (C89374 * cnst6);
    const double C95087 = C89772 * cnst0;
    const double cnst844 = ((C89772 * C89227) * cnst2) + (C94115 * cnst510);
    const double C86434 = -cnst844;
    const double C95069 = C86434 * cnst6;
    const double cnst850 = ((C85166 * C89235) * cnst2) + (C94122 * cnst830);
    const double C85383 = -cnst850;
    const double C95058 = C85383 * p;
    const double C80597 = (C95087 - (C89275 * C95069)) - (C95058 * cnst6);
    const double cnst858 =
        ((((zAB * C94346) * cnst2) + ((C94122 * C94347) * cnst1)) * C94198) *
        cnst10;
    const double C93382 = -cnst858;
    const double C94275 = C94111 * C95621;
    const double C94274 = C94166 * C89515;
    const double C92894 = ((C94274 - ((C92629 * C89235) * cnst2)) - C94275) -
                          ((C93382 * C94176) * cnst1);
    const double cnst866 = (C92894 * C89446) * cnst1;
    const double cnst872 = (((C94166 * C89772) - ((C88797 * C89235) * cnst2)) -
                            (C94111 * cnst510)) -
                           (C94122 * cnst866);
    const double C88724 = cnst872 + C94365;
    const double C89405 = C88724 * cnst0;
    const double cnst881 =
        ((((zAB * C94349) * cnst2) + ((C94122 * C94350) * cnst1)) * C94198) *
        cnst10;
    const double C93794 = -cnst881;
    const double C94294 = C94111 * C95626;
    const double C94293 = C94166 * C90290;
    const double C93572 = ((C94293 - ((C93382 * C89235) * cnst2)) - C94294) -
                          ((C93794 * C94176) * cnst1);
    const double cnst889 = (C93572 * C89446) * cnst1;
    const double cnst895 = (((C94166 * C89773) - ((C92894 * C89235) * cnst2)) -
                            (C94111 * cnst117)) -
                           (C94122 * cnst889);
    const double C92849 = cnst895 + C94370;
    const double C94230 = (C92849 * C89446) * cnst1;
    const double C88110 = -(((C88724 * C89227) * cnst2) + (C94115 * C94230));
    const double cnst898 = C88110 * cnst6;
    const double C94368 = (C88724 - C94230) * cnst104;
    const double C94372 = ae * cnst145;
    const double cnst904 = (C94045 * C94113) * cnst103;
    const double C94236 = C94116 * cnst904;
    const double C94303 = C94111 * C95627;
    const double C94302 = C94166 * C90688;
    const double C93912 =
        ((C94302 - ((C93794 * C89235) * cnst2)) - C94303) - (C94122 * C94236);
    const double cnst911 = (C93912 * C89446) * cnst1;
    const double cnst919 = (((C94166 * C92126) - ((C93572 * C89235) * cnst2)) -
                            (C94111 * cnst130)) -
                           (C94122 * cnst911);
    const double C93587 = cnst919 + C94372;
    const double C94234 = (C93587 * C89446) * cnst1;
    const double C92864 = -(((C92849 * C89227) * cnst2) + (C94115 * C94234));
    const double C88111 =
        C94368 - (((C88110 * C89227) * cnst2) + ((C92864 * C94169) * cnst1));
    const double C84481 =
        (C89405 - (C89275 * cnst898)) - ((C88111 * p) * cnst6);
    const double C83731 = (C84481 + C80597) + (zAB * C84858);
    const double cnst932 = ((C89661 * C89227) * cnst2) + (C94115 * cnst196);
    const double C86348 = -cnst932;
    const double C95061 = C86348 * cnst6;
    const double cnst938 = ((C85166 * C89230) * cnst2) + (C94120 * cnst830);
    const double C85290 = -cnst938;
    const double C95054 = C85290 * p;
    const double C80465 = (C95084 - (C89275 * C95061)) - (C95054 * cnst6);
    const double cnst949 =
        ((-(((C89773 * C89230) * cnst2) + (C94120 * cnst117))) * C95615) *
        cnst84;
    const double C86391 = -(((C86477 * C89227) * cnst2) + cnst949);
    const double cnst961 =
        ((-(((C89444 * C89235) * cnst2) + (C94122 * cnst674))) * C95618) *
        cnst84;
    const double C85544 = -(((C85383 * C89230) * cnst2) + cnst961);
    const double C95071 = C85544 * p;
    const double C80741 =
        ((C86477 * cnst0) - ((C86391 * C89275) * cnst6)) - (C95071 * cnst6);
    const double C79319 = C80741 + (zAB * C80465);
    const double C89348 = C87440 * cnst0;
    const double cnst968 =
        ((C89348 - ((C87424 * C89275) * cnst6)) - C89357) + (zAB * cnst740);
    const double C83569 = cnst968 - C79319;
    gz[48] += 3 * (C83569 + (yAB * C83731));
    const double C88553 = cnst190 + C87366;
    const double C88285 = cnst932 + C86752;
    const double C89417 = C88285 * p;
    const double C85005 = -(((C88553 * C89275) + C89417) * cnst6);
    const double C95072 = C86391 * p;
    const double cnst975 = ((C86477 * C89275) + C95072) * cnst6;
    const double C80750 = -cnst975;
    const double C88537 = -(((C88724 * C89230) * cnst2) + (C94120 * C94230));
    const double C93125 = -(((C92849 * C89230) * cnst2) + (C94120 * C94234));
    const double C88753 =
        -(((C88537 * C89227) * cnst2) + ((C93125 * C94169) * cnst1));
    const double C89407 = C88753 * p;
    const double C84535 = -(((C88537 * C89275) + C89407) * cnst6);
    const double cnst992 = C84535 + C80750;
    const double C83893 = cnst992 + (zAB * C85005);
    gz[24] += 3 * (C83569 + (xAB * C83893));
    const double C87014 = ((C94245 - ((C91080 * C89230) * cnst2)) - C94246) -
                          ((C91081 * C94175) * cnst1);
    const double C89349 = C87014 * cnst0;
    const double C87195 = cnst508 + C88328;
    const double C89334 = C87195 * cnst6;
    const double C87179 =
        ((C94253 - ((C87366 * C89230) * cnst2)) - C94254) - (C94120 * C94217);
    const double C89342 = C87179 * p;
    const double C82915 = (C89349 - (C89277 * C89334)) - (C89342 * cnst6);
    const double cnst1009 = C87179 * cnst6;
    const double C87483 =
        ((C94267 - ((C87440 * C89230) * cnst2)) - C94268) - (C94120 * C94218);
    const double C89344 = C87483 * p;
    const double C82448 = (C89334 - (C89277 * cnst1009)) - (C89344 * cnst6);
    const double C81784 = C82448 + (zAB * C82915);
    const double C95086 = C89496 * cnst0;
    const double cnst1024 = ((C86009 * C89227) * cnst2) + (C94115 * C95619);
    const double C85993 = -cnst1024;
    const double C95066 = C85993 * p;
    const double C80635 = (C95086 - (C89277 * C95069)) - (C95066 * cnst6);
    const double C86262 =
        -(((C86145 * C89227) * cnst2) + ((C90143 * C95615) * cnst84));
    const double C95070 = C86262 * p;
    const double C80250 =
        (C95069 - ((C85993 * C89277) * cnst6)) - (C95070 * cnst6);
    const double C79508 = C80250 + (zAB * C80635);
    const double C81462 = cnst458 - C79508;
    gy[26] += 3 * (C81462 + (xAB * C81784));
    const double cnst1036 = C86477 * be;
    const double C89408 = C88537 * p;
    const double C85039 =
        (C89415 - ((cnst1036 + (C88553 * C89277)) * cnst6)) - (C89408 * cnst6);
    const double C85604 =
        C95637 - (((C89661 * C89230) * cnst2) + (C94120 * cnst196));
    const double C95617 = (C89614 * q) * cnst84;
    const double cnst1051 = ((C85604 * C89235) * cnst2) + (C94122 * C95617);
    const double C85788 = -cnst1051;
    const double C95064 = C85788 * p;
    const double cnst1053 = ((C85604 * C89277) + C95064) * cnst6;
    const double C80260 = ((C89772 * cnst6) - ((C86009 * C89277) * cnst6)) -
                          ((C86145 * p) * cnst6);
    const double cnst1060 = C82448 + C80260;
    const double C84383 = cnst1053 + cnst1060;
    const double C83884 = C84383 + (yAB * C85039);
    const double cnst1064 = ((C86348 * C89277) + C95072) * cnst6;
    const double C80503 = -cnst1064;
    const double cnst1069 = ((C85604 * C89227) * cnst2) + (C94115 * C95617);
    const double C85588 = -cnst1069;
    const double cnst1078 =
        ((-(((C89614 * C89235) * cnst2) + (C94122 * C95624))) * C95615) *
        cnst84;
    const double C85907 = -(((C85788 * C89227) * cnst2) + cnst1078);
    const double C95063 = C85907 * p;
    const double C80001 = -(((C85588 * C89277) + C95063) * cnst6);
    const double C79310 = C80001 + (yAB * C80503);
    const double C81322 = cnst457 + (yAB * C82393);
    const double C83721 = C81322 - C79310;
    gz[17] += 3 * (C83721 + (xAB * C83884));
    const double C84875 = -(((C88127 * C89276) + C89417) * cnst6);
    const double cnst1089 = ((C86434 * C89276) + C95072) * cnst6;
    const double C80616 = -cnst1089;
    const double C84499 = -(((C88110 * C89276) + C89407) * cnst6);
    const double cnst1093 = C84499 + C80616;
    const double C83740 = cnst1093 + (zAB * C84875);
    const double C95060 = C85588 * p;
    const double C80484 = (C95086 - (C89276 * C95061)) - (C95060 * cnst6);
    const double C80760 =
        ((C86434 * cnst0) - ((C86391 * C89276) * cnst6)) - (C95063 * cnst6);
    const double C79328 = C80760 + (zAB * C80484);
    const double C89295 = C86072 * cnst0;
    const double cnst1108 =
        ((C89295 - ((C87424 * C89276) * cnst6)) - C89290) + (zAB * cnst623);
    const double C83579 = cnst1108 - C79328;
    gz[49] += 3 * (C83579 + (yAB * C83740));
    const double C89400 = C88553 * cnst6;
    const double C94248 = C94111 * C95617;
    const double C94247 = C94166 * C85604;
    const double C88403 =
        ((C94247 - ((C88328 * C89235) * cnst2)) - C94248) - (C94122 * C94228);
    const double C89394 = C88403 * p;
    const double C85022 = (C89418 - (C89276 * C89400)) - (C89394 * cnst6);
    const double C80769 = (C95087 - (C89276 * C95075)) - (C95064 * cnst6);
    const double cnst1121 = C88537 * cnst6;
    const double C88507 =
        C94368 - (((C88537 * C89230) * cnst2) + ((C93125 * C94175) * cnst1));
    const double C84552 =
        (C89405 - (C89276 * cnst1121)) - ((C88507 * p) * cnst6);
    const double C83902 = (C84552 + C80769) + (zAB * C85022);
    gz[25] += 3 * (C83579 + (xAB * C83902));
    const double cnst1131 = C86434 * be;
    const double C89406 = C88110 * p;
    const double C84892 =
        (C89416 - ((cnst1131 + (C88127 * C89277)) * cnst6)) - (C89406 * cnst6);
    const double C88798 = (((C94253 - ((C88724 * C89235) * cnst2)) - C94254) -
                           (C94122 * C94230)) +
                          ((C88797 - cnst866) * cnst2);
    const double C94289 = C94111 * C95625;
    const double C94288 = C94166 * C89725;
    const double C92924 = (((C94288 - ((C92849 * C89235) * cnst2)) - C94289) -
                           (C94122 * C94234)) +
                          ((C92894 - cnst889) * cnst2);
    const double C94231 = (C92924 * C89446) * cnst1;
    const double C88782 = -(((C88798 * C89227) * cnst2) + (C94115 * C94231));
    const double C89409 = C88782 * p;
    const double C84517 =
        (C89383 - (((C85993 * be) + (C88110 * C89277)) * cnst6)) -
        (C89409 * cnst6);
    const double cnst1164 = C84517 + C80635;
    const double C83749 = cnst1164 + (zAB * C84892);
    const double C86218 =
        -(((C86084 * C89227) * cnst2) + ((C90128 * C95615) * cnst84));
    const double C95067 = C86218 * p;
    const double C80779 =
        ((C86348 * cnst0) - ((C86391 * C89277) * cnst6)) - (C95067 * cnst6);
    const double C79337 = C80779 + (zAB * C80503);
    const double C94345 = (C89729 - C94204) * cnst104;
    const double C90218 = (3 * C94345) - (((C89809 * C89235) * cnst2) +
                                          ((C90549 * C94176) * cnst1));
    const double C86132 =
        (3 * C94338) - (((C86072 * C89235) * cnst2) + (C94122 * C94184));
    const double cnst1198 =
        ((-(((C86132 * C89230) * cnst2) + ((C90218 * C94175) * cnst1))) * p) *
        cnst6;
    const double C81349 =
        (((1.5 * cnst141) - ((C87424 * C89277) * cnst6)) - cnst1198) +
        (zAB * C82393);
    const double C83589 = C81349 - C79337;
    gz[50] += 3 * (C83589 + (yAB * C83749));
    const double C88841 = -(((C88798 * C89230) * cnst2) + (C94120 * C94231));
    const double C89410 = C88841 * p;
    const double C84569 =
        (C89400 - (((C86084 * be) + (C88537 * C89277)) * cnst6)) -
        (C89410 * cnst6);
    const double cnst1210 = C84569 + C80788;
    const double C83911 = cnst1210 + (zAB * C85039);
    gz[26] += 3 * (C83589 + (xAB * C83911));
    const double C86927 = cnst844 + C88019;
    const double C89351 = C86927 * p;
    const double C82881 = -(((C87195 * C89275) + C89351) * cnst6);
    const double C87395 = cnst1024 + C85775;
    const double C82412 = -(((C87179 * C89275) + (C87395 * p)) * cnst6);
    const double C81766 = C82412 + (zAB * C82881);
    const double C82675 = cnst641 - C80597;
    const double cnst1221 = C87179 * cnst0;
    const double C91302 =
        C94361 - (((C92787 * C89235) * cnst2) + (C94122 * cnst538));
    const double C92183 =
        -(((C90485 * C89230) * cnst2) + ((C90831 * C95618) * cnst84));
    const double cnst1235 = (C92183 * C94113) * cnst103;
    const double C94222 = C94116 * cnst1235;
    const double C94362 = (C91302 - C94222) * cnst104;
    const double C92086 =
        -(((C90489 * C89230) * cnst2) + ((C90835 * C94175) * cnst1));
    const double cnst1246 =
        (C94362 - (((C91317 * C89227) * cnst2) + ((C92086 * C94169) * cnst1))) *
        C94175;
    const double C95640 = (C89725 - C95625) * cnst104;
    const double cnst1253 = (C95640 - (((C89741 * C89227) * cnst2) +
                                       ((C90529 * C95615) * cnst84))) *
                            C94113;
    const double C95638 = (C86009 - C95619) * cnst104;
    const double C85365 =
        C95638 - (((C85993 * C89227) * cnst2) + ((C89741 * C95615) * cnst84));
    const double C86784 = (((C94166 * C85365) - ((C86753 * C89230) * cnst2)) -
                           (cnst1253 * cnst103)) -
                          (cnst1246 * cnst1);
    const double C89360 = (C86784 * p) * cnst6;
    const double C81442 =
        ((cnst1221 - ((C87395 * C89275) * cnst6)) - C89360) + (zAB * C82675);
    gy[24] += 3 * (C81442 + (xAB * C81766));
    const double C85294 = cnst190 + C86541;
    const double C85548 = cnst788 + C87959;
    const double C89274 = C85548 * p;
    const double C80506 = -(((C85294 * C89277) + C89274) * cnst6);
    const double C80573 = cnst321 - C80788;
    const double C79285 = C80573 + (zAB * C80506);
    const double C85276 =
        ((C94247 - ((C85592 * C89227) * cnst2)) - C94248) - (C94115 * C94178);
    const double C85653 = cnst1051 + C88020;
    const double C80004 = -(((C85276 * C89277) + (C85653 * p)) * cnst6);
    const double cnst1279 = C85276 * cnst0;
    const double cnst1288 =
        (C94345 - (((C91317 * C89230) * cnst2) + ((C92086 * C94175) * cnst1))) *
        C94169;
    const double cnst1295 = (C95640 - (((C90128 * C89230) * cnst2) +
                                       ((C92183 * C95618) * cnst84))) *
                            C94113;
    const double C85771 =
        C95638 - (((C86084 * C89230) * cnst2) + ((C90128 * C95618) * cnst84));
    const double C85776 = (((C94166 * C85771) - ((C85775 * C89227) * cnst2)) -
                           (cnst1295 * cnst103)) -
                          (cnst1288 * cnst1);
    const double C89293 = (C85776 * p) * cnst6;
    const double C80176 = (cnst1279 - ((C85653 * C89277) * cnst6)) - C89293;
    const double C78988 = C80176 + (zAB * C80004);
    gx[5] += 3 * (C78988 + (yAB * C79285));
    const double C80619 = -(((C85387 * C89276) + C89274) * cnst6);
    const double C86027 = cnst794 + C86753;
    const double C80233 = -(((C85369 * C89276) + (C86027 * p)) * cnst6);
    const double C79444 = C80233 + (zAB * C80619);
    const double C80556 = cnst562 - C80769;
    const double cnst1316 = C85369 * cnst0;
    const double C79274 =
        ((cnst1316 - ((C86027 * C89276) * cnst6)) - C89293) + (zAB * C80556);
    gx[49] += 3 * (C79274 + (yAB * C79444));
    const double C84816 = cnst623 - C80484;
    const double C83712 = C84816 + (yAB * C84875);
    const double cnst1324 = ((C85166 * C89276) + C95054) * cnst6;
    const double cnst1327 = ((C86009 * C89276) + C95068) * cnst6;
    const double C80240 = -cnst1327;
    const double cnst1328 = C80233 + C80240;
    const double C84122 = cnst1324 + cnst1328;
    const double cnst1330 = C88004 * cnst0;
    const double C93853 = -(((C92252 * C89235) * cnst2) + (C94122 * C94225));
    const double cnst1341 = (C93853 * C89446) * cnst1;
    const double C93471 =
        C94372 - (((C93456 * C89230) * cnst2) + (C94120 * cnst1341));
    const double C94233 = (C93471 * C89446) * cnst1;
    const double cnst1344 = (C92742 - C94233) * cnst104;
    const double C94373 = (C93794 - C94236) * cnst104;
    const double cnst1351 =
        ((((yAB * C94354) * cnst2) + ((C94120 * C94355) * cnst1)) * C94198) *
        cnst10;
    const double C92531 = -cnst1351;
    const double cnst1360 =
        ((((yAB * C94352) * cnst2) + ((C94120 * C94353) * cnst1)) * C94198) *
        cnst10;
    const double C92435 = -cnst1360;
    const double C94021 =
        -(((C92435 * C89235) * cnst2) + ((C92531 * C94176) * cnst1));
    const double C93868 =
        C94373 - (((C93853 * C89230) * cnst2) + ((C94021 * C94175) * cnst1));
    const double cnst1374 =
        (-(((C93471 * C89227) * cnst2) + ((C93868 * C94169) * cnst1))) * C94169;
    const double cnst1380 =
        ((cnst1344 - (((C92757 * C89227) * cnst2) + (cnst1374 * cnst1))) *
         C94176) *
        cnst1;
    const double cnst1381 = (C89614 - C95624) * cnst104;
    const double cnst1387 = (cnst1381 - (((C89630 * C89227) * cnst2) +
                                         ((C90440 * C95615) * cnst84))) *
                            C94113;
    const double cnst1389 = (C85604 - C95617) * cnst104;
    const double C85272 =
        cnst1389 - (((C85588 * C89227) * cnst2) + ((C89630 * C95615) * cnst84));
    const double C88080 = (((C94166 * C85272) - ((C88020 * C89235) * cnst2)) -
                           (cnst1387 * cnst103)) -
                          cnst1380;
    const double C89425 = (C88080 * p) * cnst6;
    const double C84220 =
        (cnst1330 - (((cnst938 + C86753) * C89276) * cnst6)) - C89425;
    const double C83767 = C84220 + (yAB * C84122);
    gz[46] += 3 * (C83767 + (xAB * C83712));
    const double cnst1403 = ((C85604 * C89275) + C95060) * cnst6;
    const double cnst1406 = ((C86009 * C89275) + C95066) * cnst6;
    const double C80220 = -cnst1406;
    const double cnst1407 = C82412 + C80220;
    const double C84347 = cnst1403 + cnst1407;
    const double C83864 = C84347 + (yAB * C85005);
    const double C84799 = cnst740 - C80465;
    const double cnst1410 = C88403 * cnst0;
    const double C83701 =
        ((cnst1410 - (((cnst1069 + C85775) * C89275) * cnst6)) - C89425) +
        (yAB * C84799);
    gz[15] += 3 * (C83701 + (xAB * C83864));
    const double C89241 = C85294 * cnst6;
    const double C89253 = C85276 * p;
    const double C80487 = (C89297 - (C89276 * C89241)) - (C89253 * cnst6);
    const double C79275 = C80556 + (zAB * C80487);
    const double cnst1419 = C85276 * cnst6;
    const double C94260 = (C89865 * C94113) * cnst103;
    const double C85697 =
        cnst198 - (((C85604 * C89230) * cnst2) + (C94120 * C95617));
    const double C94259 = C94166 * C85697;
    const double C85622 =
        ((C94259 - ((C85638 * C89227) * cnst2)) - C94260) - (C94115 * C94180);
    const double C89254 = C85622 * p;
    const double C79984 = (C89241 - (C89276 * cnst1419)) - (C89254 * cnst6);
    const double C85950 =
        -(((C85697 * C89235) * cnst2) + ((C89865 * C95620) * cnst84));
    const double C95073 = C85950 * p;
    const double C82939 =
        (C95075 - ((C85788 * C89276) * cnst6)) - (C95073 * cnst6);
    const double C78978 = (C84067 - C82939) + (zAB * C79984);
    gx[4] += 3 * (C78978 + (yAB * C79275));
    const double C91240 = ((C94274 - ((C91081 * C89230) * cnst2)) - C94275) -
                          ((C91837 * C94175) * cnst1);
    const double cnst1450 = (C91240 * C89446) * cnst1;
    const double cnst1456 = (((C94166 * C89661) - ((C87014 * C89230) * cnst2)) -
                             (C94111 * cnst196)) -
                            (C94120 * cnst1450);
    const double C86970 = cnst1456 + C94356;
    const double C91912 = ((C94293 - ((C91837 * C89230) * cnst2)) - C94294) -
                          ((C92252 * C94175) * cnst1);
    const double cnst1466 = (C91912 * C89446) * cnst1;
    const double cnst1474 = (((C94166 * C89662) - ((C91240 * C89230) * cnst2)) -
                             (C94111 * cnst217)) -
                            (C94120 * cnst1466);
    const double C91194 = cnst1474 + C94361;
    const double C94215 = (C91194 * C89446) * cnst1;
    const double C87045 = -(((C86970 * C89235) * cnst2) + (C94122 * C94215));
    const double C92312 =
        ((C94302 - ((C92252 * C89230) * cnst2)) - C94303) - (C94120 * C94225);
    const double cnst1486 = (C92312 * C89446) * cnst1;
    const double cnst1494 = (((C94166 * C91907) - ((C91912 * C89230) * cnst2)) -
                             (C94111 * cnst430)) -
                            (C94120 * cnst1486);
    const double C91927 = cnst1494 + C94363;
    const double C94221 = (C91927 * C89446) * cnst1;
    const double cnst1498 =
        ((-(((C91194 * C89235) * cnst2) + (C94122 * C94221))) * C94169) * cnst1;
    const double C87030 = -(((C87045 * C89227) * cnst2) + cnst1498);
    const double C89327 = C87030 * p;
    const double C82223 = -(((C87045 * C89275) + C89327) * cnst6);
    const double cnst1504 = C82223 + C80750;
    const double C81737 = cnst1504 + (yAB * C82881);
    const double C79460 = C80741 + (yAB * C80597);
    const double C89403 = C88373 * cnst0;
    const double cnst1511 =
        ((C89403 - ((C88357 * C89275) * cnst6)) - C89420) + (yAB * cnst641);
    gy[15] += 3 * ((cnst1511 - C79460) + (xAB * C81737));
    const double C89328 = C87045 * p;
    const double C82898 =
        (C89415 - ((cnst1036 + (C87195 * C89276)) * cnst6)) - (C89328 * cnst6);
    const double C79991 = ((C89661 * cnst6) - ((C85604 * C89276) * cnst6)) -
                          ((C85697 * p) * cnst6);
    const double cnst1524 = C88403 * cnst6;
    const double C88492 =
        ((C94259 - ((C88373 * C89235) * cnst2)) - C94260) - (C94122 * C94229);
    const double C84365 =
        (C89400 - (C89276 * cnst1524)) - ((C88492 * p) * cnst6);
    const double cnst1533 = C84365 + C79991;
    const double C82430 = cnst1327 + cnst1533;
    const double C81775 = C82430 + (zAB * C82898);
    const double C80230 = -(((C85993 * C89276) + C95067) * cnst6);
    const double C79499 = C80230 + (zAB * C80616);
    const double C81452 = C83296 - C79499;
    gy[25] += 3 * (C81452 + (xAB * C81775));
    const double C83874 = C84365 + (yAB * C85022);
    const double C85863 =
        -(((C85697 * C89227) * cnst2) + ((C89865 * C95615) * cnst84));
    const double C95062 = C85863 * p;
    const double C79981 =
        (C95061 - ((C85588 * C89276) * cnst6)) - (C95062 * cnst6);
    const double C79301 = C79981 + (yAB * C80484);
    const double C79067 = cnst634 + (yAB * cnst623);
    const double C83711 = C79067 - C79301;
    gz[16] += 3 * (C83711 + (xAB * C83874));
    const double C89324 = C86970 * cnst0;
    const double cnst1553 = C87045 * cnst6;
    const double C91580 =
        ((C94288 - ((C91302 * C89230) * cnst2)) - C94289) - (C94120 * C94222);
    const double cnst1567 =
        (((C94166 * C86084) - ((C87179 * C89230) * cnst2)) - C94266) -
        ((C91580 * C94175) * cnst1);
    const double C87149 = cnst1567 + C94359;
    const double C82259 =
        (C89324 - (C89277 * cnst1553)) - ((C87149 * p) * cnst6);
    const double cnst1568 = C82259 + C80788;
    const double C81757 = cnst1568 + (yAB * C82915);
    const double C79480 = C80779 + (yAB * C80635);
    const double C89292 = C85638 * cnst0;
    const double cnst1575 =
        ((C89292 - ((C88357 * C89277) * cnst6)) - C89289) + (yAB * cnst447);
    gy[17] += 3 * ((cnst1575 - C79480) + (xAB * C81757));
    const double C87015 = (((C94247 - ((C86970 * C89230) * cnst2)) - C94248) -
                           (C94120 * C94215)) +
                          ((C87014 - cnst1450) * cnst2);
    const double C94284 = C94111 * C95624;
    const double C94283 = C94166 * C89614;
    const double C91255 = (((C94283 - ((C91194 * C89230) * cnst2)) - C94284) -
                           (C94120 * C94221)) +
                          ((C91240 - cnst1466) * cnst2);
    const double C94216 = (C91255 * C89446) * cnst1;
    const double C87134 = -(((C87015 * C89235) * cnst2) + (C94122 * C94216));
    const double C89331 = C87134 * p;
    const double C82241 =
        (C89334 - (((C85788 * be) + (C87045 * C89276)) * cnst6)) -
        (C89331 * cnst6);
    const double cnst1603 = C82241 + C80769;
    const double C81747 = cnst1603 + (yAB * C82898);
    const double C79470 = C80760 + (yAB * C80616);
    const double cnst1611 = (C89618 - C94202) * cnst104;
    const double C89956 = (3 * cnst1611) - (((C89683 * C89230) * cnst2) +
                                            ((C90414 * C94175) * cnst1));
    const double cnst1620 = (C85592 - C94178) * cnst104;
    const double C85684 =
        (3 * cnst1620) - (((C85638 * C89230) * cnst2) + (C94120 * C94180));
    const double C89395 =
        (-(((C85684 * C89235) * cnst2) + ((C89956 * C94176) * cnst1))) * p;
    const double C83269 =
        (((1.5 * cnst439) - ((C88357 * C89276) * cnst6)) - (C89395 * cnst6)) +
        (yAB * C84256);
    gy[16] += 3 * ((C83269 - C79470) + (xAB * C81747));
    const double C86678 = cnst87 + C85592;
    const double C89310 = C86678 * cnst6;
    const double C86601 =
        ((C94237 - ((C86541 * C89230) * cnst2)) - C94238) - (C94120 * cnst239);
    const double C89305 = C86601 * p;
    const double C82608 = (C89349 - (C89275 * C89310)) - (C89305 * cnst6);
    const double C81443 = C82675 + (zAB * C82608);
    const double cnst1640 = C86601 * cnst6;
    const double C94240 = (C89464 * C94113) * cnst103;
    const double C85150 =
        cnst96 - (((C85166 * C89227) * cnst2) + (C94115 * cnst830));
    const double C94239 = C94166 * C85150;
    const double C86586 =
        ((C94239 - ((C86524 * C89230) * cnst2)) - C94240) - (C94120 * C94213);
    const double C81923 =
        (C89310 - (C89275 * cnst1640)) - ((C86586 * p) * cnst6);
    const double C85501 =
        -(((C85150 * C89235) * cnst2) + ((C89464 * C95620) * cnst84));
    const double C95057 = C85501 * p;
    const double C80588 =
        (C95069 - ((C85383 * C89275) * cnst6)) - (C95057 * cnst6);
    const double C81016 = (cnst736 - C80588) + (zAB * C81923);
    gy[9] += 3 * (C81016 + (xAB * C81443));
    const double C51523 = C83269 + (yAB * C83551);
    const double cnst1664 = 1.5 * C51523;
    const double C89387 = C87882 * cnst0;
    const double C84166 = (C89387 - ((C87944 * C89276) * cnst6)) - C89419;
    const double C69307 =
        (C84166 + (xAB * cnst562)) + (xAB * (cnst562 + (xAB * C84749)));
    const double cnst1672 = 1.5 * C69307;
    const double res6 = cnst1672 - cnst1664;
    gz[13] += res6;
    gx[28] += res6;
    gy[58] += cnst1672 - cnst1664;
    const double C89452 = ((C94274 - ((C89502 * C89227) * cnst2)) - C94275) -
                          ((C90278 * C94169) * cnst1);
    const double cnst1684 = (C89452 * C89446) * cnst1;
    const double cnst1692 = (((C94166 * C89496) - ((C85170 * C89227) * cnst2)) -
                             (C94111 * cnst94)) -
                            (C94115 * cnst1684);
    const double C85154 = cnst1692 + C94335;
    const double C90277 = ((C94293 - ((C90278 * C89227) * cnst2)) - C94294) -
                          ((C90692 * C94169) * cnst1);
    const double cnst1702 = (C90277 * C89446) * cnst1;
    const double cnst1710 = (((C94166 * C89497) - ((C89452 * C89227) * cnst2)) -
                             (C94111 * cnst291)) -
                            (C94115 * cnst1702);
    const double C89451 = cnst1710 + C94340;
    const double cnst1712 = (C89451 * C89446) * cnst1;
    const double C85260 = -(((C85154 * C89235) * cnst2) + (C94122 * cnst1712));
    const double C89239 = C85260 * p;
    const double C80600 =
        (C89416 - ((cnst1131 + (C85387 * C89275)) * cnst6)) - (C89239 * cnst6);
    const double C79720 = ((C89496 * cnst6) - ((C85166 * C89275) * cnst6)) -
                          ((C85150 * p) * cnst6);
    const double cnst1723 = C88004 * cnst6;
    const double C87989 =
        ((C94239 - ((C87882 * C89235) * cnst2)) - C94240) - (C94122 * C94226);
    const double C84104 =
        (C89383 - (C89275 * cnst1723)) - ((C87989 * p) * cnst6);
    const double cnst1732 = C84104 + C79720;
    const double C80213 = cnst1406 + cnst1732;
    const double C79435 = C80213 + (zAB * C80600);
    const double C82409 = -(((C86084 * C89275) + C95067) * cnst6);
    const double C79658 = C82409 + (zAB * C80750);
    const double C79264 = C83143 - C79658;
    gx[48] += 3 * (C79264 + (yAB * C79435));
    const double C83702 = C84799 + (yAB * C84858);
    const double C85457 =
        -(((C85150 * C89230) * cnst2) + ((C89464 * C95618) * cnst84));
    const double C95053 = C85457 * p;
    const double C80456 =
        (C95061 - ((C85290 * C89275) * cnst6)) - (C95053 * cnst6);
    const double C83758 = (cnst751 - C80456) + (yAB * C84104);
    gz[45] += 3 * (C83758 + (xAB * C83702));
    const double C81595 = cnst447 + (yAB * C82768);
    const double C61790 = cnst1575 + (yAB * C81595);
    const double cnst1752 = 1.5 * C61790;
    const double C89321 = C86524 * cnst0;
    const double C82075 = (C89321 - ((C87944 * C89277) * cnst6)) - C89356;
    const double C69857 =
        (C82075 + (xAB * cnst321)) + (xAB * (cnst321 + (xAB * C82768)));
    const double cnst1760 = 1.5 * C69857;
    const double res7 = cnst1760 - cnst1752;
    gx[29] += res7;
    gy[59] += res7;
    gz[14] += cnst1760 - cnst1752;
    const double cnst1761 = C85604 * be;
    const double C84283 = -(((cnst1761 + (C88328 * C89277)) + C89394) * cnst6);
    const double C84329 = C80788 + cnst1568;
    const double C83221 = C84329 + (yAB * C84283);
    const double C35573 = (xAB * C83221) + cnst1575;
    const double cnst1769 = C85166 * be;
    const double C84040 = -(((cnst1769 + (C87899 * C89277)) + C89374) * cnst6);
    const double C83050 = (yAB * C84040) + cnst321;
    const double C89280 = C85154 * cnst0;
    const double cnst1776 = C85260 * cnst6;
    const double C89745 =
        ((C94288 - ((C89729 * C89227) * cnst2)) - C94289) - (C94115 * C94204);
    const double cnst1791 =
        (((C94166 * C85993) - ((C85369 * C89227) * cnst2)) - cnst136) -
        ((C89745 * C94169) * cnst1);
    const double C85370 = cnst1791 + C94338;
    const double C79865 =
        (C89280 - (C89277 * cnst1776)) - ((C85370 * p) * cnst6);
    const double cnst1792 = C79865 + C80635;
    const double C84031 = C80635 + cnst1792;
    const double C83107 = (yAB * C84031) + C82075;
    const double C25673 = C83107 + (xAB * C83050);
    gz[62] += (1.5 * C25673) - (1.5 * C35573);
    const double C79426 = C80573 + (yAB * C80638);
    gx[47] += 3 * ((C83107 - C79480) + (xAB * C79426));
    const double C60690 = cnst1511 + (yAB * C81575);
    const double cnst1799 = 1.5 * C60690;
    const double C91065 =
        ((3 * (C91035 - cnst725)) * cnst104) -
        (((C91050 * C89227) * cnst2) + ((C91882 * C94169) * cnst1));
    const double C86525 = ((3 * (C86541 - cnst239)) * cnst104) -
                          (((C86524 * C89227) * cnst2) + (C94115 * C94213));
    const double C89369 =
        (-(((C86525 * C89235) * cnst2) + ((C91065 * C94176) * cnst1))) * p;
    const double C84157 =
        ((1.5 * cnst242) - ((C87944 * C89275) * cnst6)) - (C89369 * cnst6);
    const double C49323 =
        (C84157 + (xAB * C84050)) + (xAB * (C84050 + (xAB * C84732)));
    const double cnst1828 = 1.5 * C49323;
    const double res8 = cnst1828 - cnst1799;
    gz[12] += res8;
    gy[57] += res8;
    gx[27] += cnst1828 - cnst1799;
    const double C79416 = C80556 + (yAB * C80619);
    const double C90715 =
        ((C94302 - ((C90692 * C89227) * cnst2)) - C94303) - (C94115 * C94211);
    const double cnst1840 = (C90715 * C89446) * cnst1;
    const double cnst1848 = (((C94166 * C90273) - ((C90277 * C89227) * cnst2)) -
                             (C94111 * cnst383)) -
                            (C94115 * cnst1840);
    const double C90309 = cnst1848 + C94348;
    const double cnst1850 = (C90309 * C89446) * cnst1;
    const double cnst1854 =
        ((-(((C89451 * C89235) * cnst2) + (C94122 * cnst1850))) * C94175) *
        cnst1;
    const double C85353 = -(((C85260 * C89230) * cnst2) + cnst1854);
    const double C89245 = C85353 * p;
    const double C79847 = -(((C85260 * C89276) + C89245) * cnst6);
    const double cnst1860 = C79847 + C80616;
    const double C84012 = C80616 + cnst1860;
    const double C83098 = C84166 + (yAB * C84012);
    gx[46] += 3 * ((C83098 - C79470) + (xAB * C79416));
    const double C86661 = -(((C86970 * C89227) * cnst2) + (C94115 * C94215));
    const double cnst1868 = C86661 * cnst6;
    const double cnst1871 = (C86970 - C94215) * cnst104;
    const double C91209 = -(((C91194 * C89227) * cnst2) + (C94115 * C94221));
    const double C86662 =
        cnst1871 - (((C86661 * C89227) * cnst2) + ((C91209 * C94169) * cnst1));
    const double C82111 =
        (C89324 - (C89275 * cnst1868)) - ((C86662 * p) * cnst6);
    const double cnst1882 = C87045 * cnst0;
    const double cnst1886 = (C91194 - C94221) * cnst104;
    const double C94307 = (C90979 * C94113) * cnst103;
    const double C94306 = C94166 * C90882;
    const double C92480 = ((C94306 - ((C92435 * C89230) * cnst2)) - C94307) -
                          ((C92531 * C94175) * cnst1);
    const double cnst1900 =
        (((C94166 * C92307) - ((C92312 * C89230) * cnst2)) - cnst705) -
        ((C92480 * C94175) * cnst1);
    const double C92327 = cnst1900 + C94364;
    const double cnst1906 =
        (-(((C91927 * C89227) * cnst2) + ((C92327 * C94169) * cnst1))) * C94169;
    const double cnst1912 =
        ((cnst1886 - (((C91209 * C89227) * cnst2) + (cnst1906 * cnst1))) *
         C94176) *
        cnst1;
    const double C89314 = (-(((C86662 * C89235) * cnst2) + cnst1912)) * p;
    const double C81160 =
        ((cnst1882 - ((C87030 * C89275) * cnst6)) - (C89314 * cnst6)) +
        (zAB * C82111);
    const double cnst1916 = C81160 + C79319;
    gy[3] += 3 * (cnst1916 + (yAB * C81443));
    const double C82642 = -(((C86678 * C89277) + C89351) * cnst6);
    const double C82709 = cnst447 - C80635;
    const double C81463 = C82709 + (zAB * C82642);
    const double C82147 = -(((C86661 * C89277) + C89327) * cnst6);
    const double cnst1926 = C86661 * cnst0;
    const double C92385 =
        C94364 - (((C93853 * C89235) * cnst2) + ((C94021 * C94176) * cnst1));
    const double C94300 = (C90831 * C94113) * cnst103;
    const double C94299 = C94166 * C90485;
    const double C92043 =
        C94363 - (((C93456 * C89235) * cnst2) + (C94122 * cnst1341));
    const double C92188 = ((C94299 - ((C92043 * C89230) * cnst2)) - C94300) -
                          ((C92385 * C94175) * cnst1);
    const double cnst1952 =
        (((C94166 * C90128) - ((C91580 * C89230) * cnst2)) - cnst1235) -
        ((C92188 * C94175) * cnst1);
    const double C87150 = -(((C87149 * C89227) * cnst2) +
                            (((cnst1952 + C94362) * C94169) * cnst1));
    const double C89332 = C87150 * p;
    const double C81178 =
        ((cnst1926 - ((C87030 * C89277) * cnst6)) - (C89332 * cnst6)) +
        (zAB * C82147);
    const double cnst1958 = C81178 + C79337;
    gy[5] += 3 * (cnst1958 + (yAB * C81463));
    const double C81103 =
        (zAB * C82223) - (((C87149 * C89275) + C89332) * cnst6);
    const double cnst1964 = C81103 + C79658;
    gy[18] += 3 * (cnst1964 + (yAB * C81766));
    const double C95082 = C86009 * cnst0;
    const double C95083 = (C85365 * p) * cnst6;
    const double C80210 = (C95082 - ((C85993 * C89275) * cnst6)) - C95083;
    const double C79490 = C80210 + (zAB * C80597);
    const double C83287 = C81442 + C79490;
    const double C57573 = C83287 + (yAB * C83570);
    const double res9 = 3 * C57573;
    gy[48] += res9;
    gz[3] += res9;
    gx[18] += 3 * C57573;
    const double C95080 = C85604 * cnst0;
    const double C95088 = (C85771 * p) * cnst6;
    const double C82956 = (C95080 - ((C85788 * C89277) * cnst6)) - C95088;
    const double C79649 = C82956 + (yAB * C80788);
    const double C79425 = C80176 + (yAB * C80573);
    const double C83049 = C79649 + C79425;
    const double C55373 = C83049 + (xAB * C81595);
    gz[2] += 3 * C55373;
    const double res10 = 3 * C55373;
    gx[17] += res10;
    gy[47] += res10;
    const double C82427 = (C95082 - ((C86084 * C89276) * cnst6)) - C95088;
    const double C79667 = C82427 + (zAB * C80769);
    const double C80942 = C79667 + C79274;
    const double C66190 = C80942 + (xAB * C83580);
    gy[55] += 3 * C66190;
    const double res11 = 3 * C66190;
    gx[25] += res11;
    gz[10] += res11;
    const double C85215 = -(((C85154 * C89230) * cnst2) + (C94120 * cnst1712));
    const double C79811 = -(((C85215 * C89277) + C89245) * cnst6);
    const double cnst1990 = C85215 * cnst0;
    const double C90533 = ((C94299 - ((C90489 * C89227) * cnst2)) - C94300) -
                          ((C90835 * C94169) * cnst1);
    const double cnst2007 =
        (((C94166 * C89741) - ((C89745 * C89227) * cnst2)) - cnst313) -
        ((C90533 * C94169) * cnst1);
    const double C85402 = -(((C85370 * C89230) * cnst2) +
                            (((cnst2007 + C94345) * C94175) * cnst1));
    const double C89248 = C85402 * p;
    const double C78835 =
        ((cnst1990 - ((C85353 * C89277) * cnst6)) - (C89248 * cnst6)) +
        (zAB * C79811);
    const double cnst2013 = C78835 + C79337;
    gx[11] += 3 * (cnst2013 + (xAB * C79285));
    const double C78737 =
        (zAB * C79847) - (((C85370 * C89276) + C89248) * cnst6);
    const double cnst2019 = C78737 + C79499;
    gx[55] += 3 * (cnst2019 + (xAB * C79444));
    const double cnst2028 = (C93456 - cnst1341) * cnst2;
    const double C93528 =
        cnst2028 - (((C93471 * C89230) * cnst2) + ((C93868 * C94175) * cnst1));
    const double cnst2037 = (C92787 - cnst538) * cnst2;
    const double C92802 =
        cnst2037 - (((C92742 * C89230) * cnst2) + (C94120 * C94233));
    const double C93068 = (3 * cnst1344) - (((C92802 * C89230) * cnst2) +
                                            ((C93528 * C94175) * cnst1));
    const double C89952 = (3 * cnst1381) - (((C89865 * C89230) * cnst2) +
                                            ((C90410 * C95618) * cnst84));
    const double C94262 = (C89952 * C94113) * cnst103;
    const double C85680 = (3 * cnst1389) - (((C85697 * C89230) * cnst2) +
                                            ((C89865 * C95618) * cnst84));
    const double C94261 = C94166 * C85680;
    const double C88418 =
        (3 * cnst541) - (((C88373 * C89230) * cnst2) + (C94120 * C94229));
    const double C88477 = ((C94261 - ((C88418 * C89235) * cnst2)) - C94262) -
                          ((C93068 * C94176) * cnst1);
    const double C89396 = C88477 * p;
    const double C83873 =
        (((3 * cnst1410) - ((C88492 * C89276) * cnst6)) - (C89396 * cnst6)) +
        (yAB * C84365);
    const double C71323 = C83873 + (yAB * C83874);
    const double C83843 = C84220 + (xAB * C84816);
    const double C69673 = C83843 + (xAB * (C84816 + (xAB * C85022)));
    gz[28] += (1.5 * C69673) - (1.5 * C71323);
    const double cnst2075 = C85215 * cnst6;
    const double C89634 =
        ((C94283 - ((C89618 * C89227) * cnst2)) - C94284) - (C94115 * C94202);
    const double cnst2090 =
        (((C94166 * C85588) - ((C85276 * C89227) * cnst2)) - cnst436) -
        ((C89634 * C94169) * cnst1);
    const double C85277 = cnst2090 + cnst1620;
    const double C79793 =
        (C89280 - (C89276 * cnst2075)) - ((C85277 * p) * cnst6);
    const double cnst2092 = C85260 * cnst0;
    const double C94298 = (C90787 * C94113) * cnst103;
    const double C94297 = C94166 * C90366;
    const double C90444 = ((C94297 - ((C90370 * C89227) * cnst2)) - C94298) -
                          ((C90775 * C94169) * cnst1);
    const double cnst2109 =
        (((C94166 * C89630) - ((C89634 * C89227) * cnst2)) - cnst554) -
        ((C90444 * C94169) * cnst1);
    const double C85338 = -(((C85277 * C89235) * cnst2) +
                            (((cnst2109 + cnst1611) * C94176) * cnst1));
    const double C89244 = C85338 * p;
    const double C78826 =
        ((cnst2092 - ((C85353 * C89276) * cnst6)) - (C89244 * cnst6)) +
        (zAB * C79793);
    const double cnst2115 = C78826 + C79328;
    gx[10] += 3 * (cnst2115 + (xAB * C79275));
    const double C79255 = C80004 + (yAB * C80506);
    const double C78717 =
        (yAB * C79811) - (((C85277 * C89277) + C89244) * cnst6);
    const double cnst2122 = C78717 + C79310;
    gx[2] += 3 * (cnst2122 + (xAB * C79255));
    const double cnst2123 = std::sqrt(3);
    const double cnst2125 = cnst2123 * (cnst1108 + (zAB * C83580));
    const double cnst2126 = 0.5 * cnst2123;
    const double cnst2129 = (cnst2126 * C51523) + (cnst2126 * C69307);
    const double res12 = cnst2125 - cnst2129;
    gz[7] += res12;
    gx[22] += res12;
    gy[52] += cnst2125 - cnst2129;
    const double C83863 =
        (yAB * C84347) - (((C88492 * C89275) + (C89261 - C95062)) * cnst6);
    const double C70773 = C83863 + (yAB * C83864);
    const double C79202 = C80456 + (xAB * C80465);
    const double C81214 = cnst751 + (xAB * cnst740);
    const double C69123 = (C81214 - C79202) + (xAB * (C84799 + (xAB * C85005)));
    gz[27] += (1.5 * C69123) - (1.5 * C70773);
    const double cnst2142 = cnst2123 * (C81349 + (zAB * C81622));
    const double cnst2145 = (cnst2126 * C61790) + (cnst2126 * C69857);
    const double res13 = cnst2142 - cnst2145;
    gx[23] += res13;
    gy[53] += res13;
    gz[8] += cnst2142 - cnst2145;
    const double C61423 = C83711 + (yAB * C83712);
    const double C83681 =
        (xAB * C84122) - (((C87989 * C89276) + (C89316 - C95053)) * cnst6);
    const double C59773 = C83681 + (xAB * (C84122 + (xAB * C84875)));
    gz[58] += (1.5 * C59773) - (1.5 * C61423);
    const double cnst2156 = cnst2123 * (cnst968 + (zAB * C83570));
    const double cnst2159 = (cnst2126 * C60690) + (cnst2126 * C49323);
    const double res14 = cnst2156 - cnst2159;
    gz[6] += res14;
    gy[51] += res14;
    gx[21] += cnst2156 - cnst2159;
    const double C60873 = C83701 + (yAB * C83702);
    const double C93412 =
        C94372 - (((C93397 * C89227) * cnst2) + (C94115 * cnst349));
    const double cnst2174 = (C93412 * C89446) * cnst1;
    const double cnst2183 =
        (C94373 - (((C93809 * C89227) * cnst2) + ((C93992 * C94169) * cnst1))) *
        C94169;
    const double C93427 =
        cnst351 - (((C93412 * C89227) * cnst2) + (cnst2183 * cnst1));
    const double C92598 =
        cnst396 - (((C92583 * C89227) * cnst2) + (C94115 * cnst2174));
    const double C92613 =
        ((3 * (C92583 - cnst2174)) * cnst104) -
        (((C92598 * C89227) * cnst2) + ((C93427 * C94169) * cnst1));
    const double C89480 =
        ((3 * (C89444 - cnst674)) * cnst104) -
        (((C89464 * C89227) * cnst2) + ((C90321 * C95615) * cnst84));
    const double C94242 = (C89480 * C94113) * cnst103;
    const double C85132 =
        ((3 * (C85166 - cnst830)) * cnst104) -
        (((C85150 * C89227) * cnst2) + ((C89464 * C95615) * cnst84));
    const double C94241 = C94166 * C85132;
    const double C87883 = ((3 * (C87899 - cnst696)) * cnst104) -
                          (((C87882 * C89227) * cnst2) + (C94115 * C94226));
    const double C87974 = ((C94241 - ((C87883 * C89235) * cnst2)) - C94242) -
                          ((C92613 * C94176) * cnst1);
    const double C89372 = C87974 * p;
    const double C83671 =
        (((3 * cnst1330) - ((C87989 * C89275) * cnst6)) - (C89372 * cnst6)) +
        (xAB * C84104);
    const double C59223 = C83671 + (xAB * (C84104 + (xAB * C84858)));
    gz[57] += (1.5 * C59223) - (1.5 * C60873);
    const double C84833 = cnst1064 + C82393;
    const double C83722 = C84833 + (yAB * C84892);
    const double C61973 = C83721 + (yAB * C83722);
    const double cnst2234 = ((C85166 * C89277) + C95058) * cnst6;
    const double cnst2235 = C80253 + C80260;
    const double C84140 = cnst2234 + cnst2235;
    const double cnst2238 = C85501 * be;
    const double C94279 = (C90321 * C94113) * cnst103;
    const double C94278 = C94166 * C89464;
    const double C92879 = ((C94278 - ((C92598 * C89235) * cnst2)) - C94279) -
                          ((C93427 * C94176) * cnst1);
    const double cnst2255 =
        (((C94166 * C85501) - ((C87989 * C89235) * cnst2)) - C94316) -
        ((C92879 * C94176) * cnst1);
    const double C89422 = ((cnst2255 + C94366) * p) * cnst6;
    const double C83691 =
        ((C89387 - ((cnst2238 + (C87989 * C89277)) * cnst6)) - C89422) +
        (xAB * C84140);
    const double C60323 = C83691 + (xAB * (C84140 + (xAB * C84892)));
    gz[59] += (1.5 * C60323) - (1.5 * C61973);
    const double C80494 = -(((C85290 * C89277) + C95071) * cnst6);
    const double C79224 = C80494 + (xAB * C80503);
    const double C81234 = C82012 + (xAB * C82393);
    const double C70223 = (C81234 - C79224) + (xAB * (C84833 + (xAB * C85039)));
    const double cnst2267 = C85950 * be;
    const double C94286 = (C90410 * C94113) * cnst103;
    const double C94285 = C94166 * C89865;
    const double C93169 = ((C94285 - ((C92802 * C89235) * cnst2)) - C94286) -
                          ((C93528 * C94176) * cnst1);
    const double cnst2284 =
        (((C94166 * C85950) - ((C88492 * C89235) * cnst2)) - C94264) -
        ((C93169 * C94176) * cnst1);
    const double C89427 = ((cnst2284 + C94367) * p) * cnst6;
    const double C83883 =
        ((C89403 - ((cnst2267 + (C88492 * C89277)) * cnst6)) - C89427) +
        (yAB * C84383);
    const double C71873 = C83883 + (yAB * C83884);
    gz[29] += (1.5 * C70223) - (1.5 * C71873);
    const double C84247 = -(((C88328 * C89275) + C89391) * cnst6);
    const double C84293 = C80750 + cnst1504;
    const double C83201 = C84293 + (yAB * C84247);
    const double C34473 = cnst1511 + (xAB * C83201);
    const double cnst2292 = C87914 * cnst6;
    const double C84002 =
        (cnst2292 - ((C87899 * C89275) * cnst6)) - (C94116 * C89387);
    const double C83030 = C84050 + (yAB * C84002);
    const double C85136 = (((C94237 - ((C85154 * C89227) * cnst2)) - C94238) -
                           (C94115 * cnst1712)) +
                          ((C85170 - cnst1684) * cnst2);
    const double cnst2321 = (((C94166 * C89444) - ((C89451 * C89227) * cnst2)) -
                             (C94111 * cnst674)) -
                            (C94115 * cnst1850);
    const double C89468 = cnst2321 + ((C89452 - cnst1702) * cnst2);
    const double C94172 = (C89468 * C89446) * cnst1;
    const double C85245 = -(((C85136 * C89235) * cnst2) + (C94122 * C94172));
    const double C89238 = C85245 * p;
    const double C79829 =
        (C89247 - (((C85383 * be) + (C85260 * C89275)) * cnst6)) -
        (C89238 * cnst6);
    const double cnst2325 = C79829 + C80597;
    const double C83993 = C80597 + cnst2325;
    const double C83089 = C84157 + (yAB * C83993);
    const double C24573 = C83089 + (xAB * C83030);
    gz[60] += (1.5 * C24573) - (1.5 * C34473);
    const double C80539 = cnst975 + C84050;
    const double C79406 = C80539 + (yAB * C80600);
    gx[45] += 3 * ((C83089 - C79460) + (xAB * C79406));
    const double C78958 =
        (yAB * C80004) - (((C85622 * C89277) + (C89377 - C95073)) * cnst6);
    const double C51707 = C78958 + (yAB * C79255);
    const double cnst2338 = C79811 + C80503;
    const double C81904 = C80503 + cnst2338;
    const double C80892 =
        (xAB * C81904) - (((C86525 * C89277) + C89369) * cnst6);
    const double C50057 =
        (C80892 - C79224) + (xAB * (cnst2338 + (xAB * C80506)));
    gx[14] += (1.5 * C50057) - (1.5 * C51707);
    const double C79640 = C82939 + (yAB * C80769);
    const double C61057 = (cnst619 - C79640) + (yAB * C79416);
    const double C80607 = -(((C85383 * C89276) + C95071) * cnst6);
    const double C79381 = C80607 + (xAB * C80616);
    const double C83009 =
        (xAB * C84012) - (((C87883 * C89276) + C89369) * cnst6);
    const double C59407 =
        (C83009 - C79381) + (xAB * (cnst1860 + (xAB * C80619)));
    gx[58] += (1.5 * C59407) - (1.5 * C61057);
    const double C79370 = C80588 + (xAB * C80597);
    const double C83170 = cnst736 + (xAB * cnst641);
    const double C68940 = (C83170 - C79370) + (xAB * (C82675 + (xAB * C82881)));
    const double C82922 = -(((C85788 * C89275) + C95063) * cnst6);
    const double C79631 = C82922 + (yAB * C80750);
    const double C83200 =
        (yAB * C84293) - (((C88418 * C89275) + C89395) * cnst6);
    const double C70590 = (C83200 - C79631) + (yAB * C81737);
    gy[27] += (1.5 * C68940) - (1.5 * C70590);
    const double C84021 = -(((C87899 * C89276) + C89371) * cnst6);
    const double C83040 = cnst562 + (yAB * C84021);
    const double C25123 = C83098 + (xAB * C83040);
    const double cnst2383 = C88372 * cnst6;
    const double C84265 =
        (cnst2383 - ((C88328 * C89276) * cnst6)) - (C94116 * C89403);
    const double C84311 = C80769 + cnst1603;
    const double C83211 = C84311 + (yAB * C84265);
    const double C35023 = C83269 + (xAB * C83211);
    gz[61] += (1.5 * C25123) - (1.5 * C35023);
    const double C80011 = -cnst1053;
    const double C78985 = C82956 + (zAB * C80011);
    const double C86128 = (3 * C95638) - (((C86145 * C89235) * cnst2) +
                                          ((C90143 * C95620) * cnst84));
    const double C84622 =
        ((3 * C95082) - ((C86145 * C89277) * cnst6)) - ((C86128 * p) * cnst6);
    const double C79165 = C84622 + (zAB * C80260);
    const double C92115 =
        cnst2028 - (((C92043 * C89235) * cnst2) + ((C92385 * C94176) * cnst1));
    const double C91378 =
        cnst2037 - (((C91302 * C89235) * cnst2) + (C94122 * C94222));
    const double C91780 = (3 * C94362) - (((C91378 * C89235) * cnst2) +
                                          ((C92115 * C94176) * cnst1));
    const double C90214 = (3 * C95640) - (((C90143 * C89235) * cnst2) +
                                          ((C90545 * C95620) * cnst84));
    const double C94270 = (C90214 * C94113) * cnst103;
    const double C94269 = C94166 * C86128;
    const double cnst2439 =
        ((3 * C94359) - (((C87440 * C89235) * cnst2) + (C94122 * C94218))) *
        C89230;
    const double C89346 = (((C94269 - (cnst2439 * cnst2)) - C94270) -
                           ((C91780 * C94175) * cnst1)) *
                          p;
    const double C81376 =
        (((3 * cnst1221) - ((C87483 * C89277) * cnst6)) - (C89346 * cnst6)) +
        (zAB * C82448);
    const double cnst2444 = C81376 + C79165;
    gz[20] += 3 * ((cnst2444 - C78985) + (yAB * C83911));
    const double C79762 = -cnst2234;
    const double C78775 = C80494 + (yAB * C79762);
    const double cnst2449 =
        ((C82012 - C82445) + (yAB * C80253)) + (C82445 + (yAB * C80260));
    gz[47] += 3 * ((cnst2449 - C78775) + (xAB * C83722));
    const double C79741 = -cnst1324;
    const double C78795 = C80607 + (zAB * C79741);
    const double C84603 = -(((C86145 * C89276) + C95076) * cnst6);
    const double C79155 = C84603 + (zAB * C80240);
    const double C79158 =
        (zAB * C80233) - (((C86056 * C89276) + (C89319 - C95076)) * cnst6);
    const double cnst2460 = C79158 + C79155;
    gz[55] += 3 * ((cnst2460 - C78795) + (xAB * C83740));
    const double C79971 = -cnst1403;
    const double C78965 = C82922 + (zAB * C79971);
    const double C84584 = -(((C86145 * C89275) + C95070) * cnst6);
    const double C79145 = C84584 + (zAB * C80220);
    const double C81358 =
        (zAB * C82412) - (((C87483 * C89275) + (C89263 - C95070)) * cnst6);
    const double cnst2471 = C81358 + C79145;
    gz[18] += 3 * ((cnst2471 - C78965) + (yAB * C83893));
    const double C95085 = C85166 * cnst0;
    const double C80626 = (C95085 - ((C85383 * C89277) * cnst6)) - C95083;
    const double C78805 = C80626 + (zAB * C79762);
    const double C86133 = ((C94269 - ((C86132 * C89227) * cnst2)) - C94270) -
                          ((C90218 * C94169) * cnst1);
    const double C80422 =
        ((3 * cnst1316) - ((C86056 * C89277) * cnst6)) - ((C86133 * p) * cnst6);
    const double C79168 = C80422 + (zAB * C80253);
    const double cnst2489 = C79168 + C79165;
    gz[56] += 3 * ((cnst2489 - C78805) + (xAB * C83749));
    const double cnst2491 = C78988 + C78985;
    gy[11] += 3 * ((cnst2491 - C78805) + (xAB * C81463));
    const double cnst2495 = C86601 * cnst0;
    const double C81726 =
        ((cnst2495 - (((cnst850 + C88020) * C89277) * cnst6)) - C89360) +
        (xAB * C82709);
    const double C70040 = C81726 + (xAB * (C82709 + (xAB * C82915)));
    const double cnst2502 = C85680 * be;
    const double C83220 =
        (yAB * C84329) - (((cnst2502 + (C88418 * C89277)) + C89396) * cnst6);
    const double C71690 = (C83220 - C79649) + (yAB * C81757);
    gy[29] += (1.5 * C70040) - (1.5 * C71690);
    const double cnst2509 = C86348 * be;
    const double C89325 = C86661 * p;
    const double C82625 =
        (C89350 - ((cnst2509 + (C86678 * C89276)) * cnst6)) - (C89325 * cnst6);
    const double C82692 = cnst1089 + C84256;
    const double C81453 = C82692 + (zAB * C82625);
    const double C78975 = C82939 + (zAB * C79991);
    const double cnst2518 = C78978 + C78975;
    gy[10] += 3 * ((cnst2518 - C78795) + (xAB * C81453));
    const double cnst2520 = C82147 + C80503;
    const double C81433 = cnst2520 + (yAB * C82642);
    const double C82201 = -(((C85697 * C89277) + C95073) * cnst6);
    const double C78955 = C82201 + (yAB * C80011);
    const double cnst2526 = C78958 + C78955;
    gy[2] += 3 * ((cnst2526 - C78775) + (xAB * C81433));
    const double C86999 = -(((C87015 * C89227) * cnst2) + (C94115 * C94216));
    const double C89326 = C86999 * p;
    const double C82129 =
        (C89310 - (((C85588 * be) + (C86661 * C89276)) * cnst6)) -
        (C89326 * cnst6);
    const double cnst2538 = C82129 + C80484;
    const double C81424 = cnst2538 + (yAB * C82625);
    const double C95081 = (C85272 * p) * cnst6;
    const double C80475 = (C95085 - ((C85290 * C89276) * cnst6)) - C95081;
    const double C78765 = C80475 + (yAB * C79741);
    const double C82182 =
        ((3 * C95080) - ((C85697 * C89276) * cnst6)) - ((C85680 * p) * cnst6);
    const double C78945 = C82182 + (yAB * C79991);
    const double C85685 = ((C94261 - ((C85684 * C89227) * cnst2)) - C94262) -
                          ((C89956 * C94169) * cnst1);
    const double C80140 =
        ((3 * cnst1279) - ((C85622 * C89276) * cnst6)) - ((C85685 * p) * cnst6);
    const double C78948 = C80140 + (yAB * C79984);
    const double cnst2563 = C78948 + C78945;
    gy[1] += 3 * ((cnst2563 - C78765) + (xAB * C81424));
    const double C89234 = C85215 * p;
    const double C80468 =
        (C89350 - ((cnst2509 + (C85294 * C89275)) * cnst6)) - (C89234 * cnst6);
    const double C79265 = C80539 + (zAB * C80468);
    const double C78785 = C80588 + (zAB * C79720);
    const double cnst2572 = C81016 + C78785;
    gx[3] += 3 * ((cnst2572 - C78965) + (yAB * C79265));
    const double C79246 = C79984 + (yAB * C80487);
    const double C51157 = C78948 + (yAB * C79246);
    const double cnst2577 = C79793 + C80484;
    const double C79213 = C80475 + (xAB * C80484);
    const double C81885 = C80484 + cnst2577;
    const double cnst2581 = C85132 * be;
    const double C86571 = ((C94241 - ((C86525 * C89230) * cnst2)) - C94242) -
                          ((C91065 * C94175) * cnst1);
    const double C89303 = C86571 * p;
    const double C80882 =
        (xAB * C81885) - (((cnst2581 + (C86525 * C89276)) + C89303) * cnst6);
    const double C49507 =
        (C80882 - C79213) + (xAB * (cnst2577 + (xAB * C80487)));
    gx[13] += (1.5 * C49507) - (1.5 * C51157);
    const double C61607 = C79425 + (yAB * C79426);
    const double C79392 = C80626 + (xAB * C80635);
    const double C83019 =
        (xAB * C84031) - (((cnst2581 + (C87883 * C89277)) + C89372) * cnst6);
    const double C59957 =
        (C83019 - C79392) + (xAB * (cnst1792 + (xAB * C80638)));
    gx[59] += (1.5 * C59957) - (1.5 * C61607);
    const double C85200 = -(((C85136 * C89230) * cnst2) + (C94120 * C94172));
    const double C89233 = C85200 * p;
    const double C79775 =
        (C89241 - (((C85290 * be) + (C85215 * C89275)) * cnst6)) -
        (C89233 * cnst6);
    const double C90902 = ((C94306 - ((C90886 * C89227) * cnst2)) - C94307) -
                          ((C90983 * C94169) * cnst1);
    const double cnst2638 =
        (((C94166 * C90711) - ((C90715 * C89227) * cnst2)) - cnst345) -
        ((C90902 * C94169) * cnst1);
    const double cnst2647 = ((C94166 * C90305) - ((C90309 * C89227) * cnst2)) -
                            ((C90727 * C94113) * cnst103);
    const double C90325 =
        (cnst2647 - (((cnst2638 + C94351) * C94169) * cnst1)) +
        ((C90277 - cnst1840) * cnst2);
    const double C89760 =
        -(((C89468 * C89235) * cnst2) + ((C90325 * C94176) * cnst1));
    const double C89251 =
        (-(((C85245 * C89230) * cnst2) + ((C89760 * C94175) * cnst1))) * p;
    const double C79936 =
        ((C85548 * cnst6) - (((C85544 * be) + (C85353 * C89275)) * cnst6)) -
        (C89251 * cnst6);
    const double C78817 = C79936 + (zAB * C79775);
    const double cnst2660 = C78817 + C79319;
    gx[9] += 3 * (cnst2660 + (xAB * C79265));
    const double cnst2663 = C85365 * be;
    const double C94336 = (C85136 - C94172) * cnst104;
    const double C89246 =
        (C94336 - (((C85245 * C89235) * cnst2) + ((C89760 * C94176) * cnst1))) *
        p;
    const double C89282 = C89246 * cnst6;
    const double C78727 =
        ((cnst771 - ((cnst2663 + (C85370 * C89275)) * cnst6)) - C89282) +
        (zAB * C79829);
    const double cnst2673 = C78727 + C79490;
    gx[54] += 3 * (cnst2673 + (xAB * C79435));
    const double C60507 = (C81631 - C79631) + (yAB * C79406);
    const double C87884 = (4 * C94366) - (((C87883 * C89227) * cnst2) +
                                          ((C92613 * C94169) * cnst1));
    const double C82999 = (((4 * C89387) - ((C87883 * C89275) * cnst6)) -
                           ((C87884 * p) * cnst6)) +
                          (xAB * C83993);
    const double C58857 =
        (C82999 - C79370) + (xAB * (cnst2325 + (xAB * C80600)));
    gx[57] += (1.5 * C58857) - (1.5 * C60507);
    const double C84490 = -(((C88724 * C89275) + C89406) * cnst6);
    const double C83372 = C84535 + (yAB * C84490);
    const double cnst2699 = C88537 * cnst0;
    const double C94371 = (C92849 - C94234) * cnst104;
    const double cnst2709 =
        ((((zAB * C94354) * cnst2) + ((C94122 * C94355) * cnst1)) * C94198) *
        cnst10;
    const double cnst2718 =
        ((((zAB * C94352) * cnst2) + ((C94122 * C94353) * cnst1)) * C94198) *
        cnst10;
    const double C94051 =
        ((C94306 - (((-cnst2718) * C89235) * cnst2)) - C94307) -
        (((-cnst2709) * C94176) * cnst1);
    const double cnst2730 =
        (((C94166 * C93906) - ((C93912 * C89235) * cnst2)) - cnst904) -
        ((C94051 * C94176) * cnst1);
    const double C93927 = cnst2730 + C94373;
    const double cnst2736 =
        (-(((C93587 * C89227) * cnst2) + ((C93927 * C94169) * cnst1))) * C94169;
    const double cnst2742 =
        ((C94371 - (((C92864 * C89227) * cnst2) + (cnst2736 * cnst1))) *
         C94175) *
        cnst1;
    const double C89384 = (-(((C88111 * C89230) * cnst2) + cnst2742)) * p;
    const double C83431 =
        ((cnst2699 - ((C88753 * C89275) * cnst6)) - (C89384 * cnst6)) +
        (yAB * C84481);
    gz[30] += (cnst2123 * (C83431 + (xAB * C83372))) -
              ((cnst2126 * C34473) + (cnst2126 * C24573));
    const double cnst2751 = C81923 + C79720;
    const double C79964 = cnst1403 + cnst2751;
    const double C79237 = C79964 + (yAB * C80468);
    const double C79961 = (C95080 - ((C85588 * C89275) * cnst6)) - C95081;
    const double C79292 = C79961 + (yAB * C80465);
    const double cnst2758 = C85272 * be;
    const double cnst2768 =
        (-(((C89468 * C89230) * cnst2) + ((C90325 * C94175) * cnst1))) * C94175;
    const double C89278 =
        ((C94336 - (((C85200 * C89230) * cnst2) + (cnst2768 * cnst1))) * p) *
        cnst6;
    const double C78697 =
        ((cnst1419 - ((cnst2758 + (C85277 * C89275)) * cnst6)) - C89278) +
        (yAB * C79775);
    const double cnst2773 = C78697 + C79292;
    gx[0] += 3 * (cnst2773 + (xAB * C79237));
    gx[8] += (cnst2123 * (C79284 + (zAB * C79285))) -
             ((cnst2126 * C51707) + (cnst2126 * C50057));
    gx[52] += (cnst2123 * (C79158 + (zAB * C79444))) -
              ((cnst2126 * C61057) + (cnst2126 * C59407));
    const double C88448 = (4 * C94367) - (((C88418 * C89230) * cnst2) +
                                          ((C93068 * C94175) * cnst1));
    const double C83210 = (((4 * C89403) - ((C88418 * C89276) * cnst6)) -
                           ((C88448 * p) * cnst6)) +
                          (yAB * C84311);
    const double C31723 = C83210 + (yAB * C83211);
    const double C83180 = C84067 + (xAB * C84256);
    const double C30073 = C83180 + (xAB * (C84256 + (xAB * C84265)));
    const double C21823 = cnst619 + (yAB * C83040);
    const double C20173 = C83009 + (xAB * (C84012 + (xAB * C84021)));
    gz[73] += (((0.75 * C20173) - (0.75 * C21823)) - (0.75 * C30073)) +
              (0.75 * C31723);
    gy[21] += (cnst2123 * (C81358 + (zAB * C81766))) -
              ((cnst2126 * C70590) + (cnst2126 * C68940));
    const double C89285 = C85136 * cnst0;
    const double C79723 =
        ((C85170 * cnst6) - ((cnst1769 + (C85154 * C89275)) * cnst6)) -
        (C94116 * C89285);
    const double C78728 = C79829 + (zAB * C79723);
    const double C27507 = C78817 + (yAB * C78728);
    const double C79974 = -(((cnst1761 + (C85592 * C89275)) + C89253) * cnst6);
    const double C78908 = (zAB * C79974) + cnst641;
    const double C37407 = (C79319 + cnst1916) + (yAB * C78908);
    gx[63] += (1.5 * C27507) - (1.5 * C37407);
    const double cnst2846 = ((C94297 - ((C91927 * C89230) * cnst2)) - C94298) -
                            ((C92327 * C94175) * cnst1);
    const double C91984 = cnst2846 + ((C91912 - cnst1486) * cnst2);
    const double C91624 =
        -(((C91255 * C89235) * cnst2) + ((C91984 * C94176) * cnst1));
    const double C89338 =
        (-(((C87134 * C89227) * cnst2) + ((C91624 * C94169) * cnst1))) * p;
    const double C82312 =
        ((C86927 * cnst6) - (((C85907 * be) + (C87030 * C89276)) * cnst6)) -
        (C89338 * cnst6);
    const double C81169 = C82312 + (zAB * C82129);
    const double cnst2858 = C81169 + C79328;
    gy[4] += 3 * (cnst2858 + (yAB * C81453));
    const double cnst2861 = C85771 * be;
    const double C94358 = (C87015 - C94216) * cnst104;
    const double C89333 =
        (C94358 - (((C87134 * C89235) * cnst2) + ((C91624 * C94176) * cnst1))) *
        p;
    const double C89361 = C89333 * cnst6;
    const double C81113 =
        ((cnst1009 - ((cnst2861 + (C87149 * C89276)) * cnst6)) - C89361) +
        (zAB * C82241);
    const double cnst2871 = C81113 + C79667;
    gy[19] += 3 * (cnst2871 + (yAB * C81775));
    const double C69490 = (C83180 - C79381) + (xAB * (C82692 + (xAB * C82898)));
    const double C71140 = (C83210 - C79640) + (yAB * C81747);
    gy[28] += (1.5 * C69490) - (1.5 * C71140);
    const double C84508 = -(((C88724 * C89276) + C89408) * cnst6);
    const double C83382 = C84552 + (yAB * C84508);
    const double cnst2884 = C88110 * cnst0;
    const double cnst2893 =
        (-(((C93587 * C89230) * cnst2) + ((C93927 * C94175) * cnst1))) * C94175;
    const double cnst2899 =
        ((C94371 - (((C93125 * C89230) * cnst2) + (cnst2893 * cnst1))) *
         C94169) *
        cnst1;
    const double C89398 = (-(((C88507 * C89227) * cnst2) + cnst2899)) * p;
    const double C83440 =
        ((cnst2884 - ((C88753 * C89276) * cnst6)) - (C89398 * cnst6)) +
        (yAB * C84499);
    gz[31] += (cnst2123 * (C83440 + (xAB * C83382))) -
              ((cnst2126 * C35023) + (cnst2126 * C25123));
    const double cnst2911 = C86009 * be;
    const double C89414 = C88798 * cnst0;
    const double C84526 =
        ((C88797 * cnst6) - ((cnst2911 + (C88724 * C89277)) * cnst6)) -
        (C94116 * C89414);
    const double C83392 = C84569 + (yAB * C84526);
    const double cnst2933 = ((C94299 - ((C93587 * C89235) * cnst2)) - C94300) -
                            ((C93927 * C94176) * cnst1);
    const double C93659 = cnst2933 + ((C93572 - cnst911) * cnst2);
    const double C93198 =
        -(((C92924 * C89230) * cnst2) + ((C93659 * C94175) * cnst1));
    const double C89413 =
        (-(((C88841 * C89227) * cnst2) + ((C93198 * C94169) * cnst1))) * p;
    const double C84661 =
        ((C88285 * cnst6) - (((C86218 * be) + (C88753 * C89277)) * cnst6)) -
        (C89413 * cnst6);
    gz[32] += (cnst2123 * ((C84661 + (yAB * C84517)) + (xAB * C83392))) -
              ((cnst2126 * C35573) + (cnst2126 * C25673));
    const double C94292 = (C90545 * C94113) * cnst103;
    const double C94291 = C94166 * C90143;
    const double C91653 = ((C94291 - ((C91378 * C89230) * cnst2)) - C94292) -
                          ((C92115 * C94175) * cnst1);
    const double cnst2963 =
        (((C94166 * C86305) - ((C87483 * C89230) * cnst2)) - C94272) -
        ((C91653 * C94175) * cnst1);
    const double C89362 = ((cnst2963 + C94360) * p) * cnst6;
    const double C81123 =
        ((cnst1553 - ((C87149 * C89277) * cnst6)) - C89362) + (zAB * C82259);
    const double cnst2964 = C81123 + C79676;
    gy[20] += 3 * (cnst2964 + (yAB * C81784));
    const double C79765 = -(((C85154 * C89277) + C89239) * cnst6);
    const double C78748 = C79865 + (zAB * C79765);
    const double C28607 = C78835 + (yAB * C78748);
    const double C80014 = -(((C85592 * C89277) + C89391) * cnst6);
    const double C78928 = cnst447 + (zAB * C80014);
    const double C38507 = (C79337 + cnst1958) + (yAB * C78928);
    gx[65] += (1.5 * C28607) - (1.5 * C38507);
    const double C83060 = cnst1732 + (zAB * C84002);
    const double C27873 = C83143 + (yAB * C83060);
    const double C83231 = cnst1407 + (zAB * C84247);
    const double C37773 = (C79658 + cnst1964) + (yAB * C83231);
    gz[63] += (1.5 * C27873) - (1.5 * C37773);
    const double C89808 = ((C94291 - ((C89809 * C89227) * cnst2)) - C94292) -
                          ((C90549 * C94169) * cnst1);
    const double cnst3001 =
        (((C94166 * C86262) - ((C86056 * C89227) * cnst2)) - cnst174) -
        ((C89808 * C94169) * cnst1);
    const double C89283 = ((cnst3001 + C94339) * p) * cnst6;
    const double C78747 =
        ((cnst1776 - ((C85370 * C89277) * cnst6)) - C89283) + (zAB * C79865);
    const double cnst3002 = C78747 + C79508;
    gx[56] += 3 * (cnst3002 + (xAB * C79453));
    const double C82156 = -(((C86970 * C89277) + C89328) * cnst6);
    const double C81124 = C82259 + (zAB * C82156);
    const double C37040 = C81178 + (xAB * C81124);
    const double C81913 = -(((C86541 * C89277) + C89371) * cnst6);
    const double C80953 = cnst321 + (zAB * C81913);
    const double C27140 = (C79337 + cnst2013) + (xAB * C80953);
    gy[71] += (1.5 * C27140) - (1.5 * C37040);
    const double C83241 = cnst1533 + (zAB * C84265);
    const double C36673 = C83296 + (xAB * C83241);
    const double C83070 = cnst1328 + (zAB * C84021);
    const double C26773 = (C79499 + cnst2019) + (xAB * C83070);
    gz[70] += (1.5 * C26773) - (1.5 * C36673);
    gy[23] += (cnst2123 * (C81376 + (zAB * C81784))) -
              ((cnst2126 * C71690) + (cnst2126 * C70040));
    const double C89682 = ((C94285 - ((C89683 * C89227) * cnst2)) - C94286) -
                          ((C90414 * C94169) * cnst1);
    const double cnst3044 =
        (((C94166 * C85863) - ((C85622 * C89227) * cnst2)) - cnst492) -
        ((C89682 * C94169) * cnst1);
    const double C89279 = ((cnst3044 + C94337) * p) * cnst6;
    const double C78707 =
        ((cnst2075 - ((C85277 * C89276) * cnst6)) - C89279) + (yAB * C79793);
    const double cnst3045 = C78707 + C79301;
    gx[1] += 3 * (cnst3045 + (xAB * C79246));
    const double cnst3047 = C79775 + C80465;
    const double C86526 = (4 * C94357) - (((C86525 * C89227) * cnst2) +
                                          ((C91065 * C94169) * cnst1));
    const double C81866 = C80465 + cnst3047;
    const double C80872 = (((4 * C89321) - ((C86525 * C89275) * cnst6)) -
                           ((C86526 * p) * cnst6)) +
                          (xAB * C81866);
    const double C48957 =
        (C80872 - C79202) + (xAB * (cnst3047 + (xAB * C80468)));
    const double cnst3066 = C85863 * be;
    const double C78938 =
        ((C89292 - ((cnst3066 + (C85622 * C89275)) * cnst6)) - C89279) +
        (yAB * C79964);
    const double C50607 = C78938 + (yAB * C79237);
    gx[12] += (1.5 * C48957) - (1.5 * C50607);
    const double C89337 = C87015 * cnst0;
    const double C82138 =
        ((C87014 * cnst6) - ((cnst1761 + (C86970 * C89276)) * cnst6)) -
        (C94116 * C89337);
    const double C81114 = C82241 + (zAB * C82138);
    const double C36490 = C81169 + (xAB * C81114);
    const double C81894 = -(((cnst1769 + (C86541 * C89276)) + C89305) * cnst6);
    const double C80943 = (zAB * C81894) + cnst562;
    const double C26590 = (C79328 + cnst2115) + (xAB * C80943);
    gy[70] += (1.5 * C26590) - (1.5 * C36490);
    gx[7] += (cnst2123 * (C79274 + (zAB * C79275))) -
             ((cnst2126 * C51157) + (cnst2126 * C49507));
    gx[53] += (cnst2123 * (C79168 + (zAB * C79453))) -
              ((cnst2126 * C61607) + (cnst2126 * C59957));
    const double C78898 = (yAB * C80014) - (cnst1064 - cnst2520);
    const double C35207 = cnst2526 + (xAB * C78898);
    const double C78718 = C79811 + (yAB * C79765);
    const double C79755 = -(((C85136 * C89277) + C89238) * cnst6);
    const double C25307 =
        (((yAB * C79755) - (((C85200 * C89277) + C89251) * cnst6)) + C78775) +
        (xAB * C78718);
    gx[62] += (1.5 * C25307) - (1.5 * C35207);
    const double cnst3113 = C86556 * cnst6;
    const double C79994 =
        (cnst3113 - ((C85592 * C89276) * cnst6)) - (C94116 * C89292);
    const double C78918 = C84256 + (zAB * C79994);
    const double C36307 = cnst2518 + (xAB * C78918);
    const double C79744 = -(((C85154 * C89276) + C89234) * cnst6);
    const double C78738 = C79847 + (zAB * C79744);
    const double C79734 = -(((C85136 * C89276) + C89233) * cnst6);
    const double C26407 =
        (((zAB * C79734) - (((C85245 * C89276) + C89251) * cnst6)) + C78795) +
        (xAB * C78738);
    gx[70] += (1.5 * C26407) - (1.5 * C36307);
    const double C36857 = cnst2491 + (xAB * C78928);
    const double cnst3142 =
        (((C89285 - ((C85245 * C89277) * cnst6)) - C89282) + (zAB * C79755)) +
        C78805;
    const double C26957 = cnst3142 + (xAB * C78748);
    gx[71] += (1.5 * C26957) - (1.5 * C36857);
    const double cnst3146 = C86262 * be;
    const double C79148 =
        ((C89295 - ((cnst3146 + (C86056 * C89275)) * cnst6)) - C89283) +
        (zAB * C80213);
    gx[51] += (cnst2123 * (C79148 + (zAB * C79435))) -
              ((cnst2126 * C60507) + (cnst2126 * C58857));
    const double C31173 = C83200 + (yAB * C83201);
    const double C29523 = C83170 + (xAB * (cnst641 + (xAB * C84247)));
    const double C21273 = C81631 + (yAB * C83030);
    const double C19623 = C82999 + (xAB * (C83993 + (xAB * C84002)));
    gz[72] += (((0.75 * C19623) - (0.75 * C21273)) - (0.75 * C29523)) +
              (0.75 * C31173);
    const double C78888 = (C80484 + cnst2538) + (yAB * C79994);
    const double C34657 = cnst2563 + (xAB * C78888);
    const double C78708 = C79793 + (yAB * C79744);
    const double cnst3176 =
        (((C89285 - ((C85200 * C89276) * cnst6)) - C89278) + (yAB * C79734)) +
        C78765;
    const double C24757 = cnst3176 + (xAB * C78708);
    gx[61] += (1.5 * C24757) - (1.5 * C34657);
    const double C80223 = -(((cnst2911 + (C85997 * C89275)) + C89266) * cnst6);
    const double cnst3183 = C86145 * be;
    const double C79088 =
        (zAB * C80223) - (((cnst3183 + (C86072 * C89275)) + C89269) * cnst6);
    gx[33] += (cnst2123 * ((yAB * C79088) + cnst968)) -
              ((cnst2126 * C37407) + (cnst2126 * C27507));
    const double cnst3194 = C80004 + C80011;
    const double C80923 = cnst3194 + (yAB * C81913);
    const double C25490 = (C79310 + cnst2122) + (xAB * C80923);
    const double C82205 = -(((C87015 * C89277) + C89331) * cnst6);
    const double C81094 = (C82205 + C80011) + (yAB * C82156);
    const double C81151 =
        (C80001 - (((C86999 * C89277) + C89338) * cnst6)) + (yAB * C82147);
    const double C35390 = C81151 + (xAB * C81094);
    gy[62] += (1.5 * C25490) - (1.5 * C35390);
    const double C81875 =
        (cnst3113 - ((C86541 * C89275) * cnst6)) - (C94116 * C89321);
    const double C80933 = C84050 + (zAB * C81875);
    const double C27690 = cnst2572 + (yAB * C80933);
    const double C82120 = -(((C86970 * C89275) + C89325) * cnst6);
    const double C81104 = C82223 + (zAB * C82120);
    const double C82167 = -(((C87015 * C89275) + C89326) * cnst6);
    const double C37590 =
        (((zAB * C82167) - (((C87134 * C89275) + C89338) * cnst6)) + C78965) +
        (yAB * C81104);
    gy[63] += (1.5 * C27690) - (1.5 * C37590);
    const double C28790 = cnst2491 + (yAB * C80953);
    const double cnst3237 =
        (((C89337 - ((C87134 * C89277) * cnst6)) - C89361) + (zAB * C82205)) +
        C78985;
    const double C38690 = cnst3237 + (yAB * C81124);
    gy[65] += (1.5 * C28790) - (1.5 * C38690);
    const double cnst3241 = C86305 * be;
    const double C81367 =
        ((C89348 - ((cnst3241 + (C87483 * C89276)) * cnst6)) - C89362) +
        (zAB * C82430);
    gy[22] += (cnst2123 * (C81367 + (zAB * C81775))) -
              ((cnst2126 * C71140) + (cnst2126 * C69490));
    const double cnst3251 = C81367 + C79155;
    gz[19] += 3 * ((cnst3251 - C78975) + (yAB * C83902));
    const double C80263 =
        (cnst2292 - ((C85997 * C89277) * cnst6)) - (C94116 * C89295);
    const double C79108 = (C80635 + cnst1164) + (zAB * C80263);
    gx[35] += (cnst2123 * (C81349 + (yAB * C79108))) -
              ((cnst2126 * C38507) + (cnst2126 * C28607));
    const double C84588 = -(((C88798 * C89275) + C89409) * cnst6);
    const double C83402 = (C84588 + C80220) + (zAB * C84490);
    const double C83485 =
        (C82409 - (((C88841 * C89275) + C89413) * cnst6)) + (zAB * C84535);
    gz[33] += (cnst2123 * (C83485 + (yAB * C83402))) -
              ((cnst2126 * C37773) + (cnst2126 * C27873));
    const double cnst3278 = C79148 + C79145;
    gz[54] += 3 * ((cnst3278 - C78785) + (xAB * C83731));
    const double C32273 = C83220 + (yAB * C83221);
    const double C30623 =
        (C79392 + C81726) + (xAB * ((xAB * C84283) + cnst447));
    const double C20723 = C83019 + (xAB * (C84031 + (xAB * C84040)));
    const double C22373 = C83049 + (yAB * C83050);
    gz[74] += (((0.75 * C20723) - (0.75 * C22373)) - (0.75 * C30623)) +
              (0.75 * C32273);
    const double C82402 =
        (cnst2383 - ((C87366 * C89277) * cnst6)) - (C94116 * C89348);
    const double C81295 = (C80788 + cnst1210) + (zAB * C82402);
    gy[41] += (cnst2123 * (C81349 + (xAB * C81295))) -
              ((cnst2126 * C37040) + (cnst2126 * C27140));
    const double C84607 = -(((C88798 * C89276) + C89410) * cnst6);
    const double C83412 = (C84607 + C80240) + (zAB * C84508);
    const double C83467 =
        (C80230 - (((C88782 * C89276) + C89413) * cnst6)) + (zAB * C84499);
    gz[40] += (cnst2123 * (C83467 + (xAB * C83412))) -
              ((cnst2126 * C36673) + (cnst2126 * C26773));
    const double C81415 = (C82111 + C80465) + (yAB * C82608);
    const double C78755 = C80456 + (yAB * C79720);
    const double C82163 = -(((C85697 * C89275) + C95062) * cnst6);
    const double C78935 = C82163 + (yAB * C79971);
    const double cnst3324 = C78938 + C78935;
    gy[0] += 3 * ((cnst3324 - C78755) + (xAB * C81415));
    gx[6] += (cnst2123 * (C79264 + (zAB * C79265))) -
             ((cnst2126 * C50607) + (cnst2126 * C48957));
    const double C82384 = -(((cnst2911 + (C87366 * C89276)) + C89342) * cnst6);
    const double C81285 =
        (zAB * C82384) - (((cnst3183 + (C87440 * C89276)) + C89344) * cnst6);
    gy[40] += (cnst2123 * ((xAB * C81285) + cnst1108)) -
              ((cnst2126 * C36490) + (cnst2126 * C26590));
    const double C79078 = C82393 + (yAB * C80263);
    gx[32] += (cnst2123 * (cnst2449 + (xAB * C79078))) -
              ((cnst2126 * C35207) + (cnst2126 * C25307));
    const double C80243 = -(((C85997 * C89276) + C89340) * cnst6);
    const double C79098 = (zAB * C80243) - (cnst1089 - cnst1093);
    gx[40] += (cnst2123 * (cnst2460 + (xAB * C79098))) -
              ((cnst2126 * C36307) + (cnst2126 * C26407));
    const double C35940 = C81160 + (xAB * C81104);
    const double C26040 = (C79319 + cnst2660) + (xAB * C80933);
    gy[69] += (1.5 * C26040) - (1.5 * C35940);
    gx[41] += (cnst2123 * (cnst2489 + (xAB * C79108))) -
              ((cnst2126 * C36857) + (cnst2126 * C26957));
    const double C36123 = C83287 + (xAB * C83231);
    const double C26223 = (C79490 + cnst2673) + (xAB * C83060);
    gz[69] += (1.5 * C26223) - (1.5 * C36123);
    const double C79068 = cnst623 + (yAB * C80243);
    gx[31] += (cnst2123 * ((C78765 + C83767) + (xAB * C79068))) -
              ((cnst2126 * C34657) + (cnst2126 * C24757));
    const double C81074 = (C82167 + C79971) + (yAB * C82120);
    const double cnst3392 =
        (-(((C91255 * C89227) * cnst2) + ((C91984 * C94169) * cnst1))) * C94169;
    const double C89354 =
        ((C94358 - (((C86999 * C89227) * cnst2) + (cnst3392 * cnst1))) * p) *
        cnst6;
    const double C81133 =
        (((C89337 - ((C86999 * C89275) * cnst6)) - C89354) + C79961) +
        (yAB * C82111);
    const double C34290 = C81133 + (xAB * C81074);
    const double C80903 = cnst2751 + (yAB * C81875);
    const double C24390 = (C79292 + cnst2773) + (xAB * C80903);
    gy[60] += (1.5 * C24390) - (1.5 * C34290);
    const double C41623 =
        (((cnst1121 - ((C88507 * C89276) * cnst6)) - C89427) + (yAB * C84552)) +
        (yAB * C83382);
    const double C39973 =
        ((xAB * C84499) - (((C88111 * C89276) + C89384) * cnst6)) +
        (xAB * (C84499 + (xAB * C84508)));
    const double cnst3415 = 0.25 * cnst2123;
    const double cnst3416 = cnst3415 * C31723;
    const double cnst3417 = cnst3415 * C30073;
    const double cnst3418 = cnst3415 * C21823;
    const double cnst3419 = cnst3415 * C20173;
    gz[43] += ((((cnst3418 - cnst3419) - cnst3417) + cnst3416) +
               (cnst2126 * C39973)) -
              (cnst2126 * C41623);
    const double C81265 = cnst1060 + (yAB * C82402);
    gy[32] += (cnst2123 * (C81322 + (xAB * C81265))) -
              ((cnst2126 * C35390) + (cnst2126 * C25490));
    const double C81959 = cnst2234 + cnst3194;
    const double C81405 =
        (xAB * C81959) - (((C86586 * C89277) + (C89375 - C95057)) * cnst6);
    const double C50240 = C81405 + (xAB * (C81959 + (xAB * C82642)));
    const double cnst3438 = C81151 + C79310;
    const double C51890 = cnst3438 + (yAB * C81433);
    gy[14] += (1.5 * C50240) - (1.5 * C51890);
    const double C28057 = C78826 + (yAB * C78738);
    const double C37957 = (C79328 + cnst2858) + (yAB * C78918);
    gx[64] += (1.5 * C28057) - (1.5 * C37957);
    const double C82366 = -(((C87366 * C89275) + C89340) * cnst6);
    const double C81275 = (zAB * C82366) - (cnst975 - cnst992);
    gy[33] += (cnst2123 * (cnst2471 + (yAB * C81275))) -
              ((cnst2126 * C37590) + (cnst2126 * C27690));
    const double C28423 = (yAB * C83070) + C80942;
    const double C38323 = (C79667 + cnst2871) + (yAB * C83241);
    gz[64] += (1.5 * C28423) - (1.5 * C38323);
    gy[35] += (cnst2123 * (cnst2444 + (yAB * C81295))) -
              ((cnst2126 * C38690) + (cnst2126 * C28790));
    const double C81385 =
        (((3 * cnst2495) - ((C86586 * C89275) * cnst6)) - (C89303 * cnst6)) +
        (xAB * C81923);
    const double C49140 = C81385 + (xAB * (C81923 + (xAB * C82608)));
    const double cnst3473 = C81133 + C79292;
    const double C50790 = cnst3473 + (yAB * C81415);
    gy[12] += (1.5 * C49140) - (1.5 * C50790);
    const double cnst3479 = C83467 + C79499;
    gz[52] += (cnst2123 * (cnst3479 + (zAB * C83740))) -
              ((cnst2126 * C61423) + (cnst2126 * C59773));
    const double cnst3485 = C83485 + C79658;
    gz[21] += (cnst2123 * (cnst3485 + (zAB * C83893))) -
              ((cnst2126 * C70773) + (cnst2126 * C69123));
    const double C94369 = (C88798 - C94231) * cnst104;
    const double C89401 =
        (C94369 - (((C88841 * C89230) * cnst2) + ((C93198 * C94175) * cnst1))) *
        p;
    const double C89428 = C89401 * cnst6;
    const double C83494 =
        (((C89414 - ((C88841 * C89276) * cnst6)) - C89428) + C82427) +
        (zAB * C84552);
    const double cnst3501 = C83494 + C79667;
    gz[22] += (cnst2123 * (cnst3501 + (zAB * C83902))) -
              ((cnst2126 * C71323) + (cnst2126 * C69673));
    const double cnst3516 =
        (-(((C92924 * C89227) * cnst2) + ((C93659 * C94169) * cnst1))) * C94169;
    const double C89423 =
        ((C94369 - (((C88782 * C89227) * cnst2) + (cnst3516 * cnst1))) * p) *
        cnst6;
    const double C83458 =
        (((C89414 - ((C88782 * C89275) * cnst6)) - C89423) + C80210) +
        (zAB * C84481);
    const double cnst3522 = C83458 + C79490;
    gz[51] += (cnst2123 * (cnst3522 + (zAB * C83731))) -
              ((cnst2126 * C60873) + (cnst2126 * C59223));
    const double cnst3525 = C85697 * be;
    const double C78878 =
        (yAB * C79974) - (((cnst3525 + (C85638 * C89275)) + C89254) * cnst6);
    const double C34107 = cnst3324 + (xAB * C78878);
    const double C78698 = C79775 + (yAB * C79723);
    const double C85137 = (((C94239 - ((C85136 * C89227) * cnst2)) - C94240) -
                           (C94115 * C94172)) +
                          ((3 * (C85154 - cnst1712)) * cnst104);
    const double C79713 =
        ((3 * C89280) - (((C85150 * be) + (C85136 * C89275)) * cnst6)) -
        ((C85137 * p) * cnst6);
    const double cnst3553 = C85457 * be;
    const double cnst3567 = ((C94278 - ((C89468 * C89227) * cnst2)) - C94279) -
                            ((C90325 * C94169) * cnst1);
    const double C89484 = cnst3567 + ((3 * (C89451 - cnst1850)) * cnst104);
    const double C89232 =
        (-(((C85137 * C89230) * cnst2) + ((C89484 * C94175) * cnst1))) * p;
    const double C79882 =
        ((3 * cnst1990) - ((cnst3553 + (C85200 * C89275)) * cnst6)) -
        (C89232 * cnst6);
    const double C24207 = ((C79882 + (yAB * C79713)) + C78755) + (xAB * C78698);
    gx[60] += (1.5 * C24207) - (1.5 * C34107);
    const double C35757 = (xAB * C78908) + cnst2572;
    const double C89237 =
        (-(((C85137 * C89235) * cnst2) + ((C89484 * C94176) * cnst1))) * p;
    const double C79909 =
        ((3 * cnst2092) - ((cnst2238 + (C85245 * C89275)) * cnst6)) -
        (C89237 * cnst6);
    const double C25857 = ((C79909 + (zAB * C79713)) + C78785) + (xAB * C78728);
    gx[69] += (1.5 * C25857) - (1.5 * C35757);
    const double C28240 = (yAB * C80943) + cnst2518;
    const double C87060 = (((C94259 - ((C87015 * C89230) * cnst2)) - C94260) -
                           (C94120 * C94216)) +
                          (3 * cnst1871);
    const double C82186 =
        ((3 * C89324) - ((cnst3525 + (C87015 * C89276)) * cnst6)) -
        ((C87060 * p) * cnst6);
    const double cnst3623 = ((C94285 - ((C91255 * C89230) * cnst2)) - C94286) -
                            ((C91984 * C94175) * cnst1);
    const double C91523 = cnst3623 + (3 * cnst1886);
    const double C89330 =
        (-(((C87060 * C89235) * cnst2) + ((C91523 * C94176) * cnst1))) * p;
    const double C82339 =
        ((3 * cnst1882) - ((cnst2267 + (C87134 * C89276)) * cnst6)) -
        (C89330 * cnst6);
    const double C38140 = ((C82339 + (zAB * C82186)) + C78975) + (yAB * C81114);
    gy[64] += (1.5 * C28240) - (1.5 * C38140);
    const double C83080 = (zAB * C84040) + cnst2235;
    const double C28973 = cnst409 + (yAB * C83080);
    const double C83251 = (zAB * C84283) + cnst1060;
    const double C38873 = (C79676 + cnst2964) + (yAB * C83251);
    gz[65] += (1.5 * C28973) - (1.5 * C38873);
    const double C37223 = cnst458 + (xAB * C83251);
    const double C27323 = (C79508 + cnst3002) + (xAB * C83080);
    gz[71] += (1.5 * C27323) - (1.5 * C37223);
    const double C33373 = (zAB * C83241) + cnst3251;
    const double C23473 = cnst2460 + (zAB * C83070);
    gz[67] += ((((cnst2126 * C23473) - (cnst3418 + cnst3419)) + cnst3417) +
               cnst3416) -
              (cnst2126 * C33373);
    const double C81084 = (C82186 + C79991) + (yAB * C82138);
    const double C89329 =
        (-(((C87060 * C89227) * cnst2) + ((C91523 * C94169) * cnst1))) * p;
    const double C82285 =
        ((3 * cnst1926) - ((cnst3066 + (C86999 * C89276)) * cnst6)) -
        (C89329 * cnst6);
    const double C81142 = (C82285 + C79981) + (yAB * C82129);
    const double C34840 = C81142 + (xAB * C81084);
    const double cnst3668 = C79984 + C79991;
    const double C80913 = (yAB * C81894) + cnst3668;
    const double C24940 = (C79301 + cnst3045) + (xAB * C80913);
    gy[61] += (1.5 * C24940) - (1.5 * C34840);
    gy[39] += (cnst2123 * (cnst968 + (xAB * C81275))) -
              ((cnst2126 * C35940) + (cnst2126 * C26040));
    gz[39] += (cnst2123 * (C83458 + (xAB * C83402))) -
              ((cnst2126 * C36123) + (cnst2126 * C26223));
    const double C41073 =
        ((yAB * C84535) - (((C88507 * C89275) + C89398) * cnst6)) +
        (yAB * C83372);
    const double C39423 =
        (((cnst898 - ((C88111 * C89275) * cnst6)) - C89422) + (xAB * C84481)) +
        (xAB * (C84481 + (xAB * C84490)));
    const double cnst3694 = cnst3415 * C31173;
    const double cnst3695 = cnst3415 * C29523;
    const double cnst3696 = cnst3415 * C21273;
    const double cnst3697 = cnst3415 * C19623;
    gz[42] += ((((cnst3696 - cnst3697) - cnst3695) + cnst3694) +
               (cnst2126 * C39423)) -
              (cnst2126 * C41073);
    const double C81245 = cnst1407 + (yAB * C82366);
    const double C81304 = C79292 + C83701;
    gy[30] += (cnst2123 * (C81304 + (xAB * C81245))) -
              ((cnst2126 * C34290) + (cnst2126 * C24390));
    gy[8] += (cnst2123 * (C81462 + (zAB * C81463))) -
             ((cnst2126 * C51890) + (cnst2126 * C50240));
    gx[34] += (cnst2123 * (cnst1108 + (yAB * C79098))) -
              ((cnst2126 * C37957) + (cnst2126 * C28057));
    gz[34] += (cnst2123 * (C83494 + (yAB * C83412))) -
              ((cnst2126 * C38323) + (cnst2126 * C28423));
    gy[6] += (cnst2123 * (C81442 + (zAB * C81443))) -
             ((cnst2126 * C50790) + (cnst2126 * C49140));
    const double C79058 = (yAB * C80223) + cnst740;
    gx[30] += (cnst2123 * ((C78755 + C83758) + (xAB * C79058))) -
              ((cnst2126 * C34107) + (cnst2126 * C24207));
    gx[39] += (cnst2123 * (cnst3278 + (xAB * C79088))) -
              ((cnst2126 * C35757) + (cnst2126 * C25857));
    const double C81941 = cnst1324 + cnst3668;
    const double C91225 = ((C94278 - ((C91050 * C89230) * cnst2)) - C94279) -
                          ((C91882 * C94175) * cnst1);
    const double cnst3760 =
        (((C94166 * C85457) - ((C86586 * C89230) * cnst2)) - cnst681) -
        ((C91225 * C94175) * cnst1);
    const double C89353 = ((cnst3760 + C94357) * p) * cnst6;
    const double C81395 =
        ((C89321 - ((cnst3553 + (C86586 * C89276)) * cnst6)) - C89353) +
        (xAB * C81941);
    const double C49690 = C81395 + (xAB * (C81941 + (xAB * C82625)));
    const double cnst3763 = C81142 + C79301;
    const double C51340 = cnst3763 + (yAB * C81424);
    gy[13] += (1.5 * C49690) - (1.5 * C51340);
    const double C30440 =
        ((xAB * C82147) - (((C86662 * C89277) + C89314) * cnst6)) +
        (xAB * (C82147 + (xAB * C82156)));
    const double C20540 = C80892 + (xAB * (C81904 + (xAB * C81913)));
    const double C22190 = cnst2526 + (yAB * C80923);
    const double cnst3785 =
        ((C82201 - (((C87060 * C89277) + C89330) * cnst6)) + (yAB * C82205)) +
        C78955;
    const double C32090 = cnst3785 + (yAB * C81094);
    gy[74] += (((0.75 * C20540) - (0.75 * C22190)) - (0.75 * C30440)) +
              (0.75 * C32090);
    gy[34] += (cnst2123 * (cnst3251 + (yAB * C81285))) -
              ((cnst2126 * C38140) + (cnst2126 * C28240));
    const double cnst3809 = ((C94291 - ((C92924 * C89235) * cnst2)) - C94292) -
                            ((C93659 * C94176) * cnst1);
    const double C93325 = cnst3809 + (3 * C94371);
    const double C88856 = (((C94267 - ((C88798 * C89235) * cnst2)) - C94268) -
                           (C94122 * C94231)) +
                          (3 * C94368);
    const double C89411 =
        (-(((C88856 * C89227) * cnst2) + ((C93325 * C94169) * cnst1))) * p;
    const double C84688 =
        ((3 * cnst2884) - ((cnst3146 + (C88782 * C89277)) * cnst6)) -
        (C89411 * cnst6);
    const double C83476 = (C84688 + C80250) + (zAB * C84517);
    const double cnst3824 = C83476 + C79508;
    gz[53] += (cnst2123 * (cnst3824 + (zAB * C83749))) -
              ((cnst2126 * C61973) + (cnst2126 * C60323));
    const double C89412 =
        (-(((C88856 * C89230) * cnst2) + ((C93325 * C94175) * cnst1))) * p;
    const double C84715 =
        ((3 * cnst2699) - ((cnst3241 + (C88841 * C89277)) * cnst6)) -
        (C89412 * cnst6);
    const double C83503 = (C84715 + C82445) + (zAB * C84569);
    const double cnst3843 = C83503 + C79676;
    gz[23] += (cnst2123 * (cnst3843 + (zAB * C83911))) -
              ((cnst2126 * C71873) + (cnst2126 * C70223));
    const double C84626 =
        ((3 * C89405) - ((cnst3183 + (C88798 * C89277)) * cnst6)) -
        ((C88856 * p) * cnst6);
    const double C83422 = (C84626 + C80260) + (zAB * C84526);
    gz[35] += (cnst2123 * (C83503 + (yAB * C83422))) -
              ((cnst2126 * C38873) + (cnst2126 * C28973));
    gz[41] += (cnst2123 * (C83476 + (xAB * C83422))) -
              ((cnst2126 * C37223) + (cnst2126 * C27323));
    const double C83391 =
        ((cnst1524 - ((cnst2861 + (C88507 * C89277)) * cnst6)) - C89428) +
        (yAB * C84569);
    const double C42173 = C83391 + (yAB * C83392);
    const double C83361 =
        ((cnst1723 - ((cnst2663 + (C88111 * C89277)) * cnst6)) - C89423) +
        (xAB * C84517);
    const double C40523 = C83361 + (xAB * (C84517 + (xAB * C84526)));
    const double cnst3879 = cnst3415 * C32273;
    const double cnst3880 = cnst3415 * C30623;
    const double cnst3881 = cnst3415 * C20723;
    const double cnst3882 = cnst3415 * C22373;
    gz[44] += ((((cnst3882 - cnst3881) - cnst3880) + cnst3879) +
               (cnst2126 * C40523)) -
              (cnst2126 * C42173);
    const double C33923 = (zAB * C83251) + cnst2444;
    const double C24023 = (zAB * C83080) + cnst2489;
    gz[68] += ((((cnst2126 * C24023) - (cnst3882 + cnst3881)) + cnst3880) +
               cnst3879) -
              (cnst2126 * C33923);
    const double C81255 = (yAB * C82384) + cnst1533;
    gy[31] += (cnst2123 * (C79067 + (xAB * C81255))) -
              ((cnst2126 * C34840) + (cnst2126 * C24940));
    const double cnst3907 =
        ((C82163 - (((C87060 * C89275) + C89329) * cnst6)) + (yAB * C82167)) +
        C78935;
    const double C30990 = cnst3907 + (yAB * C81074);
    const double C29340 =
        (((cnst1868 - ((C86662 * C89275) * cnst6)) - C89353) + (xAB * C82111)) +
        (xAB * (C82111 + (xAB * C82120)));
    const double C19440 = C80872 + (xAB * (C81866 + (xAB * C81875)));
    const double C21090 = (yAB * C80903) + cnst3324;
    gy[72] += (((0.75 * C19440) - (0.75 * C21090)) - (0.75 * C29340)) +
              (0.75 * C30990);
    gy[7] += (cnst2123 * (C81452 + (zAB * C81453))) -
             ((cnst2126 * C51340) + (cnst2126 * C49690));
    const double C33740 = C81123 + (zAB * C81124);
    const double cnst3930 = cnst3415 * C30440;
    const double C23840 = cnst409 + (zAB * C80953);
    const double cnst3933 = cnst3415 * C20540;
    const double cnst3934 = cnst3415 * C22190;
    const double cnst3938 = cnst3415 * C32090;
    gy[68] += ((((cnst2126 * C23840) - (cnst3934 + cnst3933)) + cnst3930) +
               cnst3938) -
              (cnst2126 * C33740);
    const double C32823 = cnst2471 + (zAB * C83231);
    const double C22923 = (zAB * C83060) + cnst3278;
    gz[66] += ((((cnst2126 * C22923) - (cnst3696 + cnst3697)) + cnst3695) +
               cnst3694) -
              (cnst2126 * C32823);
    const double C31357 = (C79301 + cnst3763) + (yAB * C78888);
    const double C79730 = -(((C85150 * C89276) + C95053) * cnst6);
    const double C78673 = C79730 + (xAB * C79741);
    const double C29707 =
        (C78673 + C81395) + (xAB * (cnst3668 + (xAB * C79994)));
    const double C21457 = C78707 + (yAB * C78708);
    const double cnst3968 =
        ((C79730 - (((C85137 * C89276) + C89232) * cnst6)) + (xAB * C79734)) +
        C78673;
    const double C19807 =
        cnst3968 + (xAB * ((C79734 + C79741) + (xAB * C79744)));
    gx[73] += (((0.75 * C19807) - (0.75 * C21457)) - (0.75 * C29707)) +
              (0.75 * C31357);
    const double C31907 = (C79310 + cnst3438) + (yAB * C78898);
    const double C79751 = -(((C85150 * C89277) + C95057) * cnst6);
    const double C78684 = C79751 + (xAB * C79762);
    const double C30257 =
        (C78684 + C81405) + (xAB * (cnst3194 + (xAB * C80014)));
    const double C22007 = C78717 + (yAB * C78718);
    const double cnst3992 =
        ((C79751 - (((C85137 * C89277) + C89237) * cnst6)) + (xAB * C79755)) +
        C78684;
    const double C20357 =
        cnst3992 + (xAB * ((C79755 + C79762) + (xAB * C79765)));
    gx[74] += (((0.75 * C20357) - (0.75 * C22007)) - (0.75 * C30257)) +
              (0.75 * C31907);
    const double C41990 = (C78955 + C83883) + (yAB * C81265);
    const double C40340 = C81234 + (xAB * (C82393 + (xAB * C82402)));
    gy[44] += ((((cnst3934 - cnst3933) - cnst3930) + cnst3938) +
               (cnst2126 * C40340)) -
              (cnst2126 * C41990);
    const double C81053 =
        ((cnst1640 - ((cnst2758 + (C86662 * C89276)) * cnst6)) - C89354) +
        (xAB * C82129);
    const double C29890 = C81053 + (xAB * (C82129 + (xAB * C82138)));
    const double C19990 = C80882 + (xAB * (C81885 + (xAB * C81894)));
    const double C21640 = (yAB * C80913) + cnst2563;
    const double cnst4035 = ((C94261 - ((C87060 * C89230) * cnst2)) - C94262) -
                            ((C91523 * C94175) * cnst1);
    const double C82185 =
        ((4 * C89337) - ((cnst2502 + (C87060 * C89276)) * cnst6)) -
        (((cnst4035 + (4 * C94358)) * p) * cnst6);
    const double C31540 =
        (((C82185 + C82182) + (yAB * C82186)) + C78945) + (yAB * C81084);
    gy[73] += (((0.75 * C19990) - (0.75 * C21640)) - (0.75 * C29890)) +
              (0.75 * C31540);
    const double cnst4047 =
        ((C84603 - (((C88856 * C89276) + C89412) * cnst6)) + (zAB * C84607)) +
        C79155;
    const double cnst4058 =
        (((0.25 * C20173) + (0.25 * C21823)) - (0.5 * C23473)) +
        (0.25 * C30073);
    const double cnst4062 =
        (((cnst4058 + (0.25 * C31723)) - (0.5 * C33373)) - (0.5 * C39973)) -
        (0.5 * C41623);
    gz[37] += cnst4062 + (cnst4047 + (zAB * C83412));
    const double C40890 = (C78935 + C83863) + (yAB * C81245);
    const double C39240 = C81214 + (xAB * (cnst740 + (xAB * C82366)));
    const double cnst4069 = cnst3415 * C30990;
    const double cnst4070 = cnst3415 * C29340;
    const double cnst4071 = cnst3415 * C19440;
    const double cnst4072 = cnst3415 * C21090;
    gy[42] += ((((cnst4072 - cnst4071) - cnst4070) + cnst4069) +
               (cnst2126 * C39240)) -
              (cnst2126 * C40890);
    const double C32640 = C81103 + (zAB * C81104);
    const double C22740 = C83143 + (zAB * C80933);
    gy[66] += ((((cnst2126 * C22740) - (cnst4072 + cnst4071)) + cnst4070) +
               cnst4069) -
              (cnst2126 * C32640);
    const double C33190 = C81113 + (zAB * C81114);
    const double cnst4087 = cnst3415 * C29890;
    const double C23290 = C80942 + (zAB * C80943);
    const double cnst4090 = cnst3415 * C19990;
    const double cnst4091 = cnst3415 * C21640;
    const double cnst4095 = cnst3415 * C31540;
    gy[67] += ((((cnst2126 * C23290) - (cnst4091 + cnst4090)) + cnst4087) +
               cnst4095) -
              (cnst2126 * C33190);
    const double cnst4112 = ((C94269 - ((C88856 * C89235) * cnst2)) - C94270) -
                            ((C93325 * C94176) * cnst1);
    const double C84625 =
        ((4 * C89414) - (((C86128 * be) + (C88856 * C89277)) * cnst6)) -
        (((cnst4112 + (4 * C94369)) * p) * cnst6);
    const double cnst4127 =
        (((0.25 * C20723) + (0.25 * C22373)) - (0.5 * C24023)) +
        (0.25 * C30623);
    const double cnst4131 =
        (((cnst4127 + (0.25 * C32273)) - (0.5 * C33923)) - (0.5 * C40523)) -
        (0.5 * C42173);
    gz[38] += cnst4131 + ((((C84625 + C84622) + (zAB * C84626)) + C79165) +
                          (zAB * C83422));
    const double C41257 = C79067 + (yAB * C79068);
    const double C39607 =
        (C78673 + C83681) + (xAB * (cnst1328 + (xAB * C80243)));
    const double cnst4138 = cnst3415 * C31357;
    const double cnst4139 = cnst3415 * C29707;
    const double cnst4140 = cnst3415 * C21457;
    const double cnst4141 = cnst3415 * C19807;
    gx[43] += ((((cnst4140 - cnst4141) - cnst4139) + cnst4138) +
               (cnst2126 * C39607)) -
              (cnst2126 * C41257);
    const double C33007 = C83296 + (zAB * C78918);
    const double C23107 = C78737 + (zAB * C78738);
    gx[67] += ((((cnst2126 * C23107) - (cnst4140 + cnst4141)) + cnst4139) +
               cnst4138) -
              (cnst2126 * C33007);
    const double C41807 = C81322 + (yAB * C79078);
    const double C40157 =
        (C78684 + C83691) + (xAB * (cnst2235 + (xAB * C80263)));
    const double cnst4160 = cnst3415 * C31907;
    const double cnst4161 = cnst3415 * C30257;
    const double cnst4162 = cnst3415 * C22007;
    const double cnst4163 = cnst3415 * C20357;
    gx[44] += ((((cnst4162 - cnst4163) - cnst4161) + cnst4160) +
               (cnst2126 * C40157)) -
              (cnst2126 * C41807);
    const double C33557 = cnst458 + (zAB * C78928);
    const double C23657 = C78747 + (zAB * C78748);
    gx[68] += ((((cnst2126 * C23657) - (cnst4162 + cnst4163)) + cnst4161) +
               cnst4160) -
              (cnst2126 * C33557);
    const double C30807 = (C79292 + cnst3473) + (yAB * C78878);
    const double C79709 =
        ((3 * C95085) - ((C85150 * C89275) * cnst6)) - ((C85132 * p) * cnst6);
    const double C78662 = C79709 + (xAB * C79720);
    const double C29157 =
        (C78662 + C81385) + (xAB * ((xAB * C79974) + cnst2751));
    const double C20907 = C78697 + (yAB * C78698);
    const double cnst4207 = ((C94241 - ((C85137 * C89227) * cnst2)) - C94242) -
                            ((C89484 * C94169) * cnst1);
    const double C79712 =
        ((4 * C89285) - ((cnst2581 + (C85137 * C89275)) * cnst6)) -
        (((cnst4207 + (4 * C94336)) * p) * cnst6);
    const double C19258 = (((C79712 + C79709) + (xAB * C79713)) + C78662) +
                          (xAB * ((C79713 + C79720) + (xAB * C79723)));
    gx[72] += (((0.75 * C19258) - (0.75 * C20907)) - (0.75 * C29157)) +
              (0.75 * C30807);
    const double cnst4225 =
        (((0.25 * C20540) + (0.25 * C22190)) - (0.5 * C23840)) +
        (0.25 * C30440);
    const double cnst4230 =
        (((cnst4225 + (0.25 * C32090)) - (0.5 * C33740)) - (0.5 * C40340)) -
        (0.5 * C41990);
    gy[38] += cnst4230 + ((C79676 + cnst3843) + (zAB * C81295));
    const double C41440 = (C78945 + C83873) + (yAB * C81255);
    const double C39790 =
        (C79213 + C83843) + (xAB * ((xAB * C82384) + cnst623));
    gy[43] += ((((cnst4091 - cnst4090) - cnst4087) + cnst4095) +
               (cnst2126 * C39790)) -
              (cnst2126 * C41440);
    const double cnst4247 =
        ((C84584 - (((C88856 * C89275) + C89411) * cnst6)) + (zAB * C84588)) +
        C79145;
    const double cnst4258 =
        (((0.25 * C19623) + (0.25 * C21273)) - (0.5 * C22923)) +
        (0.25 * C29523);
    const double cnst4262 =
        (((cnst4258 + (0.25 * C31173)) - (0.5 * C32823)) - (0.5 * C39423)) -
        (0.5 * C41073);
    gz[36] += cnst4262 + (cnst4247 + (zAB * C83402));
    const double cnst4274 =
        (((0.25 * C19440) + (0.25 * C21090)) - (0.5 * C22740)) +
        (0.25 * C29340);
    const double cnst4278 =
        (((cnst4274 + (0.25 * C30990)) - (0.5 * C32640)) - (0.5 * C39240)) -
        (0.5 * C40890);
    gy[36] += cnst4278 + ((C79658 + cnst3485) + (zAB * C81275));
    const double C40707 = (yAB * C79058) + C81304;
    const double C39057 =
        (C78662 + C83671) + (xAB * ((xAB * C80223) + cnst1732));
    const double cnst4285 = cnst3415 * C30807;
    const double cnst4286 = cnst3415 * C29157;
    const double cnst4287 = cnst3415 * C20907;
    const double cnst4288 = cnst3415 * C19258;
    gx[42] += ((((cnst4287 - cnst4288) - cnst4286) + cnst4285) +
               (cnst2126 * C39057)) -
              (cnst2126 * C40707);
    const double C32457 = (zAB * C78908) + C83287;
    const double C22557 = C78727 + (zAB * C78728);
    gx[66] += ((((cnst2126 * C22557) - (cnst4287 + cnst4288)) + cnst4286) +
               cnst4285) -
              (cnst2126 * C32457);
    const double cnst4311 =
        (((0.25 * C19990) + (0.25 * C21640)) - (0.5 * C23290)) +
        (0.25 * C29890);
    const double cnst4316 =
        (((cnst4311 + (0.25 * C31540)) - (0.5 * C33190)) - (0.5 * C39790)) -
        (0.5 * C41440);
    gy[37] += cnst4316 + ((C79667 + cnst3501) + (zAB * C81285));
    const double cnst4328 =
        (((0.25 * C19807) + (0.25 * C21457)) - (0.5 * C23107)) +
        (0.25 * C29707);
    const double cnst4332 =
        (((cnst4328 + (0.25 * C31357)) - (0.5 * C33007)) - (0.5 * C39607)) -
        (0.5 * C41257);
    gx[37] += cnst4332 + ((C79499 + cnst3479) + (zAB * C79098));
    const double cnst4344 =
        (((0.25 * C20357) + (0.25 * C22007)) - (0.5 * C23657)) +
        (0.25 * C30257);
    const double cnst4348 =
        (((cnst4344 + (0.25 * C31907)) - (0.5 * C33557)) - (0.5 * C40157)) -
        (0.5 * C41807);
    gx[38] += cnst4348 + ((C79508 + cnst3824) + (zAB * C79108));
    const double cnst4360 =
        (((0.25 * C19258) + (0.25 * C20907)) - (0.5 * C22557)) +
        (0.25 * C29157);
    const double cnst4364 =
        (((cnst4360 + (0.25 * C30807)) - (0.5 * C32457)) - (0.5 * C39057)) -
        (0.5 * C40707);
    gx[36] += cnst4364 + ((C79490 + cnst3522) + (zAB * C79088));
}
