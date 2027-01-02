/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/eri_gradient.hpp"
#include "eri_gradient_general.hpp"
#include "eri_gradient_kernels.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
    using namespace niedoida::gto_d1::eri_gradient_kernels;

    unsigned pair_index(unsigned la, unsigned lb) { return la * (la + 1) / 2 + lb; }

    unsigned no_cartesian(unsigned l) { return (l + 1) * (l + 2) / 2; }

    // the generated classes by the pair indices of bra and ket, and the
    // largest sizes of the buffers
    struct Table {
        const Class* c[6][6] = {};
        std::size_t max_sum[4] = {};
        std::size_t max_cartesian = 0;

        Table()
        {
            for (std::size_t i = 0; i < no_classes; ++i) {
                const Class& k = classes[i];
                c[pair_index(k.l[0], k.l[1])][pair_index(k.l[2], k.l[3])] = &k;
                std::size_t n = 1;
                for (int j = 0; j < 4; ++j) {
                    max_sum[j] = std::max<std::size_t>(max_sum[j], k.sizes[j]);
                    n *= no_cartesian(k.l[j]);
                }
                max_cartesian = std::max(max_cartesian, n);
            }
        }
    };

    const Table& table()
    {
        static const Table t;
        return t;
    }

    // The rows of the transformation of d functions from Cartesian to
    // spherical (as in gto_kit: the Cartesian functions in the order xx,
    // xy, xz, yy, yz, zz, the spherical ones m = -2 to 2), as lists of
    // (column, coefficient).
    struct Term {
        unsigned c;
        double v;
    };
    struct Row {
        unsigned n;
        Term t[3];
    };
    const double s3 = std::sqrt(3.0);
    const Row d_rows[5] = {{1, {{1, s3}}},
                           {1, {{4, s3}}},
                           {3, {{0, -0.5}, {3, -0.5}, {5, 1.0}}},
                           {1, {{2, s3}}},
                           {2, {{0, s3 / 2}, {3, -s3 / 2}}}};

    // x[before][6][after] -> y[before][5][after], d functions
    void d_to_spherical(std::size_t before, std::size_t after, const double* x, double* y)
    {
        for (std::size_t i = 0; i < before; ++i)
            for (unsigned s = 0; s < 5; ++s) {
                const Row& r = d_rows[s];
                double* const ys = y + (i * 5 + s) * after;
                const double* const x0 = x + (i * 6 + r.t[0].c) * after;
                const double v0 = r.t[0].v;
                if (r.n == 1)
                    for (std::size_t j = 0; j < after; ++j)
                        ys[j] = v0 * x0[j];
                else if (r.n == 2) {
                    const double* const x1 = x + (i * 6 + r.t[1].c) * after;
                    const double v1 = r.t[1].v;
                    for (std::size_t j = 0; j < after; ++j)
                        ys[j] = v0 * x0[j] + v1 * x1[j];
                }
                else {
                    const double* const x1 = x + (i * 6 + r.t[1].c) * after;
                    const double* const x2 = x + (i * 6 + r.t[2].c) * after;
                    const double v1 = r.t[1].v;
                    const double v2 = r.t[2].v;
                    for (std::size_t j = 0; j < after; ++j)
                        ys[j] = v0 * x0[j] + v1 * x1[j] + v2 * x2[j];
                }
            }
    }
}

namespace niedoida::gto_d1 {
    static_assert(EriGradient::max_l == general_max_l);

    namespace {
        // the highest angular momentum of the generated kernels, and of the
        // spherical transformation above
        constexpr unsigned generated_max_l = 2;
    }

    EriGradient::~EriGradient() = default;

    EriGradient::EriGradient() :
        m_class(nullptr),
        m_general(std::make_unique<GeneralEriGradient>()),
        m_perm{0, 1, 2, 3},
        m_r{},
        m_n(0)
    {
        const Table& t = table();
        for (int j = 0; j < 4; ++j)
            m_w[j].resize(t.max_sum[j]);
        m_gc.resize(9 * t.max_cartesian);
        m_a.resize(t.max_cartesian);
        m_b.resize(t.max_cartesian);
        m_gs.resize(12 * t.max_cartesian);
    }

