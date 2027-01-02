/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The integrals over the products of a pair of primitives of the bra and one
// of the ket are
//
//     sum_TU E_T E'_U (-1)^|U| R_(T + U),
//
// T and U being the triples of the Hermite Gaussians at P and Q, and R the
// integrals over those (HermiteIntegrals).  With the derivatives of
// shell_pair_expansion.hpp and d/dQ = -d/dP, those of the integrals with
// respect to A, B and C follow from the sums over the ket
//
//     X_T   = sum_U E'_U R_(T + U),            |T| up to l_ab + 1,
//     X^c_T = (c / q) X_T,
//     Y_T   = sum_U dE'_U/d(C - D) R_(T + U),  |T| up to l_ab.

#include "eri_gradient_general.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace niedoida::gto_d1 {
    namespace {
        constexpr std::size_t none = std::numeric_limits<std::size_t>::max();

        // more expansions than that are not kept for later quartets (a pair
        // of f functions takes 70 kB, one of g functions 240 kB)
        constexpr std::size_t max_pairs = 64;
    }

    void GeneralEriGradient::Pairs::start(unsigned new_l1, unsigned new_l2,
                                          const double* r1, const double* r2)
    {
        const std::array<double, 6> r = {r1[0], r1[1], r1[2], r2[0], r2[1], r2[2]};
        if (new_l1 != l1 || new_l2 != l2 || r != centres || no_pairs > max_pairs) {
            l1 = new_l1;
            l2 = new_l2;
            centres = r;
            no_pairs = 0;
        }
        next = 0;
    }

    std::size_t GeneralEriGradient::Pairs::find(double e1, double e2, bool ket,
                                                PairExpander& expander)
    {
        for (std::size_t k = 0; k < no_pairs; ++k) {
            const std::size_t i = next + k < no_pairs ? next + k : next + k - no_pairs;
            if (pairs[i].a == e1 && pairs[i].b == e2) {
                next = i + 1;
                return i;
            }
        }
        if (no_pairs == pairs.size())
            pairs.emplace_back();
        expander.calc(l1, l2, &centres[0], &centres[3], e1, e2, ket, pairs[no_pairs]);
        next = no_pairs + 1;
        return no_pairs++;
    }

    void GeneralEriGradient::start(unsigned la, unsigned lb, unsigned lc, unsigned ld,
                                   const double* A, const double* B, const double* C, const double* D)
    {
        m_bra.start(la, lb, A, B);
        m_ket.start(lc, ld, C, D);
        m_current = none;
        m_bra_pattern = &pair_pattern(la, lb);
        m_ket_pattern = &pair_pattern(lc, ld);
        m_l_ab = la + lb;
        m_l_cd = lc + ld;
        m_n_ab = (2 * la + 1) * (2 * lb + 1);
        m_n_cd = (2 * lc + 1) * (2 * ld + 1);
        m_h_ab = no_triples(m_l_ab);
        m_h_ab1 = no_triples(m_l_ab + 1);
        m_h_cd = no_triples(m_l_cd);

        m_offsets_ab.resize(m_h_ab1);
        m_offsets_cd.resize(m_h_cd);
        m_r.resize(m_h_cd * m_h_ab1);
        m_row.resize(std::max(m_h_ab1, 6 * m_n_cd));
        m_x.resize(m_n_cd * m_h_ab1);
        m_xc.resize(m_n_cd * m_h_ab1);
        m_y.resize(3 * m_n_cd * m_h_ab);
        m_z.resize(m_h_ab * 6 * m_n_cd);
        m_xt.resize(m_h_ab * m_n_cd);
        m_g.assign(9 * m_n_ab * m_n_cd, 0);
    }

    void GeneralEriGradient::add(double ae, double be, double ce, double de, const double* bs)
    {
        const std::size_t bra = m_bra.find(ae, be, false, m_expander);
        if (bra != m_current) {
            finish_bra();
            m_current = bra;
            std::fill(m_x.begin(), m_x.end(), 0);
            std::fill(m_xc.begin(), m_xc.end(), 0);
            std::fill(m_y.begin(), m_y.end(), 0);
        }
        const double* const e = m_ket.pairs[m_ket.find(ce, de, true, m_expander)].c.data();

        const double p = ae + be;
        const double q = ce + de;
        double PQ[3];
        for (int x = 0; x < 3; ++x)
            PQ[x] = (ae * m_bra.centres[x] + be * m_bra.centres[3 + x]) / p -
                    (ce * m_ket.centres[x] + de * m_ket.centres[3 + x]) / q;
        const unsigned n = m_l_ab + m_l_cd + 1;
        m_integrals.calc(n, p * q / (p + q), PQ, bs);

        // R_(T + U), with T running faster
        for (std::size_t t = 0; t < m_h_ab1; ++t)
            m_offsets_ab[t] = m_integrals.offset(triples()[t]);
        static const double two_pi_5_2 = 2 * std::pow(M_PI, 2.5);
        const double f = two_pi_5_2 / (p * q * std::sqrt(p + q));
        for (std::size_t u = 0; u < m_h_cd; ++u) {
            const double* const from = m_integrals.data() + m_integrals.offset(triples()[u]);
            double* const to = m_r.data() + u * m_h_ab1;
            for (std::size_t t = 0; t < m_h_ab1; ++t)
                to[t] = f * from[m_offsets_ab[t]];
        }

        const PairPattern& pattern = *m_ket_pattern;
        const double c_q = ce / q;
        for (std::size_t k = 0; k < m_n_cd; ++k) {
            const unsigned first = pattern.first[k];
            const unsigned size = pattern.first[k + 1] - first;
            const unsigned* const index = &pattern.index[first];

            double* const row = m_row.data();
            std::fill_n(row, m_h_ab1, 0);
            add_combination(e + first, index, size, m_r.data(), m_h_ab1, m_h_ab1, row);
            double* const x = m_x.data() + k * m_h_ab1;
            double* const xc = m_xc.data() + k * m_h_ab1;
            for (std::size_t t = 0; t < m_h_ab1; ++t) {
                x[t] += row[t];
                xc[t] += c_q * row[t];
            }
            for (std::size_t i = 0; i < 3; ++i)
                add_combination(e + (i + 1) * pattern.size() + first, index, size,
                                m_r.data(), m_h_ab1, m_h_ab,
                                m_y.data() + (i * m_n_cd + k) * m_h_ab);
        }
    }

    void GeneralEriGradient::finish_bra()
    {
        if (m_current == none)
            return;
        const PairExpansion& ab = m_bra.pairs[m_current];
        const PairPattern& pattern = *m_bra_pattern;
        const double a_p = ab.a / (ab.a + ab.b);
        const double b_p = ab.b / (ab.a + ab.b);
        const std::size_t n_cd = m_n_cd;

        // for each T, and with the functions of the ket running fastest:
        // the derivatives with respect to P and the sums for those with
        // respect to C, and X itself
        for (std::size_t t = 0; t < m_h_ab; ++t) {
            const Triple& T = triples()[t];
            const std::size_t up[3] = {triple_index(T[0] + 1, T[1], T[2]),
                                       triple_index(T[0], T[1] + 1, T[2]),
                                       triple_index(T[0], T[1], T[2] + 1)};
            double* const z = m_z.data() + t * 6 * n_cd;
            double* const xt = m_xt.data() + t * n_cd;
            for (std::size_t k = 0; k < n_cd; ++k) {
                const double* const x = m_x.data() + k * m_h_ab1;
                const double* const xc = m_xc.data() + k * m_h_ab1;
                xt[k] = x[t];
                for (std::size_t i = 0; i < 3; ++i) {
                    z[i * n_cd + k] = x[up[i]];
                    z[(3 + i) * n_cd + k] =
                        m_y[(i * n_cd + k) * m_h_ab + t] - xc[up[i]];
                }
            }
        }

        const std::size_t n = m_n_ab * n_cd;
        for (std::size_t j = 0; j < m_n_ab; ++j) {
            const unsigned first = pattern.first[j];
            const unsigned size = pattern.first[j + 1] - first;
            const unsigned* const index = &pattern.index[first];
            double* const row = m_row.data();

            std::fill_n(row, 6 * n_cd, 0);
            add_combination(ab.c.data() + first, index, size, m_z.data(), 6 * n_cd, 6 * n_cd, row);
            for (std::size_t i = 0; i < 3; ++i) {
                double* const gA = m_g.data() + i * n + j * n_cd;
                double* const gB = gA + 3 * n;
                double* const gC = gA + 6 * n;
                for (std::size_t k = 0; k < n_cd; ++k) {
                    gA[k] += a_p * row[i * n_cd + k];
                    gB[k] += b_p * row[i * n_cd + k];
                    gC[k] += row[(3 + i) * n_cd + k];
                }
            }

            for (std::size_t i = 0; i < 3; ++i) {
                std::fill_n(row, n_cd, 0);
                add_combination(ab.c.data() + (i + 1) * pattern.size() + first, index, size,
                                m_xt.data(), n_cd, n_cd, row);
                double* const gA = m_g.data() + i * n + j * n_cd;
                double* const gB = gA + 3 * n;
                for (std::size_t k = 0; k < n_cd; ++k) {
                    gA[k] += row[k];
                    gB[k] -= row[k];
                }
            }
        }
    }

    void GeneralEriGradient::get(double* g)
    {
        finish_bra();
        m_current = none;
        const std::size_t n = 3 * m_n_ab * m_n_cd;
        for (std::size_t i = 0; i < n; ++i) {
            const double gA = m_g[i];
            const double gB = m_g[n + i];
            const double gC = m_g[2 * n + i];
            g[i] = gA;
            g[n + i] = gB;
            g[2 * n + i] = gC;
            g[3 * n + i] = -(gA + gB + gC);
        }
    }
}
