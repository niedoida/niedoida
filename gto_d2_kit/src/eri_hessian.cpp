/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Second derivatives of the electron repulsion integrals, McMurchie-Davidson
// scheme.
//
// The product of the functions of a primitive pair AB is expanded in Hermite
// Gaussians at P,  ab = sum_n E_n Lambda_n,  n = (t, u, v).  In the variables
// P and R = A - B the derivatives are
//
//     d/dA = (a / p) d/dP + d/dR,    d/dB = d/dP - d/dA,
//
// where d/dP only raises n and d/dR acts only on the coefficients E.  The same
// holds for the pair CD with Q and K = C - D, and d/dQ = -d/dP.  So all the
// blocks of the Hessian follow from the integrals
//
//     sum_nm E_n E_m (-1)^|m| R_{n+m}
//
// over six kinds of operators:  AA, AP, PP, AC, PC, CC (see combine_blocks).
// The pair CD is transformed and contracted first, so that the pair AB is
// transformed once per primitive pair AB, not once per primitive quartet.

#include "gto_d2_kit/eri_hessian.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <numbers>
#include <utility>
#include <vector>

#include "misc_kit/special_functions.hpp"

namespace {
    using niedoida::gto_d2::Shell;
    using niedoida::gto_d2::ShellPair;

    constexpr int max_l = niedoida::gto_d2::eri_hessian_max_l;
    constexpr int max_pair_l = 2 * max_l;
    constexpr int max_order = 2 * max_pair_l + 2;

    /// Pairs of primitives with the factor below exp(-max_exponent) = 9e-27 are
    /// left out.
    constexpr double max_exponent = 60;

    /// Number of Hermite Gaussians up to the given order.
    constexpr int no_hermite(int order)
    {
        return (order + 1) * (order + 2) * (order + 3) / 6;
    }

    /// Hermite Gaussians are sorted by their order.
    constexpr int hermite_index(int t, int u, int v)
    {
        return no_hermite(t + u + v - 1) + (u + v) * (u + v + 1) / 2 + v;
    }

