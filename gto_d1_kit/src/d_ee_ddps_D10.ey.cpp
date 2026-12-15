/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void two_electrons_gradient_ddps_D(const unsigned Al,
                                   const unsigned Bl,
                                   const unsigned Cl,
                                   const unsigned Dl,
                                   const double ae,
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
    if (Bl == 1 && Dl == 0) {
        // (dp|ds): the generated kernel for the derivative with respect to
        // D, eri_gradient_2120_4, is wrong (vee_test's dpds_D and the other
        // cases that reduce to it were disabled for that reason).  The
        // integrals depend only on the differences of the centres, so the
        // derivative with respect to D is minus the sum of the derivatives
        // with respect to A, B and C, whose kernels are right.
        double tx[5 * 3 * 5 * 1] = {0};
        double ty[5 * 3 * 5 * 1] = {0};
        double tz[5 * 3 * 5 * 1] = {0};

        eri_gradient_2120_1(ae, xA, yA, zA, be, xB, yB, zB,
                            ce, xC, yC, zC, de, xD, yD, zD, bs, tx, ty, tz);
        eri_gradient_2120_2(ae, xA, yA, zA, be, xB, yB, zB,
                            ce, xC, yC, zC, de, xD, yD, zD, bs, tx, ty, tz);
        eri_gradient_2120_3(ae, xA, yA, zA, be, xB, yB, zB,
                            ce, xC, yC, zC, de, xD, yD, zD, bs, tx, ty, tz);

        for (int i = 0; i < 5 * 3 * 5 * 1; ++i) {
            gx[i] -= tx[i];
            gy[i] -= ty[i];
            gz[i] -= tz[i];
        }
        return;
    }

    double ax[5 * 5 * 3 * 1] = {0};
    double ay[5 * 5 * 3 * 1] = {0};
    double az[5 * 5 * 3 * 1] = {0};

    if (Bl == 1 && Cl == 0) {
        two_electrons_gradient_ddps_C(Al,
                                      Bl,
                                      Dl,
                                      Cl,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((i * 3 + j) * 1 + l) * 5 + k;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 1 && Dl == 0) {
        two_electrons_gradient_ddps_D(Bl,
                                      Al,
                                      Cl,
                                      Dl,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((j * 5 + i) * 5 + k) * 1 + l;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 1 && Cl == 0) {
        two_electrons_gradient_ddps_C(Bl,
                                      Al,
                                      Dl,
                                      Cl,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((j * 5 + i) * 1 + l) * 5 + k;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Bl == 0 && Dl == 1) {
        two_electrons_gradient_ddps_B(Cl,
                                      Dl,
                                      Al,
                                      Bl,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((k * 1 + l) * 5 + i) * 3 + j;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Bl == 0 && Cl == 1) {
        two_electrons_gradient_ddps_A(Dl,
                                      Cl,
                                      Al,
                                      Bl,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((k * 1 + l) * 3 + j) * 5 + i;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 0 && Dl == 1) {
        two_electrons_gradient_ddps_B(Cl,
                                      Dl,
                                      Bl,
                                      Al,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((l * 5 + k) * 5 + i) * 3 + j;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 0 && Cl == 1) {
        two_electrons_gradient_ddps_A(Dl,
                                      Cl,
                                      Bl,
                                      Al,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 5; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 3 + j) * 5 + k) * 1 + l;
                        const int q = ((l * 5 + k) * 3 + j) * 5 + i;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Cl == 1 && Dl == 0) {
        eri_gradient_2210_4(ae,
                            xA,
                            yA,
                            zA,
                            be,
                            xB,
                            yB,
                            zB,
                            ce,
                            xC,
                            yC,
                            zC,
                            de,
                            xD,
                            yD,
                            zD,
                            bs,
                            gx,
                            gy,
                            gz);
        return;
    }

    if (Cl == 0 && Dl == 1) {
        two_electrons_gradient_ddps_C(Al,
                                      Bl,
                                      Dl,
                                      Cl,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                for (int k = 0; k < 3; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 5 + j) * 3 + k) * 1 + l;
                        const int q = ((i * 5 + j) * 1 + l) * 3 + k;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 1 && Bl == 0) {
        two_electrons_gradient_ddps_A(Dl,
                                      Cl,
                                      Al,
                                      Bl,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                for (int k = 0; k < 3; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 5 + j) * 3 + k) * 1 + l;
                        const int q = ((k * 1 + l) * 5 + j) * 5 + i;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }

    if (Al == 0 && Bl == 1) {
        two_electrons_gradient_ddps_A(Dl,
                                      Cl,
                                      Bl,
                                      Al,
                                      de,
                                      xD,
                                      yD,
                                      zD,
                                      ce,
                                      xC,
                                      yC,
                                      zC,
                                      be,
                                      xB,
                                      yB,
                                      zB,
                                      ae,
                                      xA,
                                      yA,
                                      zA,
                                      bs,
                                      ax,
                                      ay,
                                      az);

        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                for (int k = 0; k < 3; ++k)
                    for (int l = 0; l < 1; ++l) {
                        const int p = ((i * 5 + j) * 3 + k) * 1 + l;
                        const int q = ((l * 3 + k) * 5 + j) * 5 + i;
                        gx[q] += ax[p];
                        gy[q] += ay[p];
                        gz[q] += az[p];
                    }
        return;
    }
}
