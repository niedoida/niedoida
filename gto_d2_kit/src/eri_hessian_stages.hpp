/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The stages of eri_hessian (see eri_hessian.cpp) for one type of quartet:
//
//   ket       once per primitive quartet: R_tuv from the Boys values and the
//             transformation of the pair CD, added to X;
//   bra       once per primitive pair AB: the transformation of the pair AB,
//             added to I;
//   assemble  once per quartet: the 10 blocks from I.
//
// They are templates on the number type T.  eri_hessian.cpp uses them with
// T = double, and tools/eri_hessian_generator.cpp runs them with a type that
// records the operations, to write the same stages as straight-line code
// (eri_hessian_unrolled_*.cpp).  The angular momenta of the four shells are
// template arguments, so all the tables are compile-time constants.

#ifndef GTO_D2_KIT_ERI_HESSIAN_STAGES_HPP
#define GTO_D2_KIT_ERI_HESSIAN_STAGES_HPP

#include <array>
#include <numbers>
#include <utility>

#include "gto_d2_kit/eri_hessian.hpp"

namespace niedoida {
    namespace gto_d2 {
        namespace eri_hessian_stages {

            constexpr int max_l = eri_hessian_max_l;
            constexpr int max_pair_l = 2 * max_l;
            constexpr int max_order = 2 * max_pair_l + 2;

            /// Number of Hermite Gaussians up to the given order.
            constexpr int no_hermite(int order)
            {
                return (order + 1) * (order + 2) * (order + 3) / 6;
            }

            /// Hermite Gaussians are sorted by their order.
            constexpr int hermite_index(int t, int u, int v)
            {
                return no_hermite(t + u + v - 1) + (u + v) * (u + v + 1) / 2 +
                       v;
            }

            /// xx, xy, xz, yy, yz, zz
            constexpr int symmetric_index[3][3] = {
                {0, 1, 2}, {1, 3, 4}, {2, 4, 5}};

            struct HermiteTables {
                // R_n^(m) = r[axis] R_{lower}^(m+1) + factor R_{lower2}^(m+1)
                struct Step {
                    short axis, lower, lower2, factor;
                };
                std::array<Step, no_hermite(max_order)> step{};
                // index of n + m
                short sum[no_hermite(max_pair_l)][no_hermite(max_pair_l + 2)]{};
                // (-1)^|n|
                double sign[no_hermite(max_pair_l)]{};
                // index of n raised along an axis
                short up[no_hermite(max_pair_l + 1)][3]{};

                constexpr HermiteTables()
                {
                    std::array<std::array<short, 3>, no_hermite(max_order)> n{};
                    for (int order = 0; order <= max_order; ++order)
                        for (int uv = 0; uv <= order; ++uv)
                            for (int v = 0; v <= uv; ++v) {
                                const int t = order - uv;
                                const int u = uv - v;
                                const int i = hermite_index(t, u, v);
                                n[i] = {short(t), short(u), short(v)};
                                if (order == 0)
                                    continue;
                                const int axis = t > 0 ? 0 : (u > 0 ? 1 : 2);
                                int low[3] = {t, u, v};
                                --low[axis];
                                const int factor = low[axis];
                                step[i].axis = axis;
                                step[i].lower =
                                    hermite_index(low[0], low[1], low[2]);
                                step[i].factor = factor;
                                if (factor > 0) {
                                    --low[axis];
                                    step[i].lower2 =
                                        hermite_index(low[0], low[1], low[2]);
                                }
                            }
                    for (int i = 0; i < no_hermite(max_pair_l); ++i) {
                        sign[i] =
                            (n[i][0] + n[i][1] + n[i][2]) % 2 == 0 ? 1 : -1;
                        for (int j = 0; j < no_hermite(max_pair_l + 2); ++j)
                            sum[i][j] = hermite_index(n[i][0] + n[j][0],
                                                      n[i][1] + n[j][1],
                                                      n[i][2] + n[j][2]);
                    }
                    for (int i = 0; i < no_hermite(max_pair_l + 1); ++i)
                        for (int k = 0; k < 3; ++k)
                            up[i][k] = hermite_index(n[i][0] + (k == 0),
                                                     n[i][1] + (k == 1),
                                                     n[i][2] + (k == 2));
                }
            };

