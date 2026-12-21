/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1100_3(const double ae,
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
    const double yAB = yA - yB;
    const double p = ae + be;
    const double cnst0 = 1 / p;
    const double xAB = xA - xB;
    const double C891 = be * xAB;
    const double q = ce + de;
    const double C340 = p * q;
    const double C341 = p + q;
    const double cnst1 = 1 / (C340 * (std::sqrt(C341)));
    const double C904 = std::pow(Pi, 2.5);
    const double C920 = 4 * C904;
    const double cnst2 = 1 / q;
    const double yCD = yC - yD;
    const double C903 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C903 * cnst2) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double cnst15 =
        -(((ae * be) * cnst0) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst15);
    const double C930 = kcd * (kab * C903);
    const double C935 = (bs[0]) * C930;
    const double cnst18 = 1 / (q * C341);
    const double C896 =
        (((ae * yA) + (be * yB)) * cnst0) - (((ce * yC) + (de * yD)) * cnst2);
    const double C899 = bs[1];
    const double C889 = C340 * ce;
    const double C929 = kcd * (kab * C889);
    const double C934 = C899 * C929;
    const double C533 =
        ((((C896 * C934) * cnst18) - ((yCD * C935) * cnst2)) * C920) * cnst1;
    const double C892 =
        (((ae * xA) + (be * xB)) * cnst0) - (((ce * xC) + (de * xD)) * cnst2);
    const double cnst37 = 1 / (C341 * p);
    const double C937 = C899 * C930;
    const double C906 = bs[2];
    const double C936 = C906 * C929;
    const double C534 =
        ((((C896 * C936) * cnst18) - ((yCD * C937) * cnst2)) * C920) * cnst1;
    const double C922 = (C534 * C340) * cnst37;
    const double C180 = -(((C533 * C891) * cnst0) + (C892 * C922));
    const double C910 = C892 * C340;
    const double C915 = C896 * C340;
    const double C939 = C906 * C930;
    const double C938 = (bs[3]) * C929;
    const double C669 =
        ((((C896 * C938) * cnst18) - ((yCD * C939) * cnst2)) * C920) * cnst1;
    const double cnst55 = 1 / (C341 * C340);
    const double cnst56 = 2 * ((C904 * kab) * kcd);
    const double C467 = (cnst56 * C906) * cnst1;
    const double C928 = (C467 * C889) * cnst55;
    const double C895 = be * yAB;
    const double C562 =
        (C928 - ((C534 * C895) * cnst0)) - ((C669 * C915) * cnst37);
    const double C358 = (cnst56 * C899) * cnst1;
    const double C925 = (C358 * C889) * cnst55;
    const double C204 = (C925 - ((C533 * C895) * cnst0)) - (C896 * C922);
    const double C188 = -(((C204 * C891) * cnst0) + ((C562 * C910) * cnst37));
    gy[1] += C188 + (yAB * C180);
    gy[3] += C188 + (xAB * C204);
    const double C898 =
        (((ae * zA) + (be * zB)) * cnst0) - (((ce * zC) + (de * zD)) * cnst2);
    const double C717 =
        ((((C898 * C934) * cnst18) - ((zCD * C935) * cnst2)) * C920) * cnst1;
    const double C718 =
        ((((C898 * C936) * cnst18) - ((zCD * C937) * cnst2)) * C920) * cnst1;
    const double C923 = (C718 * C340) * cnst37;
    const double C249 = -(((C717 * C891) * cnst0) + (C892 * C923));
    const double C916 = C898 * C340;
    const double C853 =
        ((((C898 * C938) * cnst18) - ((zCD * C939) * cnst2)) * C920) * cnst1;
    const double C897 = be * zAB;
    const double C760 =
        (C928 - ((C718 * C897) * cnst0)) - ((C853 * C916) * cnst37);
    const double C296 = (C925 - ((C717 * C897) * cnst0)) - (C898 * C923);
    const double C265 = -(((C296 * C891) * cnst0) + ((C760 * C910) * cnst37));
    gz[2] += C265 + (zAB * C249);
    gz[6] += C265 + (xAB * C296);
    const double C273 = -(((C717 * C895) * cnst0) + (C896 * C923));
    const double C288 = -(((C296 * C895) * cnst0) + ((C760 * C915) * cnst37));
    gz[5] += C288 + (zAB * C273);
    gz[7] += C288 + (yAB * C296);
    const double C347 =
        ((((C892 * C936) * cnst18) - ((xCD * C937) * cnst2)) * C920) * cnst1;
    const double C911 = (C347 * C340) * cnst37;
    const double C346 =
        ((((C892 * C934) * cnst18) - ((xCD * C935) * cnst2)) * C920) * cnst1;
    const double C111 = (C925 - ((C346 * C891) * cnst0)) - (C892 * C911);
    const double C471 =
        ((((C892 * C938) * cnst18) - ((xCD * C939) * cnst2)) * C920) * cnst1;
    const double C391 = -(((C347 * C897) * cnst0) + ((C471 * C916) * cnst37));
    const double cnst157 = C358 * be;
    const double cnst160 = 1 / C341;
    const double C914 =
        (-(((cnst157 * zAB) * cnst0) + (((C467 * C898) * q) * cnst160))) * C889;
    const double C927 = C914 * cnst55;
    const double C158 = -(((C346 * C897) * cnst0) + (C898 * C911));
    const double C127 =
        (C927 - ((C158 * C891) * cnst0)) - ((C391 * C910) * cnst37);
    gx[2] += C127 + (zAB * C111);
    gx[6] += C127 + (xAB * C158);
    const double C135 = -(((C346 * C895) * cnst0) + (C896 * C911));
    const double C150 = -(((C158 * C895) * cnst0) + ((C391 * C915) * cnst37));
    gx[5] += C150 + (zAB * C135);
    gx[7] += C150 + (yAB * C158);
    const double cnst185 = 1 / (2 * p);
    const double C933 = (C346 - C911) * cnst185;
    gx[8] += (C933 - (((C158 * C897) * cnst0) + ((C391 * C916) * cnst37))) +
             (zAB * C158);
    const double C376 = -(((C347 * C895) * cnst0) + ((C471 * C915) * cnst37));
    const double C913 =
        (-(((cnst157 * yAB) * cnst0) + (((C467 * C896) * q) * cnst160))) * C889;
    const double C926 = C913 * cnst55;
    const double C119 =
        (C926 - ((C135 * C891) * cnst0)) - ((C376 * C910) * cnst37);
    gx[1] += C119 + (yAB * C111);
    gx[3] += C119 + (xAB * C135);
    gx[4] += (C933 - (((C135 * C895) * cnst0) + ((C376 * C915) * cnst37))) +
             (yAB * C135);
    const double C576 = -(((C534 * C897) * cnst0) + ((C669 * C916) * cnst37));
    const double C227 = -(((C533 * C897) * cnst0) + (C898 * C922));
    const double C196 = -(((C227 * C891) * cnst0) + ((C576 * C910) * cnst37));
    gy[2] += C196 + (zAB * C180);
    gy[6] += C196 + (xAB * C227);
    const double C219 =
        (C927 - ((C227 * C895) * cnst0)) - ((C576 * C915) * cnst37);
    gy[5] += C219 + (zAB * C204);
    gy[7] += C219 + (yAB * C227);
    const double C940 = (C533 - C922) * cnst185;
    gy[8] += (C940 - (((C227 * C897) * cnst0) + ((C576 * C916) * cnst37))) +
             (zAB * C227);
    const double cnst251 =
        ((-(((C534 * C891) * cnst0) + ((C669 * C910) * cnst37))) * C910) *
        cnst37;
    gy[0] += (C940 - (((C180 * C891) * cnst0) + cnst251)) + (xAB * C180);
    const double C746 = -(((C718 * C895) * cnst0) + ((C853 * C915) * cnst37));
    const double C257 = -(((C273 * C891) * cnst0) + ((C746 * C910) * cnst37));
    gz[1] += C257 + (yAB * C249);
    gz[3] += C257 + (xAB * C273);
    const double C941 = (C717 - C923) * cnst185;
    gz[4] += (C941 - (((C273 * C895) * cnst0) + ((C746 * C915) * cnst37))) +
             (yAB * C273);
    const double cnst280 =
        ((-(((C718 * C891) * cnst0) + ((C853 * C910) * cnst37))) * C910) *
        cnst37;
    gz[0] += (C941 - (((C249 * C891) * cnst0) + cnst280)) + (xAB * C249);
    const double cnst291 =
        (((C928 - ((C347 * C891) * cnst0)) - ((C471 * C910) * cnst37)) * C910) *
        cnst37;
    const double cnst298 =
        (-(((cnst157 * xAB) * cnst0) + (((C467 * C892) * q) * cnst160))) * C889;
    gx[0] +=
        ((((cnst298 * cnst55) - ((C111 * C891) * cnst0)) - cnst291) + C933) +
        (xAB * C111);
    gy[4] +=
        (((C926 - ((C204 * C895) * cnst0)) - ((C562 * C915) * cnst37)) + C940) +
        (yAB * C204);
    gz[8] +=
        (((C927 - ((C296 * C897) * cnst0)) - ((C760 * C916) * cnst37)) + C941) +
        (zAB * C296);
}
