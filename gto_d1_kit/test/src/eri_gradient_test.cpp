/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// niedoida::gto_d1::EriGradient: what it adds to the kernels, for every
// class of the derivatives of the electron-repulsion integrals.  The
// values themselves are checked by vee_test (one primitive quartet, every
// class and centre) and by core_kit's integral_gradient_test (against
// finite differences of the integrals).
//
// * eri_contraction: a contracted quartet is the sum of its primitive
//   quartets (the kernels sum intermediates over them).
// * eri_centre_order: renaming the centres renames the derivatives (only
//   21 classes are generated; the others up to d functions are these with
//   the centres in another order).
// * eri_general: the code for f and g functions (GeneralEriGradient) gives
//   the derivatives of the generated kernels up to d functions.
// * eri_above_max_l: shells beyond the kernels are refused.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#include "eri_gradient_general.hpp"
#include "gto_d1_kit/eri_gradient.hpp"

BOOST_AUTO_TEST_SUITE(gto_d1_kit_eri_gradient_test)

namespace {
    using niedoida::gto_d1::EriGradient;
    using niedoida::gto_d1::GeneralEriGradient;

    // F_m(T), m = 0 .. n - 1, from the series for the highest m and the
    // downward recursion
    std::vector<double> boys(unsigned n, double T)
    {
        std::vector<double> F(n);
        const unsigned m = n - 1;
        double term = 1.0 / (2 * m + 1);
        double sum = term;
        for (unsigned k = 1; term > 1e-17 * sum; ++k) {
            term *= 2 * T / (2 * m + 2 * k + 1);
            sum += term;
        }
        F[m] = std::exp(-T) * sum;
        for (unsigned i = m; i > 0; --i)
            F[i - 1] = (2 * T * F[i] + std::exp(-T)) / (2 * i - 1);
        return F;
    }

    const double R[4][3] = {{0.1, -0.3, 0.6},
                            {1.2, 0.4, -0.5},
                            {-0.7, 1.1, 0.2},
                            {0.5, -0.9, -0.8}};

    // two primitives per shell, and their coefficients
    const double exps[4][2] = {{1.1, 0.3}, {0.7, 2.5}, {1.3, 0.2}, {0.45, 4.0}};
    const double coeffs[2] = {0.8, -0.35};

    // c F_m(T) for a primitive quartet
    std::vector<double> boys_values(const unsigned (&l)[4], const double (&e)[4],
                                    const double* const (&r)[4], double c)
    {
        const double p = e[0] + e[1];
        const double q = e[2] + e[3];
        double PQ2 = 0;
        for (int x = 0; x < 3; ++x) {
            const double P = (e[0] * r[0][x] + e[1] * r[1][x]) / p;
            const double Q = (e[2] * r[2][x] + e[3] * r[3][x]) / q;
            PQ2 += (P - Q) * (P - Q);
        }
        std::vector<double> bs = boys(l[0] + l[1] + l[2] + l[3] + 2, p * q / (p + q) * PQ2);
        for (double& b : bs)
            b *= c;
        return bs;
    }

    // the derivatives of the quartet of shells l on the centres R[order[k]],
    // with the primitives exps[order[k]]: primitives = 1 for the first
    // primitive of each shell, 2 for both
    template <class Eri>
    std::vector<double> derivatives(Eri& eri, const unsigned (&l)[4],
                                    const unsigned (&order)[4], unsigned primitives)
    {
        const double* const r[4] = {R[order[0]], R[order[1]], R[order[2]], R[order[3]]};
        eri.start(l[0], l[1], l[2], l[3], r[0], r[1], r[2], r[3]);
        for (unsigned i = 0; i < primitives; ++i)
            for (unsigned j = 0; j < primitives; ++j)
                for (unsigned k = 0; k < primitives; ++k)
                    for (unsigned m = 0; m < primitives; ++m) {
                        const double e[4] = {exps[order[0]][i], exps[order[1]][j],
                                             exps[order[2]][k], exps[order[3]][m]};
                        const std::vector<double> bs = boys_values(
                            l, e, r, coeffs[i] * coeffs[j] * coeffs[k] * coeffs[m]);
                        eri.add(e[0], e[1], e[2], e[3], bs.data());
                    }
        std::vector<double> g(12 * (2 * l[0] + 1) * (2 * l[1] + 1) *
                              (2 * l[2] + 1) * (2 * l[3] + 1));
        eri.get(g.data());
        return g;
    }

    double max_abs(const std::vector<double>& v)
    {
        double m = 0;
        for (double x : v)
            m = std::max(m, std::abs(x));
        return m;
    }

    template <class F> void for_each_class(F f, unsigned max_l = EriGradient::max_l)
    {
        for (unsigned la = 0; la <= max_l; ++la)
            for (unsigned lb = 0; lb <= max_l; ++lb)
                for (unsigned lc = 0; lc <= max_l; ++lc)
                    for (unsigned ld = 0; ld <= max_l; ++ld) {
                        const unsigned l[4] = {la, lb, lc, ld};
                        f(l);
                    }
    }
}