            constexpr HermiteTables hermite;

            // functions of a shell as combinations of monomials x^i y^j z^k
            struct Monomial {
                double c;
                int power[3];
            };
            struct Function {
                int size;
                Monomial monomials[3];
            };
            constexpr double sqrt3 = std::numbers::sqrt3;
            constexpr Function functions[max_l + 1][2 * max_l + 1] = {
                {{1, {{1, {0, 0, 0}}}}},
                {{1, {{1, {1, 0, 0}}}},
                 {1, {{1, {0, 1, 0}}}},
                 {1, {{1, {0, 0, 1}}}}},
                {{1, {{sqrt3, {1, 1, 0}}}},
                 {1, {{sqrt3, {0, 1, 1}}}},
                 {3, {{-0.5, {2, 0, 0}}, {-0.5, {0, 2, 0}}, {1, {0, 0, 2}}}},
                 {1, {{sqrt3, {1, 0, 1}}}},
                 {2, {{0.5 * sqrt3, {2, 0, 0}}, {-0.5 * sqrt3, {0, 2, 0}}}}}};

            /// Derivatives of the coefficients in R: none, x, y, z, xx, xy,
            /// xz, yy, yz, zz.
            constexpr int no_kinds = 10;
            constexpr int kinds[no_kinds][3] = {{0, 0, 0},
                                                {1, 0, 0},
                                                {0, 1, 0},
                                                {0, 0, 1},
                                                {2, 0, 0},
                                                {1, 1, 0},
                                                {1, 0, 1},
                                                {0, 2, 0},
                                                {0, 1, 1},
                                                {0, 0, 2}};

            /// The coefficients of a product of functions that do not vanish
            /// by symmetry; they are the same for all the derivatives in R.
            /// The coefficients of the product f are e[kind * size + i], i =
            /// first[f], ..., first[f + 1] - 1, and the i-th one multiplies the
            /// Hermite Gaussian index[i].
            struct Pattern {
                static constexpr int max_functions =
                    (2 * max_l + 1) * (2 * max_l + 1);

                int size = 0;
                int first[max_functions + 1]{};
                short index[max_functions * no_hermite(max_pair_l)]{};

                constexpr Pattern() = default;

                constexpr Pattern(int l1, int l2)
                {
                    const int n2 = 2 * l2 + 1;
                    for (int f = 0; f < (2 * l1 + 1) * n2; ++f) {
                        bool used[no_hermite(max_pair_l)]{};
                        const Function& g1 = functions[l1][f / n2];
                        const Function& g2 = functions[l2][f % n2];
                        for (int m1 = 0; m1 < g1.size; ++m1)
                            for (int m2 = 0; m2 < g2.size; ++m2) {
                                int top[3]{};
                                for (int x = 0; x < 3; ++x)
                                    top[x] = g1.monomials[m1].power[x] +
                                             g2.monomials[m2].power[x];
                                for (int t = 0; t <= top[0]; ++t)
                                    for (int u = 0; u <= top[1]; ++u)
                                        for (int v = 0; v <= top[2]; ++v)
                                            used[hermite_index(t, u, v)] = true;
                            }
                        first[f] = size;
                        for (int n = 0; n < no_hermite(l1 + l2); ++n)
                            if (used[n])
                                index[size++] = n;
                        first[f + 1] = size;
                    }
                }
            };

            struct Patterns {
                Pattern pattern[max_l + 1][max_l + 1];

                constexpr Patterns()
                {
                    for (int l1 = 0; l1 <= max_l; ++l1)
                        for (int l2 = 0; l2 <= max_l; ++l2)
                            pattern[l1][l2] = Pattern(l1, l2);
                }
            };

            constexpr Patterns patterns;

