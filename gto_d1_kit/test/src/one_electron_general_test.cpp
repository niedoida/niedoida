/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The derivatives of the one-electron integrals by the code for the shells
// without generated kernels (one_electron_general.hpp) against those by the
// kernels, where there are both: up to f functions for the overlap and the
// kinetic energy, up to d functions for the nuclear attraction.  The others
// are checked by core_kit's integral_gradient_test, against finite
// differences of the integrals.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#include "gto_d1_kit/gto_d1_kit.hpp"
#include "one_electron_general.hpp"

BOOST_AUTO_TEST_SUITE(gto_d1_kit_one_electron_general_test)

namespace {
    using namespace niedoida::gto_d1;

    const double A[3] = {0.1, -0.3, 0.6};
    const double B[3] = {1.2, 0.4, -0.5};
    const double C[3] = {-0.7, 1.1, 0.2};
    const double ae = 0.9;
    const double be = 1.7;

    // where the shells begin in the matrices
    const std::size_t Ai = 2;
    const std::size_t Bi = 1;

    // the matrices of both, calc(general, g, n) adding to one of them
    template <class F> void compare(unsigned la, unsigned lb, const F& calc)
    {
        const std::size_t n = 12;
        std::vector<double> g[2];
        for (int general = 0; general < 2; ++general) {
            g[general].assign(3 * n * n, 0.5);
            calc(general == 1, g[general].data(), n);
        }
        double max = 0;
        double dev = 0;
        for (std::size_t i = 0; i < g[0].size(); ++i) {
            max = std::max(max, std::abs(g[0][i] - 0.5));
            dev = std::max(dev, std::abs(g[0][i] - g[1][i]));
        }
        BOOST_TEST_INFO("l = " << la << ", " << lb);
        BOOST_CHECK_LT(dev, 1e-12 * std::max(1.0, max));
        BOOST_CHECK_GT(max, 1e-3);
    }
}

BOOST_AUTO_TEST_CASE(overlap_and_kinetic)
{
    for (unsigned la = 0; la <= 3; ++la)
        for (unsigned lb = 0; lb <= 3; ++lb) {
            compare(la, lb, [&](bool general, double* g, std::size_t n) {
                (general ? general_overlap_gradient : gto_overlap_gradient)(
                    la, lb, ae, be, 0.8, A[0] - B[0], A[1] - B[1], A[2] - B[2],
                    g, g + n * n, g + 2 * n * n, n, Ai, Bi);
            });
            compare(la, lb, [&](bool general, double* g, std::size_t n) {
                (general ? general_kinetic_gradient : gto_kinetic_gradient)(
                    la, lb, ae, be, 0.8, A[0] - B[0], A[1] - B[1], A[2] - B[2],
                    g, g + n * n, g + 2 * n * n, n, Ai, Bi);
            });
        }
}

BOOST_AUTO_TEST_CASE(nuclear_attraction)
{
    const double bs[] = {0.7, 0.3, 0.2, 0.15, 0.1, 0.07};
    for (unsigned centre = 0; centre < 3; ++centre)
        for (unsigned la = 0; la <= 2; ++la)
            for (unsigned lb = 0; lb <= 2; ++lb)
                compare(la, lb, [&](bool general, double* g, std::size_t n) {
                    if (general)
                        general_vne_gradient(centre, la, lb, ae, be, A, B, C, bs,
                                             g, g + n * n, g + 2 * n * n, n, Ai, Bi);
                    else
                        gto_vne_gradient(centre, la, lb, ae, be, A[0], A[1], A[2],
                                         B[0], B[1], B[2], C[0], C[1], C[2], bs,
                                         g, g + n * n, g + 2 * n * n, n, Ai, Bi);
                });
}

BOOST_AUTO_TEST_CASE(above_the_limit)
{
    std::vector<double> g(3 * 20 * 20);
    BOOST_CHECK_THROW(gto_overlap_gradient(5, 0, ae, be, 1, 0.1, 0.2, 0.3, g.data(),
                                           g.data(), g.data(), 20, 0, 0),
                      std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