BOOST_AUTO_TEST_CASE(eri_contraction)
{
    EriGradient eri;
    for_each_class([&](const unsigned (&l)[4]) {
        const unsigned order[4] = {0, 1, 2, 3};
        const std::vector<double> g = derivatives(eri, l, order, 2);

        // the same, one primitive quartet at a time
        std::vector<double> sum(g.size(), 0.0);
        for (unsigned q = 0; q < 16; ++q) {
            const unsigned p[4] = {(q >> 3) & 1, (q >> 2) & 1, (q >> 1) & 1, q & 1};
            const double* const r[4] = {R[0], R[1], R[2], R[3]};
            const double e[4] = {exps[0][p[0]], exps[1][p[1]], exps[2][p[2]], exps[3][p[3]]};
            const std::vector<double> bs = boys_values(
                l, e, r, coeffs[p[0]] * coeffs[p[1]] * coeffs[p[2]] * coeffs[p[3]]);
            eri.start(l[0], l[1], l[2], l[3], r[0], r[1], r[2], r[3]);
            eri.add(e[0], e[1], e[2], e[3], bs.data());
            std::vector<double> one(g.size());
            eri.get(one.data());
            for (std::size_t i = 0; i < g.size(); ++i)
                sum[i] += one[i];
        }

        double dev = 0;
        for (std::size_t i = 0; i < g.size(); ++i)
            dev = std::max(dev, std::abs(g[i] - sum[i]));
        BOOST_TEST_INFO("(" << l[0] << l[1] << "|" << l[2] << l[3] << ")");
        // the horizontal recurrence runs on the sums over the primitives
        // in one, on each primitive quartet in the other: they round
        // differently, by up to about 1e-12 for (dd|dd)
        BOOST_CHECK_LT(dev, 1e-11 * max_abs(g));
    });
}

BOOST_AUTO_TEST_CASE(eri_centre_order)
{
    EriGradient eri;
    // the orders of the centres to compare with A B C D: B A C D, A B D C,
    // C D A B
    const unsigned orders[3][4] = {{1, 0, 2, 3}, {0, 1, 3, 2}, {2, 3, 0, 1}};
    for_each_class([&](const unsigned (&l)[4]) {
        const unsigned order[4] = {0, 1, 2, 3};
        const std::vector<double> g = derivatives(eri, l, order, 2);
        const double tolerance = 1e-12 * max_abs(g);
        unsigned n[4];
        for (int k = 0; k < 4; ++k)
            n[k] = 2 * l[k] + 1;

        for (const auto& o : orders) {
            // the shell on position k is the shell o[k] of A B C D
            const unsigned lo[4] = {l[o[0]], l[o[1]], l[o[2]], l[o[3]]};
            const std::vector<double> h = derivatives(eri, lo, o, 2);
            const std::size_t size = g.size() / 12;
            double dev = 0;
            for (unsigned centre = 0; centre < 4; ++centre)
                for (unsigned x = 0; x < 3; ++x)
                    for (unsigned m0 = 0; m0 < n[0]; ++m0)
                        for (unsigned m1 = 0; m1 < n[1]; ++m1)
                            for (unsigned m2 = 0; m2 < n[2]; ++m2)
                                for (unsigned m3 = 0; m3 < n[3]; ++m3) {
                                    const unsigned m[4] = {m0, m1, m2, m3};
                                    // position k of h holds shell o[k]
                                    const std::size_t ih =
                                        ((m[o[0]] * n[o[1]] + m[o[1]]) * n[o[2]] + m[o[2]]) * n[o[3]] + m[o[3]];
                                    const std::size_t ig = ((m0 * n[1] + m1) * n[2] + m2) * n[3] + m3;
                                    unsigned position = 0;
                                    while (o[position] != centre)
                                        ++position;
                                    dev = std::max(dev, std::abs(g[(centre * 3 + x) * size + ig] -
                                                                 h[(position * 3 + x) * size + ih]));
                                }
            BOOST_TEST_INFO("(" << l[0] << l[1] << "|" << l[2] << l[3] << ") as order "
                                << o[0] << o[1] << o[2] << o[3]);
            BOOST_CHECK_LE(dev, tolerance);
        }
    });
}

BOOST_AUTO_TEST_CASE(eri_general)
{
    EriGradient eri;
    GeneralEriGradient general;
    // twice: the second time the general code has the expansions of some of
    // the pairs of primitives from the quartet before
    for (int pass = 0; pass < 2; ++pass)
        for_each_class(
            [&](const unsigned (&l)[4]) {
                const unsigned order[4] = {0, 1, 2, 3};
                const std::vector<double> g = derivatives(eri, l, order, 2);
                const std::vector<double> h = derivatives(general, l, order, 2);
                BOOST_REQUIRE_EQUAL(g.size(), 12 * eri.size());
                double dev = 0;
                for (std::size_t i = 0; i < g.size(); ++i)
                    dev = std::max(dev, std::abs(g[i] - h[i]));
                BOOST_TEST_INFO("(" << l[0] << l[1] << "|" << l[2] << l[3] << ")");
                BOOST_CHECK_LT(dev, 1e-12 * max_abs(g));
            },
            2);
}

BOOST_AUTO_TEST_CASE(eri_above_max_l)
{
    EriGradient eri;
    const unsigned l = EriGradient::max_l + 1;
    BOOST_CHECK_THROW(eri.start(l, 0, 0, 0, R[0], R[1], R[2], R[3]), std::invalid_argument);
    BOOST_CHECK_THROW(eri.start(0, 0, 0, l, R[0], R[1], R[2], R[3]), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
