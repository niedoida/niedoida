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
// over six kinds of operators:  AA, AP, PP, AC, PC, CC (see
// eri_hessian_stages.hpp).
// The pair CD is transformed and contracted first, so that the pair AB is
// transformed once per primitive pair AB, not once per primitive quartet.
//
// The three stages (eri_hessian_stages.hpp) are templates on the angular
// momenta of the shells.  For the quartets where it is faster, they are
// replaced by the same stages written out as straight-line code
// (eri_hessian_unrolled_*.cpp, made by tools/eri_hessian_generator.cpp).

#include "gto_d2_kit/eri_hessian.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <numbers>
#include <type_traits>
#include <utility>
#include <vector>

#include "misc_kit/special_functions.hpp"

#include "eri_hessian_stages.hpp"
#include "eri_hessian_unrolled.hpp"

namespace {
    using niedoida::gto_d2::Shell;
    using niedoida::gto_d2::ShellPair;
    using namespace niedoida::gto_d2::eri_hessian_stages;
    namespace eri_hessian_stages = niedoida::gto_d2::eri_hessian_stages;

    /// Pairs of primitives with the factor below exp(-max_exponent) = 9e-27 are
    /// left out.
    constexpr double max_exponent = 60;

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
            auto raise = [&](int k,
                             int i,
                             int j,
                             int ii,
                             int jj,
                             double shift,
                             double slope) {
                for (int t = 0; t <= ii + jj; ++t) {
                    double value =
                        shift * e[k][i][j][t] + (t + 1) * e[k][i][j][t + 1];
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
                            ex[x] =
                                e1[x][kinds[kind][x]][q1.power[x]][q2.power[x]];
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

    /// The stages as templates (loops).
    template <int la, int lb, int lc, int ld> struct TemplateStages {
        static void ket(const double* f,
                        double alpha,
                        const double* r,
                        double g,
                        const double* e2,
                        double* X)
        {
            eri_hessian_stages::ket<double, la, lb, lc, ld>(
                f, alpha, r, g, e2, X);
        }

        static void bra(double g, const double* e1, const double* X, double* I)
        {
            eri_hessian_stages::bra<double, la, lb, lc, ld>(g, e1, X, I);
        }

        static void assemble(const double* I, double* h)
        {
            eri_hessian_stages::assemble<double, la, lb, lc, ld>(I, h);
        }
    };

    template <int la, int lb, int lc, int ld>
    using Stages = std::conditional_t<
        niedoida::gto_d2::eri_hessian_unrolled::Stages<la, lb, lc, ld>::
            available,
        niedoida::gto_d2::eri_hessian_unrolled::Stages<la, lb, lc, ld>,
        TemplateStages<la, lb, lc, ld>>;

    template <int la, int lb, int lc, int ld>
    void calculate(const ShellPair& ab, const ShellPair& cd, double* h)
    {
        using L = Layout<la, lb, lc, ld>;
        using S = Stages<la, lb, lc, ld>;

        double I[L::no_i] = {};
        for (std::size_t iab = 0; iab < ab.primitives().size(); ++iab) {
            const ShellPair::Primitive& bra = ab.primitives()[iab];
            double X[L::no_x] = {};
            for (std::size_t icd = 0; icd < cd.primitives().size(); ++icd) {
                const ShellPair::Primitive& ket = cd.primitives()[icd];
                const double p = bra.p;
                const double q = ket.p;
                const double alpha = p * q / (p + q);
                const double r[3] = {bra.center[0] - ket.center[0],
                                     bra.center[1] - ket.center[1],
                                     bra.center[2] - ket.center[2]};
                // the factor 1 / (p q) is in the coefficients of the pairs
                const double factor = 2 * std::numbers::pi * std::numbers::pi *
                                      std::numbers::inv_sqrtpi *
                                      std::numbers::pi / std::sqrt(p + q);
                double f[L::order + 1];
                niedoida::misc::fast_boys.generalized_boys(
                    L::order,
                    alpha * (r[0] * r[0] + r[1] * r[1] + r[2] * r[2]),
                    factor,
                    f);
                S::ket(f, alpha, r, ket.ratio, cd.coefficients(icd), X);
            }
            S::bra(bra.ratio, ab.coefficients(iab), X, I);
        }
        S::assemble(I, h);
    }

    using Calculate = void (*)(const ShellPair&, const ShellPair&, double*);

    template <int l1, int l2, int l3, int l4>
    constexpr Calculate calculate_ptr = calculate<l1, l2, l3, l4>;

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

    constexpr auto table = make_table(
        std::make_integer_sequence<int, no_l * no_l * no_l * no_l>());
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
                           _coefficients.data() + _coefficients.size() -
                               _stride);
                }
        }

        void eri_hessian(const ShellPair& ab, const ShellPair& cd, double* h)
        {
            table[((ab.l1() * no_l + ab.l2()) * no_l + cd.l1()) * no_l +
                  cd.l2()](ab, cd, h);
        }
    }
}