    void EriGradient::start(unsigned la, unsigned lb, unsigned lc, unsigned ld,
                            const double* A, const double* B, const double* C, const double* D)
    {
        if (std::max({la, lb, lc, ld}) > max_l)
            throw std::invalid_argument(
                "gto_d1::EriGradient: angular momentum above gto_d1_kit's limit");

        if (std::max({la, lb, lc, ld}) > generated_max_l) {
            m_class = nullptr;
            m_n = std::size_t(2 * la + 1) * (2 * lb + 1) * (2 * lc + 1) * (2 * ld + 1);
            m_general->start(la, lb, lc, ld, A, B, C, D);
            return;
        }

        // the canonical order of the centres
        const unsigned l[4] = {la, lb, lc, ld};
        unsigned p[4] = {0, 1, 2, 3};
        if (la < lb)
            std::swap(p[0], p[1]);
        if (lc < ld)
            std::swap(p[2], p[3]);
        if (pair_index(l[p[0]], l[p[1]]) < pair_index(l[p[2]], l[p[3]])) {
            std::swap(p[0], p[2]);
            std::swap(p[1], p[3]);
        }

        const double* const r[4] = {A, B, C, D};
        m_n = 1;
        for (int k = 0; k < 4; ++k) {
            m_perm[k] = p[k];
            m_r[k] = r[p[k]];
            m_n *= 2 * l[k] + 1;
        }
        const Class* const c =
            table().c[pair_index(l[p[0]], l[p[1]])][pair_index(l[p[2]], l[p[3]])];
        m_class = c;
        for (int j = 0; j < 4; ++j)
            std::fill_n(m_w[j].begin(), c->sizes[j], 0.0);
    }

    void EriGradient::add(double ae, double be, double ce, double de, const double* bs)
    {
        if (m_class == nullptr) {
            m_general->add(ae, be, ce, de, bs);
            return;
        }
        const double e[4] = {ae, be, ce, de};
        static_cast<const Class*>(m_class)->prim(
            e[m_perm[0]], m_r[0], e[m_perm[1]], m_r[1], e[m_perm[2]], m_r[2],
            e[m_perm[3]], m_r[3], bs, m_w[0].data(), m_w[1].data(), m_w[2].data(), m_w[3].data());
    }

    void EriGradient::get(double* const g)
    {
        if (m_class == nullptr) {
            m_general->get(g);
            return;
        }
        const Class& k = *static_cast<const Class*>(m_class);
        const unsigned implicit = k.cont(m_r[0], m_r[1], m_r[2], m_r[3], m_w[0].data(),
                                         m_w[1].data(), m_w[2].data(), m_w[3].data(), m_gc.data());

        std::size_t dc[4], ds[4], nc = 1, ns = 1;
        for (int j = 0; j < 4; ++j) {
            dc[j] = no_cartesian(k.l[j]);
            ds[j] = 2 * k.l[j] + 1;
            nc *= dc[j];
            ns *= ds[j];
        }

        // the spherical derivatives in the canonical order:
        // gs[(centre * 3 + i) * ns + index]
        double* const gs = m_gs.data();
        std::fill_n(gs + implicit * 3 * ns, 3 * ns, 0.0);
        for (unsigned centre = 0, slot = 0; centre < 4; ++centre) {
            if (centre == implicit)
                continue;
            for (unsigned i = 0; i < 3; ++i) {
                const double* x = m_gc.data() + (slot * 3 + i) * nc;
                double* y = m_a.data();
                std::size_t dims[4] = {dc[0], dc[1], dc[2], dc[3]};
                for (int j = 3; j >= 0; --j) {
                    if (k.l[j] < 2) // s and p: the same functions
                        continue;
                    std::size_t before = 1, after = 1;
                    for (int m = 0; m < j; ++m)
                        before *= dims[m];
                    for (int m = j + 1; m < 4; ++m)
                        after *= dims[m];
                    d_to_spherical(before, after, x, y);
                    dims[j] = ds[j];
                    x = y;
                    y = (y == m_a.data()) ? m_b.data() : m_a.data();
                }
                double* const out = gs + (centre * 3 + i) * ns;
                double* const sum = gs + (implicit * 3 + i) * ns;
                for (std::size_t j = 0; j < ns; ++j) {
                    out[j] = x[j];
                    sum[j] -= x[j];
                }
            }
            ++slot;
        }

        // the caller's order
        const unsigned* const p = m_perm;
        if (p[0] == 0 && p[1] == 1 && p[2] == 2 && p[3] == 3) {
            std::copy_n(gs, 12 * ns, g);
            return;
        }
        // the dimensions of the caller's indices and their strides in gs
        std::size_t d[4], stride[4], cs[4];
        cs[3] = 1;
        for (int j = 2; j >= 0; --j)
            cs[j] = cs[j + 1] * ds[j + 1];
        for (int j = 0; j < 4; ++j) {
            d[p[j]] = ds[j];
            stride[p[j]] = cs[j];
        }
        for (unsigned centre = 0; centre < 4; ++centre)
            for (unsigned i = 0; i < 3; ++i) {
                const double* const src = gs + (centre * 3 + i) * ns;
                double* dst = g + (p[centre] * 3 + i) * ns;
                for (std::size_t a = 0; a < d[0]; ++a)
                    for (std::size_t b = 0; b < d[1]; ++b)
                        for (std::size_t c = 0; c < d[2]; ++c) {
                            const double* const s =
                                src + a * stride[0] + b * stride[1] + c * stride[2];
                            for (std::size_t e = 0; e < d[3]; ++e)
                                *dst++ = s[e * stride[3]];
                        }
            }
    }
}
