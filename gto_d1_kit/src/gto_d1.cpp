/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include "gto_d1_kit/gto_d1_kit.hpp"
#include "gto_d1_kit/eri_gradient.hpp"
#include "one_electron_general.hpp"

#include <vector>

namespace {
    typedef void (*OG)(double,
                       double,
                       double,
                       double,
                       double,
                       double,
                       double* const,
                       double* const,
                       double* const,
                       std::size_t,
                       std::size_t,
                       std::size_t);

    OG ogs[4][4] = {{overlap_gradient_00,
                     overlap_gradient_01,
                     overlap_gradient_02,
                     overlap_gradient_03},
                    {overlap_gradient_10,
                     overlap_gradient_11,
                     overlap_gradient_12,
                     overlap_gradient_13},
                    {overlap_gradient_20,
                     overlap_gradient_21,
                     overlap_gradient_22,
                     overlap_gradient_23},
                    {overlap_gradient_30,
                     overlap_gradient_31,
                     overlap_gradient_32,
                     overlap_gradient_33}};

    typedef void (*VNEG)(double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         double,
                         const double*,
                         double* const,
                         double* const,
                         double* const,
                         std::size_t,
                         std::size_t,
                         std::size_t);
    VNEG vnegs[3][3][3] = {
        {{vne_gradient_00_1, vne_gradient_01_1, vne_gradient_02_1},
         {vne_gradient_10_1, vne_gradient_11_1, vne_gradient_12_1},
         {vne_gradient_20_1, vne_gradient_21_1, vne_gradient_22_1}},
        {{vne_gradient_00_2, vne_gradient_01_2, vne_gradient_02_2},
         {vne_gradient_10_2, vne_gradient_11_2, vne_gradient_12_2},
         {vne_gradient_20_2, vne_gradient_21_2, vne_gradient_22_2}},
        {{vne_gradient_00_3, vne_gradient_01_3, vne_gradient_02_3},
         {vne_gradient_10_3, vne_gradient_11_3, vne_gradient_12_3},
         {vne_gradient_20_3, vne_gradient_21_3, vne_gradient_22_3}}};

    typedef void (*KG)(double,
                       double,
                       double,
                       double,
                       double,
                       double,
                       double* const,
                       double* const,
                       double* const,
                       std::size_t,
                       std::size_t,
                       std::size_t);

    KG kgs[4][4] = {{kinetic_gradient_00,
                     kinetic_gradient_01,
                     kinetic_gradient_02,
                     kinetic_gradient_03},
                    {kinetic_gradient_10,
                     kinetic_gradient_11,
                     kinetic_gradient_12,
                     kinetic_gradient_13},
                    {kinetic_gradient_20,
                     kinetic_gradient_21,
                     kinetic_gradient_22,
                     kinetic_gradient_23},
                    {kinetic_gradient_30,
                     kinetic_gradient_31,
                     kinetic_gradient_32,
                     kinetic_gradient_33}};
}

void gto_overlap_gradient(const unsigned Al,
                          const unsigned Bl,
                          double ae,
                          double be,
                          double cc,
                          double xAB,
                          double yAB,
                          double zAB,
                          double* const gx,
                          double* const gy,
                          double* const gz,
                          std::size_t matrix_size,
                          std::size_t Ai,
                          std::size_t Bi)
{
    if (Al > 3 || Bl > 3) {
        niedoida::gto_d1::general_overlap_gradient(
            Al, Bl, ae, be, cc, xAB, yAB, zAB, gx, gy, gz, matrix_size, Ai, Bi);
        return;
    }
    ogs[Al][Bl](ae, be, cc, xAB, yAB, zAB, gx, gy, gz, matrix_size, Ai, Bi);
}

void gto_kinetic_gradient(const unsigned Al,
                          const unsigned Bl,
                          double ae,
                          double be,
                          double cc,
                          double xAB,
                          double yAB,
                          double zAB,
                          double* const gx,
                          double* const gy,
                          double* const gz,
                          std::size_t matrix_size,
                          std::size_t Ai,
                          std::size_t Bi)
{
    if (Al > 3 || Bl > 3) {
        niedoida::gto_d1::general_kinetic_gradient(
            Al, Bl, ae, be, cc, xAB, yAB, zAB, gx, gy, gz, matrix_size, Ai, Bi);
        return;
    }
    kgs[Al][Bl](ae, be, cc, xAB, yAB, zAB, gx, gy, gz, matrix_size, Ai, Bi);
}

void gto_two_electrons_gradient(const std::size_t atom,
                                const unsigned Al,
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
    // the derivatives with respect to all four centres, of which the caller
    // wants one; EriGradient computes them all at once, use it directly
    thread_local niedoida::gto_d1::EriGradient eri;
    thread_local std::vector<double> g;
    const double A[3] = {xA, yA, zA};
    const double B[3] = {xB, yB, zB};
    const double C[3] = {xC, yC, zC};
    const double D[3] = {xD, yD, zD};
    eri.start(Al, Bl, Cl, Dl, A, B, C, D);
    eri.add(ae, be, ce, de, bs);
    const std::size_t n = eri.size();
    g.resize(12 * n);
    eri.get(g.data());
    const double* const d = g.data() + atom * 3 * n;
    for (std::size_t i = 0; i < n; ++i) {
        gx[i] += d[i];
        gy[i] += d[n + i];
        gz[i] += d[2 * n + i];
    }
}

void gto_vne_gradient(const std::size_t atom,
                      const unsigned Al,
                      const unsigned Bl,
                      double ae,
                      double be,
                      double xA,
                      double yA,
                      double zA,
                      double xB,
                      double yB,
                      double zB,
                      double xC,
                      double yC,
                      double zC,
                      const double* bs,
                      double* const gx,
                      double* const gy,
                      double* const gz,
                      std::size_t matrix_size,
                      std::size_t Ai,
                      std::size_t Bi)
{
    if (Al > 2 || Bl > 2) {
        const double A[3] = {xA, yA, zA};
        const double B[3] = {xB, yB, zB};
        const double C[3] = {xC, yC, zC};
        niedoida::gto_d1::general_vne_gradient(
            atom, Al, Bl, ae, be, A, B, C, bs, gx, gy, gz, matrix_size, Ai, Bi);
        return;
    }
    vnegs[atom][Al][Bl](ae,
                        be,
                        xA,
                        yA,
                        zA,
                        xB,
                        yB,
                        zB,
                        xC,
                        yC,
                        zC,
                        bs,
                        gx,
                        gy,
                        gz,
                        matrix_size,
                        Ai,
                        Bi);
}