            /// Sizes of a quartet of shells with angular momenta la, lb, lc,
            /// ld and the layout of the arrays the stages pass on.
            template <int la, int lb, int lc, int ld> struct Layout {
                static constexpr int l1 = la + lb;
                static constexpr int l2 = lc + ld;
                // numbers of products of functions of the pairs
                static constexpr int n1 = (2 * la + 1) * (2 * lb + 1);
                static constexpr int n2 = (2 * lc + 1) * (2 * ld + 1);
                static constexpr int order = l1 + l2 + 2;
                static constexpr int h0 = no_hermite(l1);
                static constexpr int h1 = no_hermite(l1 + 1);
                static constexpr int h2 = no_hermite(l1 + 2);
                static constexpr int size2 = no_hermite(l2);
                // X: Hermite functions n at P | functions of CD contracted
                // with the operators 1, C and CC: x0[h2][n2], xc[h1][3][n2],
                // xcc[h0][6][n2]
                static constexpr int x0 = 0;
                static constexpr int xc = h2 * n2;
                static constexpr int xcc = xc + h1 * 3 * n2;
                static constexpr int no_x = xcc + h0 * 6 * n2;
                // I: the integrals that differ in the operators only, each
                // [component][n1][n2]: aa[6], ap[9], pp[6], ac[9], pc[9], cc[6]
                // (P is the derivative in P)
                static constexpr int size = n1 * n2;
                static constexpr int aa = 0;
                static constexpr int ap = 6 * size;
                static constexpr int pp = 15 * size;
                static constexpr int ac = 21 * size;
                static constexpr int pc = 30 * size;
                static constexpr int cc = 39 * size;
                static constexpr int no_i = 45 * size;
                // coefficients of a pair of primitives (ShellPair)
                static constexpr int stride1 =
                    no_kinds * patterns.pattern[la][lb].size;
                static constexpr int stride2 =
                    no_kinds * patterns.pattern[lc][ld].size;
            };

            template <class T, int n>
            inline void add_scaled(T* NIEDOIDA_RESTRICT y,
                                   const T& a,
                                   const T* NIEDOIDA_RESTRICT x)
            {
                for (int i = 0; i < n; ++i)
                    y[i] += a * x[i];
            }

            /// R_n^(0) for n up to the given order from f[m] = (-2 alpha)^m
            /// F_m.
            template <class T, int order>
            void hermite_integrals(const T* f, const T* r, T* out)
            {
                T buffer[2][no_hermite(order)];
                T* upper = buffer[0];
                T* current = buffer[1];
                upper[0] = f[order];
                for (int m = order - 1; m >= 0; --m) {
                    if (m == 0)
                        current = out;
                    current[0] = f[m];
                    const int size = no_hermite(order - m);
                    for (int i = 1; i < size; ++i) {
                        const auto& s = hermite.step[i];
                        current[i] = r[s.axis] * upper[s.lower] +
                                     T(s.factor) * upper[s.lower2];
                    }
                    std::swap(upper, current);
                }
            }