    /// xx, xy, xz, yy, yz, zz
    constexpr int symmetric_index[3][3] = {{0, 1, 2}, {1, 3, 4}, {2, 4, 5}};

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
                        step[i].lower = hermite_index(low[0], low[1], low[2]);
                        step[i].factor = factor;
                        if (factor > 0) {
                            --low[axis];
                            step[i].lower2 =
                                hermite_index(low[0], low[1], low[2]);
                        }
                    }
            for (int i = 0; i < no_hermite(max_pair_l); ++i) {
                sign[i] = (n[i][0] + n[i][1] + n[i][2]) % 2 == 0 ? 1 : -1;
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

    /// R_n^(0) for n up to the given order from f[m] = (-2 alpha)^m F_m.
    template <int order>
    void hermite_integrals(const double* f, const double* r, double* out)
    {
        double buffer[2][no_hermite(order)];
        double* upper = buffer[0];
        double* current = buffer[1];
        upper[0] = f[order];
        for (int m = order - 1; m >= 0; --m) {
            if (m == 0)
                current = out;
            current[0] = f[m];
            const int size = no_hermite(order - m);
            for (int i = 1; i < size; ++i) {
                const auto& s = hermite.step[i];
                current[i] = r[s.axis] * upper[s.lower] +
                             s.factor * upper[s.lower2];
            }
            std::swap(upper, current);
        }
    }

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
        {{1, {{1, {1, 0, 0}}}}, {1, {{1, {0, 1, 0}}}}, {1, {{1, {0, 0, 1}}}}},
        {{1, {{sqrt3, {1, 1, 0}}}},
         {1, {{sqrt3, {0, 1, 1}}}},
         {3, {{-0.5, {2, 0, 0}}, {-0.5, {0, 2, 0}}, {1, {0, 0, 2}}}},
         {1, {{sqrt3, {1, 0, 1}}}},
         {2, {{0.5 * sqrt3, {2, 0, 0}}, {-0.5 * sqrt3, {0, 2, 0}}}}}};

    /// Derivatives of the coefficients in R: none, x, y, z, xx, xy, xz, yy, yz,
    /// zz.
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

    /// The coefficients of a product of functions that do not vanish by
    /// symmetry; they are the same for all the derivatives in R.  The
    /// coefficients of the product f are e[kind * size + i], i = first[f], ...,
    /// first[f + 1] - 1, and the i-th one multiplies the Hermite Gaussian
    /// index[i].
    struct Pattern {
        static constexpr int max_functions = (2 * max_l + 1) * (2 * max_l + 1);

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

    /// Coefficients of a pair of primitives and of their derivatives in R;
    /// r0 = R, c0 multiplies all of them.
    void expand(int l1,
                int l2,
                double a,
                double b,
                const std::array<double, 3>& r0,
                double c0,
                double* out)
    {
        const double p = a + b;
        const double ratio = a / p;
        const double h = 0.5 / p;
        const double mu2 = 2 * a * b / p;

        // e1[axis][derivative][i][j][t], without the exponential factor
        double e1[3][3][max_l + 1][max_l + 1][max_pair_l + 2] = {};
        for (int x = 0; x < 3; ++x) {
            const double r = r0[x];
            const double pa = -(1 - ratio) * r;
            const double pb = ratio * r;
            auto& e = e1[x];
            e[0][0][0][0] = 1;
            e[1][0][0][0] = -mu2 * r;
            e[2][0][0][0] = mu2 * (mu2 * r * r - 1);
            // from (i, j) to (i + 1, j) or (i, j + 1); shift is P - A or
            // P - B, slope is its derivative in R
            auto raise = [&](int k, int i, int j, int ii, int jj,
                             double shift, double slope) {
                for (int t = 0; t <= ii + jj; ++t) {
                    double value = shift * e[k][i][j][t] +
                                   (t + 1) * e[k][i][j][t + 1];
                    if (t > 0)
                        value += h * e[k][i][j][t - 1];
                    if (k > 0)
                        value += k * slope * e[k - 1][i][j][t];
                    e[k][ii][jj][t] = value;
                }
            };
            for (int k = 0; k < 3; ++k)
                for (int i = 0; i <= l1; ++i) {
                    if (i > 0)
                        raise(k, i - 1, 0, i, 0, pa, -(1 - ratio));
                    for (int j = 1; j <= l2; ++j)
                        raise(k, i, j - 1, i, j, pb, ratio);
                }
        }

        const Pattern& pattern = patterns.pattern[l1][l2];
        const int n2 = 2 * l2 + 1;
        for (int kind = 0; kind < no_kinds; ++kind, out += pattern.size)
            for (int f = 0; f < (2 * l1 + 1) * n2; ++f) {
                double sum[no_hermite(max_pair_l)] = {};
                const Function& g1 = functions[l1][f / n2];
                const Function& g2 = functions[l2][f % n2];
                for (int m1 = 0; m1 < g1.size; ++m1)
                    for (int m2 = 0; m2 < g2.size; ++m2) {
                        const Monomial& q1 = g1.monomials[m1];
                        const Monomial& q2 = g2.monomials[m2];
                        const double* ex[3];
                        int top[3];
                        for (int x = 0; x < 3; ++x) {
                            ex[x] = e1[x][kinds[kind][x]][q1.power[x]]
                                      [q2.power[x]];
                            top[x] = q1.power[x] + q2.power[x];
                        }
                        const double c = c0 * q1.c * q2.c;
                        for (int t = 0; t <= top[0]; ++t)
                            for (int u = 0; u <= top[1]; ++u)
                                for (int v = 0; v <= top[2]; ++v)
                                    sum[hermite_index(t, u, v)] +=
                                        c * ex[0][t] * ex[1][u] * ex[2][v];
                    }
                for (int i = pattern.first[f]; i < pattern.first[f + 1]; ++i)
                    out[i] = sum[pattern.index[i]];
            }
    }

    /// The integrals that differ in the operators only: the second index
    /// counts components.  P is the derivative in P.
    template <int n1, int n2>
    struct Integrals {
        double aa[6][n1][n2];
        double ap[9][n1][n2];
        double pp[6][n1][n2];
        double ac[9][n1][n2];
        double pc[9][n1][n2];
        double cc[6][n1][n2];
    };

    template <int n>
    inline void add_scaled(double* NIEDOIDA_RESTRICT y,
                           double a,
                           const double* NIEDOIDA_RESTRICT x)
    {
        for (int i = 0; i < n; ++i)
            y[i] += a * x[i];
    }

    /// l1, l2: angular momenta of the pairs, n1, n2: numbers of their products
    template <int l1, int n1, int l2, int n2>
    void calculate(const ShellPair& ab, const ShellPair& cd, double* h)
    {
        constexpr int order = l1 + l2 + 2;
        constexpr int h0 = no_hermite(l1);
        constexpr int h1 = no_hermite(l1 + 1);
        constexpr int h2 = no_hermite(l1 + 2);
        constexpr int size2 = no_hermite(l2);

        const Pattern& pattern1 = patterns.pattern[ab.l1()][ab.l2()];
        const Pattern& pattern2 = patterns.pattern[cd.l1()][cd.l2()];

        Integrals<n1, n2> integrals{};

        for (std::size_t iab = 0; iab < ab.primitives().size(); ++iab) {
            const ShellPair::Primitive& bra = ab.primitives()[iab];
            const double* const e1 = ab.coefficients(iab);

            // Hermite functions n at P | functions of CD contracted with the
            // operators 1, C and CC
            double x0[h2][n2] = {};
            double xc[h1][3][n2] = {};
            double xcc[h0][6][n2] = {};

            for (std::size_t icd = 0; icd < cd.primitives().size(); ++icd) {
                const ShellPair::Primitive& ket = cd.primitives()[icd];
                const double* const e2 = cd.coefficients(icd);
                const double p = bra.p;
                const double q = ket.p;
                const double alpha = p * q / (p + q);
                const double r[3] = {bra.center[0] - ket.center[0],
                                     bra.center[1] - ket.center[1],
                                     bra.center[2] - ket.center[2]};
                // the factor 1 / (p q) is in the coefficients of the pairs
                const double factor =
                    2 * std::numbers::pi * std::numbers::pi *
                    std::numbers::inv_sqrtpi * std::numbers::pi /
                    std::sqrt(p + q);
                double f[order + 1];
                niedoida::misc::fast_boys.generalized_boys(
                    order,
                    alpha * (r[0] * r[0] + r[1] * r[1] + r[2] * r[2]),
                    factor,
                    f);
                double power = 1;
                for (int m = 1; m <= order; ++m)
                    f[m] *= (power *= -2 * alpha);

                double rn[no_hermite(order)];
                hermite_integrals<order>(f, r, rn);

                double shifted[size2][h2];
                for (int m = 0; m < size2; ++m)
                    for (int n = 0; n < h2; ++n)
                        shifted[m][n] = hermite.sign[m] * rn[hermite.sum[m][n]];

                const double g = ket.ratio;
                for (int j = 0; j < n2; ++j) {
                    double y0[h2] = {};
                    double yk[3][h1] = {};
                    double ykk[6][h0] = {};
                    for (int i = pattern2.first[j]; i < pattern2.first[j + 1];
                         ++i) {
                        const double* const s = shifted[pattern2.index[i]];
                        const double* e = e2 + i;
                        add_scaled<h2>(y0, *e, s);
                        for (int k = 0; k < 3; ++k)
                            add_scaled<h1>(yk[k], *(e += pattern2.size), s);
                        for (int k = 0; k < 6; ++k)
                            add_scaled<h0>(ykk[k], *(e += pattern2.size), s);
                    }

                    // d/dC = -g d/dP + d/dK
                    for (int n = 0; n < h2; ++n)
                        x0[n][j] += y0[n];
                    for (int n = 0; n < h1; ++n)
                        for (int k = 0; k < 3; ++k)
                            xc[n][k][j] +=
                                yk[k][n] - g * y0[hermite.up[n][k]];
                    for (int n = 0; n < h0; ++n)
                        for (int k = 0, kl = 0; k < 3; ++k)
                            for (int l = k; l < 3; ++l, ++kl) {
                                const int nk = hermite.up[n][k];
                                const int nl = hermite.up[n][l];
                                xcc[n][kl][j] +=
                                    ykk[kl][n] -
                                    g * (yk[l][nk] + yk[k][nl] -
                                         g * y0[hermite.up[nk][l]]);
                            }
                }
            }

            const double g = bra.ratio;
            for (int i = 0; i < n1; ++i) {
                double pp[6][n2] = {};
                double pc[9][n2] = {};
                double rp[9][n2] = {}; // d/dR_k d/dP_l
                for (int s = pattern1.first[i]; s < pattern1.first[i + 1]; ++s) {
                    const int n = pattern1.index[s];
                    const double e = e1[s];
                    const double* const ek = e1 + pattern1.size + s;
                    const double* const ekk = e1 + 4 * pattern1.size + s;
                    for (int k = 0, kl = 0; k < 3; ++k) {
                        const int nk = hermite.up[n][k];
                        for (int l = k; l < 3; ++l, ++kl)
                            add_scaled<n2>(pp[kl], e, x0[hermite.up[nk][l]]);
                        for (int l = 0; l < 3; ++l)
                            add_scaled<n2>(pc[3 * k + l], e, xc[nk][l]);
                    }
                    for (int kl = 0; kl < 6; ++kl)
                        add_scaled<n2>(integrals.cc[kl][i], e, xcc[n][kl]);
                    for (int k = 0; k < 3; ++k)
                        for (int l = 0; l < 3; ++l) {
                            add_scaled<n2>(rp[3 * k + l], ek[k * pattern1.size],
                                           x0[hermite.up[n][l]]);
                            add_scaled<n2>(integrals.ac[3 * k + l][i],
                                           ek[k * pattern1.size], xc[n][l]);
                        }
                    for (int kl = 0; kl < 6; ++kl)
                        add_scaled<n2>(integrals.aa[kl][i],
                                       ekk[kl * pattern1.size], x0[n]);
                }

                // d/dA = g d/dP + d/dR
                for (int k = 0; k < 3; ++k)
                    for (int l = 0; l < 3; ++l) {
                        const int kl = 3 * k + l;
                        const double* ppkl = pp[symmetric_index[k][l]];
                        for (int j = 0; j < n2; ++j) {
                            integrals.ap[kl][i][j] += g * ppkl[j] + rp[kl][j];
                            integrals.ac[kl][i][j] += g * pc[kl][j];
                            integrals.pc[kl][i][j] += pc[kl][j];
                        }
                    }
                for (int k = 0, kl = 0; k < 3; ++k)
                    for (int l = k; l < 3; ++l, ++kl)
                        for (int j = 0; j < n2; ++j) {
                            integrals.aa[kl][i][j] +=
                                g * (g * pp[kl][j] + rp[3 * k + l][j] +
                                     rp[3 * l + k][j]);
                            integrals.pp[kl][i][j] += pp[kl][j];
                        }
            }
        }

        // d/dB = d/dP - d/dA, d/dD = -d/dP - d/dC
        constexpr int size = n1 * n2;
        using niedoida::gto_d2::eri_hessian_block;
        for (int k = 0; k < 3; ++k)
            for (int l = 0; l < 3; ++l) {
                const int kl = 3 * k + l;
                const int lk = 3 * l + k;
                const int s = symmetric_index[k][l];
                auto block = [&](int a, int b) {
                    return h + (9 * eri_hessian_block(a, b) + kl) * size;
                };
                const double* aa = &integrals.aa[s][0][0];
                const double* pp = &integrals.pp[s][0][0];
                const double* cc = &integrals.cc[s][0][0];
                const double* ap = &integrals.ap[kl][0][0];
                const double* pa = &integrals.ap[lk][0][0];
                const double* ac = &integrals.ac[kl][0][0];
                const double* pc = &integrals.pc[kl][0][0];
                const double* cp = &integrals.pc[lk][0][0];
                double* haa = block(0, 0);
                double* hab = block(0, 1);
                double* hac = block(0, 2);
                double* had = block(0, 3);
                double* hbb = block(1, 1);
                double* hbc = block(1, 2);
                double* hbd = block(1, 3);
                double* hcc = block(2, 2);
                double* hcd = block(2, 3);
                double* hdd = block(3, 3);
                for (int i = 0; i < size; ++i) {
                    const double bp = pp[i] - ap[i];
                    const double bc = pc[i] - ac[i];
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

    using Calculate = void (*)(const ShellPair&, const ShellPair&, double*);

    template <int l1, int l2, int l3, int l4>
    constexpr Calculate calculate_ptr =
        calculate<l1 + l2,
                  (2 * l1 + 1) * (2 * l2 + 1),
                  l3 + l4,
                  (2 * l3 + 1) * (2 * l4 + 1)>;

    constexpr int no_l = max_l + 1;

    template <int... i>
    constexpr std::array<Calculate, sizeof...(i)>
    make_table(std::integer_sequence<int, i...>)
    {
        return {calculate_ptr<i / (no_l * no_l * no_l),
                              i / (no_l * no_l) % no_l,
                              i / no_l % no_l,
                              i % no_l>...};
    }

    constexpr auto table =
        make_table(std::make_integer_sequence<int, no_l * no_l * no_l * no_l>());
}

namespace niedoida {
    namespace gto_d2 {
        ShellPair::ShellPair(const Shell& a, const Shell& b) :
            _l1(a.l), _l2(b.l)
        {
            assert(std::max(a.l, b.l) <= eri_hessian_max_l);

            _stride = no_kinds * patterns.pattern[_l1][_l2].size;

            std::array<double, 3> r;
            for (int x = 0; x < 3; ++x)
                r[x] = a.center[x] - b.center[x];
            const double r2 = r[0] * r[0] + r[1] * r[1] + r[2] * r[2];

            const std::size_t no_primitives = a.no_primitives * b.no_primitives;
            _primitives.reserve(no_primitives);
            _coefficients.reserve(no_primitives * _stride);
            for (std::size_t i = 0; i < a.no_primitives; ++i)
                for (std::size_t j = 0; j < b.no_primitives; ++j) {
                    const double p = a.exps[i] + b.exps[j];
                    const double ratio = a.exps[i] / p;
                    const double exponent = ratio * b.exps[j] * r2;
                    if (exponent > max_exponent)
                        continue;

                    Primitive primitive{p, ratio, {}};
                    for (int x = 0; x < 3; ++x)
                        primitive.center[x] = b.center[x] + ratio * r[x];
                    _primitives.push_back(primitive);

                    _coefficients.resize(_coefficients.size() + _stride);
                    expand(_l1,
                           _l2,
                           a.exps[i],
                           b.exps[j],
                           r,
                           a.coeffs[i] * b.coeffs[j] * std::exp(-exponent) / p,
                           _coefficients.data() + _coefficients.size() - _stride);
                }
        }

        void eri_hessian(const ShellPair& ab, const ShellPair& cd, double* h)
        {
            table[((ab.l1() * no_l + ab.l2()) * no_l + cd.l1()) * no_l +
                  cd.l2()](ab, cd, h);
        }
    }
}
