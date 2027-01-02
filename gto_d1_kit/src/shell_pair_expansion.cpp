/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "shell_pair_expansion.hpp"

#include <algorithm>
#include <cmath>

namespace niedoida::gto_d1 {
    namespace {
        // a term of a solid harmonic
        struct Monomial {
            Triple power;
            double c;
        };

        // the solid harmonics of order l, without the vanishing terms
        const std::vector<std::vector<Monomial>>& functions(unsigned l)
        {
            static const std::vector<std::vector<std::vector<Monomial>>> all = [] {
                std::vector<std::vector<std::vector<Monomial>>> r(general_max_l + 1);
                for (unsigned k = 0; k <= general_max_l; ++k) {
                    const Eigen::MatrixXd& s = solid_harmonics(k);
                    for (Eigen::Index m = 0; m < s.rows(); ++m) {
                        std::vector<Monomial> f;
                        for (Eigen::Index i = 0; i < s.cols(); ++i)
                            if (s(m, i) != 0)
                                f.push_back({cartesians(k)[i], s(m, i)});
                        r[k].push_back(f);
                    }
                }
                return r;
            }();
            return all[l];
        }

        PairPattern make_pattern(unsigned la, unsigned lb)
        {
            PairPattern r;
            r.first.push_back(0);
            std::vector<char> used(no_triples(la + lb));
            for (const std::vector<Monomial>& fa : functions(la))
                for (const std::vector<Monomial>& fb : functions(lb)) {
                    std::fill(used.begin(), used.end(), 0);
                    for (const Monomial& ma : fa)
                        for (const Monomial& mb : fb)
                            for (unsigned t = 0; t <= ma.power[0] + mb.power[0]; ++t)
                                for (unsigned u = 0; u <= ma.power[1] + mb.power[1]; ++u)
                                    for (unsigned v = 0; v <= ma.power[2] + mb.power[2]; ++v)
                                        used[triple_index(t, u, v)] = 1;
                    for (unsigned i = 0; i < used.size(); ++i)
                        if (used[i])
                            r.index.push_back(i);
                    r.first.push_back(r.index.size());
                }
            return r;
        }
    }

    const PairPattern& pair_pattern(unsigned la, unsigned lb)
    {
        static const std::vector<PairPattern> all = [] {
            std::vector<PairPattern> r;
            for (unsigned i = 0; i <= general_max_l; ++i)
                for (unsigned j = 0; j <= general_max_l; ++j)
                    r.push_back(make_pattern(i, j));
            return r;
        }();
        return all[la * (general_max_l + 1) + lb];
    }

    void PairExpander::calc(unsigned la, unsigned lb, const double* A, const double* B,
                            double a, double b, bool ket, PairExpansion& out)
    {
        const PairPattern& pattern = pair_pattern(la, lb);
        const double p = a + b;
        double AB2 = 0;
        for (int x = 0; x < 3; ++x) {
            const double AB = A[x] - B[x];
            AB2 += AB * AB;
            m_e[x].set(la + 1, lb, p, -b / p * AB, a / p * AB);
            // with respect to A, hence (a / p) d/dP + d/dR
            m_d[x].set_derivative(m_e[x], la, lb, a);
        }
        const double f = std::exp(-a * b / p * AB2);

        out.a = a;
        out.b = b;
        const std::size_t size = pattern.size();
        out.c.resize(4 * size);

        const unsigned l = la + lb;
        const std::size_t n = no_triples(l);
        double d[3][2 * general_max_l + 1];

        std::size_t function = 0;
        for (const std::vector<Monomial>& fa : functions(la))
            for (const std::vector<Monomial>& fb : functions(lb)) {
                m_sum.assign(4 * n, 0);
                double* const s = m_sum.data();
                for (const Monomial& ma : fa)
                    for (const Monomial& mb : fb) {
                        const double c = f * ma.c * mb.c;
                        const double* e[3];
                        unsigned top[3];
                        for (int x = 0; x < 3; ++x) {
                            const unsigned i = ma.power[x];
                            const unsigned j = mb.power[x];
                            top[x] = i + j;
                            e[x] = m_e[x](i, j);
                            const double* const dA = m_d[x](i, j);
                            d[x][0] = dA[0];
                            for (unsigned t = 1; t <= top[x]; ++t)
                                d[x][t] = dA[t] - a / p * e[x][t - 1];
                        }
                        for (unsigned t = 0; t <= top[0]; ++t)
                            for (unsigned u = 0; u <= top[1]; ++u) {
                                const double cxy = c * e[0][t] * e[1][u];
                                const double cdx = c * d[0][t] * e[1][u];
                                const double cdy = c * e[0][t] * d[1][u];
                                for (unsigned v = 0; v <= top[2]; ++v) {
                                    double* const q = s + 4 * triple_index(t, u, v);
                                    q[0] += cxy * e[2][v];
                                    q[1] += cdx * e[2][v];
                                    q[2] += cdy * e[2][v];
                                    q[3] += cxy * d[2][v];
                                }
                            }
                    }
                for (unsigned i = pattern.first[function]; i < pattern.first[function + 1]; ++i) {
                    const unsigned h = pattern.index[i];
                    const double sign = ket && is_odd(triples()[h]) ? -1 : 1;
                    for (int kind = 0; kind < 4; ++kind)
                        out.c[kind * size + i] = sign * s[4 * h + kind];
                }
                ++function;
            }
    }
}