            /// One primitive quartet.  f[m] = factor F_m(alpha r^2), m = 0,
            /// ..., order, where r = P - Q; g = c / q and e2 are the ratio and
            /// the coefficients of the pair of primitives CD.  Adds to X.
            template <class T, int la, int lb, int lc, int ld>
            void ket(const T* f_in,
                     const T& alpha,
                     const T* r,
                     const T& g,
                     const T* e2,
                     T* X)
            {
                using L = Layout<la, lb, lc, ld>;
                constexpr int order = L::order;
                constexpr int h0 = L::h0;
                constexpr int h1 = L::h1;
                constexpr int h2 = L::h2;
                constexpr int n2 = L::n2;
                constexpr const Pattern& pattern2 = patterns.pattern[lc][ld];

                T f[order + 1];
                f[0] = f_in[0];
                T power = T(1);
                const T minus_two_alpha = T(-2) * alpha;
                for (int m = 1; m <= order; ++m) {
                    power = power * minus_two_alpha;
                    f[m] = f_in[m] * power;
                }

                T rn[no_hermite(order)];
                hermite_integrals<T, order>(f, r, rn);

                T shifted[L::size2][h2];
                for (int m = 0; m < L::size2; ++m)
                    for (int n = 0; n < h2; ++n)
                        shifted[m][n] = hermite.sign[m] * rn[hermite.sum[m][n]];

                T* const x0 = X + L::x0;
                T* const xc = X + L::xc;
                T* const xcc = X + L::xcc;
                for (int j = 0; j < n2; ++j) {
                    T y0[h2] = {};
                    T yk[3][h1] = {};
                    T ykk[6][h0] = {};
                    for (int i = pattern2.first[j]; i < pattern2.first[j + 1];
                         ++i) {
                        const T* const s = shifted[pattern2.index[i]];
                        const T* e = e2 + i;
                        add_scaled<T, h2>(y0, *e, s);
                        for (int k = 0; k < 3; ++k)
                            add_scaled<T, h1>(yk[k], *(e += pattern2.size), s);
                        for (int k = 0; k < 6; ++k)
                            add_scaled<T, h0>(ykk[k], *(e += pattern2.size), s);
                    }

                    // d/dC = -g d/dP + d/dK
                    for (int n = 0; n < h2; ++n)
                        x0[n * n2 + j] += y0[n];
                    for (int n = 0; n < h1; ++n)
                        for (int k = 0; k < 3; ++k)
                            xc[(n * 3 + k) * n2 + j] +=
                                yk[k][n] - g * y0[hermite.up[n][k]];
                    for (int n = 0; n < h0; ++n)
                        for (int k = 0, kl = 0; k < 3; ++k)
                            for (int l = k; l < 3; ++l, ++kl) {
                                const int nk = hermite.up[n][k];
                                const int nl = hermite.up[n][l];
                                xcc[(n * 6 + kl) * n2 + j] +=
                                    ykk[kl][n] -
                                    g * (yk[l][nk] + yk[k][nl] -
                                         g * y0[hermite.up[nk][l]]);
                            }
                }
            }

            /// One primitive pair AB, after X has been summed over the pairs
            /// CD.  g = a / p and e1 are the ratio and the coefficients of the
            /// pair.  Adds to I.
            template <class T, int la, int lb, int lc, int ld>
            void bra(const T& g, const T* e1, const T* X, T* I)
            {
                using L = Layout<la, lb, lc, ld>;
                constexpr int n2 = L::n2;
                constexpr int size = L::size;
                constexpr const Pattern& pattern1 = patterns.pattern[la][lb];
                const T* const x0 = X + L::x0;
                const T* const xc = X + L::xc;
                const T* const xcc = X + L::xcc;

                for (int i = 0; i < L::n1; ++i) {
                    T pp[6][n2] = {};
                    T pc[9][n2] = {};
                    T rp[9][n2] = {}; // d/dR_k d/dP_l
                    for (int s = pattern1.first[i]; s < pattern1.first[i + 1];
                         ++s) {
                        const int n = pattern1.index[s];
                        const T& e = e1[s];
                        const T* const ek = e1 + pattern1.size + s;
                        const T* const ekk = e1 + 4 * pattern1.size + s;
                        for (int k = 0, kl = 0; k < 3; ++k) {
                            const int nk = hermite.up[n][k];
                            for (int l = k; l < 3; ++l, ++kl)
                                add_scaled<T, n2>(
                                    pp[kl], e, x0 + hermite.up[nk][l] * n2);
                            for (int l = 0; l < 3; ++l)
                                add_scaled<T, n2>(
                                    pc[3 * k + l], e, xc + (nk * 3 + l) * n2);
                        }
                        for (int kl = 0; kl < 6; ++kl)
                            add_scaled<T, n2>(I + L::cc + kl * size + i * n2,
                                              e,
                                              xcc + (n * 6 + kl) * n2);
                        for (int k = 0; k < 3; ++k)
                            for (int l = 0; l < 3; ++l) {
                                const T& e_k = ek[k * pattern1.size];
                                add_scaled<T, n2>(rp[3 * k + l],
                                                  e_k,
                                                  x0 + hermite.up[n][l] * n2);
                                add_scaled<T, n2>(
                                    I + L::ac + (3 * k + l) * size + i * n2,
                                    e_k,
                                    xc + (n * 3 + l) * n2);
                            }
                        for (int kl = 0; kl < 6; ++kl)
                            add_scaled<T, n2>(I + L::aa + kl * size + i * n2,
                                              ekk[kl * pattern1.size],
                                              x0 + n * n2);
                    }

                    // d/dA = g d/dP + d/dR
                    for (int k = 0; k < 3; ++k)
                        for (int l = 0; l < 3; ++l) {
                            const int kl = 3 * k + l;
                            const T* ppkl = pp[symmetric_index[k][l]];
                            T* const ap = I + L::ap + kl * size + i * n2;
                            T* const ac = I + L::ac + kl * size + i * n2;
                            T* const pcs = I + L::pc + kl * size + i * n2;
                            for (int j = 0; j < n2; ++j) {
                                ap[j] += g * ppkl[j] + rp[kl][j];
                                ac[j] += g * pc[kl][j];
                                pcs[j] += pc[kl][j];
                            }
                        }
                    for (int k = 0, kl = 0; k < 3; ++k)
                        for (int l = k; l < 3; ++l, ++kl) {
                            T* const aa = I + L::aa + kl * size + i * n2;
                            T* const pps = I + L::pp + kl * size + i * n2;
                            for (int j = 0; j < n2; ++j) {
                                aa[j] += g * (g * pp[kl][j] + rp[3 * k + l][j] +
                                              rp[3 * l + k][j]);
                                pps[j] += pp[kl][j];
                            }
                        }
                }
            }

            /// The 10 blocks from I, added to h (see eri_hessian).
            /// d/dB = d/dP - d/dA, d/dD = -d/dP - d/dC.
            template <class T, int la, int lb, int lc, int ld>
            void assemble(const T* I, T* h)
            {
                using L = Layout<la, lb, lc, ld>;
                constexpr int size = L::size;
                for (int k = 0; k < 3; ++k)
                    for (int l = 0; l < 3; ++l) {
                        const int kl = 3 * k + l;
                        const int lk = 3 * l + k;
                        const int s = symmetric_index[k][l];
                        auto block = [&](int a, int b) {
                            return h +
                                   (9 * eri_hessian_block(a, b) + kl) * size;
                        };
                        const T* aa = I + L::aa + s * size;
                        const T* pp = I + L::pp + s * size;
                        const T* cc = I + L::cc + s * size;
                        const T* ap = I + L::ap + kl * size;
                        const T* pa = I + L::ap + lk * size;
                        const T* ac = I + L::ac + kl * size;
                        const T* pc = I + L::pc + kl * size;
                        const T* cp = I + L::pc + lk * size;
                        T* haa = block(0, 0);
                        T* hab = block(0, 1);
                        T* hac = block(0, 2);
                        T* had = block(0, 3);
                        T* hbb = block(1, 1);
                        T* hbc = block(1, 2);
                        T* hbd = block(1, 3);
                        T* hcc = block(2, 2);
                        T* hcd = block(2, 3);
                        T* hdd = block(3, 3);
                        for (int i = 0; i < size; ++i) {
                            const T bp = pp[i] - ap[i];
                            const T bc = pc[i] - ac[i];
                            haa[i] += aa[i];
                            hab[i] += ap[i] - aa[i];
                            hac[i] += ac[i];
                            had[i] -= ap[i] + ac[i];
                            hbb[i] += bp - pa[i] + aa[i];
                            hbc[i] += bc;
                            hbd[i] -= bp + bc;
                            hcc[i] += cc[i];
                            hcd[i] -= cp[i] + cc[i];
                            hdd[i] += pp[i] + pc[i] + cp[i] + cc[i];
                        }
                    }
            }

        }
    }
}

#endif
