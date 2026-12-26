/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "half_transformation.hpp"

#include <algorithm>
#include <utility>

namespace niedoida {
    namespace posthf {

        namespace {
            // Large enough for fast matrix products, small enough for the
            // integrals of a tile to stay in the cache and for many tiles
            // of a large molecule to be empty
            constexpr std::size_t TILE_SIZE = 48;

            typedef Eigen::Map<Eigen::MatrixXd, 0, Eigen::OuterStride<>>
                StridedMap;
        }

        KetSpace::KetSpace(const core::BasisSetInfo& bsi,
                           const SymmetryOrbitals& sos,
                           std::vector<Kind> kinds) :
            m_bsi(bsi),
            m_sos(sos),
            m_kinds(std::move(kinds)),
            m_offsets(1, 0),
            m_max_tile_size(0)
        {
            for (std::size_t P = 0; P < bsi.m_no_shells; ++P) {
                const std::size_t p0 = bsi.m_first_contraction_in_shell[P];
                if (m_first_ao.empty() ||
                    p0 + bsi.m_shell_sizes[P] > m_first_ao.back() + TILE_SIZE)
                    m_first_ao.push_back(p0);
                m_tile.push_back(m_first_ao.size() - 1);
            }
            m_first_ao.push_back(bsi.m_no_contractions);
            for (std::size_t t = 0; t + 1 < m_first_ao.size(); ++t)
                m_max_tile_size = std::max(m_max_tile_size,
                                           m_first_ao[t + 1] - m_first_ao[t]);

            std::size_t no_i = 0;
            for (const Kind& k : m_kinds) {
                m_offsets.push_back(m_offsets.back() + k.no_i() * k.no_a());
                no_i += k.no_i();
            }

            m_C_occupied.resize(no_i, bsi.m_no_contractions);
            std::size_t row = 0;
            for (const Kind& k : m_kinds) {
                m_C_occupied.middleRows(row, k.no_i()) =
                    occupied_in_aos(*k.orbitals, sos)
                        .middleCols(k.first_i, k.no_i())
                        .transpose();
                row += k.no_i();

                const Range& virt = k.orbitals->virtuals;
                m_C_virtual.emplace_back();
                for (std::size_t g = 0; g < virt.no_irreps(); ++g)
                    m_C_virtual.back().push_back(
                        k.orbitals->C[g].rightCols(virt.size(g)).transpose());
            }
        }

        KetTransformer::KetTransformer(const KetSpace& space,
                                       std::size_t max_no_x) :
            m_space(space),
            m_x(nullptr),
            m_empty(true),
            m_g(max_no_x * space.m_max_tile_size * space.m_max_tile_size, 0.0),
            m_tile_q(0),
            m_tile_s(0),
            m_filled(false),
            m_half(max_no_x)
        {
        }

        void KetTransformer::start(const std::vector<std::size_t>& x)
        {
            m_x = &x;
            m_empty = true;
            m_filled = false;
            for (std::size_t n = 0; n < x.size(); ++n)
                m_half[n].setZero(m_space.m_C_occupied.rows(),
                                  m_space.m_C_occupied.cols());
        }

        void KetTransformer::add(unsigned Q, unsigned S, const double* g)
        {
            const core::BasisSetInfo& bsi = m_space.m_bsi;
            const std::size_t tile_q = m_space.m_tile[Q];
            const std::size_t tile_s = m_space.m_tile[S];
            if (m_filled && (tile_q != m_tile_q || tile_s != m_tile_s))
                flush();
            m_tile_q = tile_q;
            m_tile_s = tile_s;

            const std::size_t first_q = m_space.m_first_ao[tile_q];
            const std::size_t first_s = m_space.m_first_ao[tile_s];
            const std::size_t dim_q = m_space.m_first_ao[tile_q + 1] - first_q;
            const std::size_t dim_s = m_space.m_first_ao[tile_s + 1] - first_s;
            if (!m_filled)
                std::fill_n(m_g.begin(), m_x->size() * dim_q * dim_s, 0.0);
            m_filled = true;
            m_empty = false;

            const std::size_t q0 =
                bsi.m_first_contraction_in_shell[Q] - first_q;
            const std::size_t s0 =
                bsi.m_first_contraction_in_shell[S] - first_s;
            const std::size_t no_q = bsi.m_shell_sizes[Q];
            const std::size_t no_s = bsi.m_shell_sizes[S];
            // a pair of different shells of a tile stands for (q,s) and (s,q)
            const bool twice = tile_q == tile_s && Q != S;
            for (std::size_t n = 0; n < m_x->size(); ++n) {
                const double* from = g + (*m_x)[n] * no_q * no_s;
                double* to = m_g.data() + n * dim_q * dim_s;
                for (std::size_t q = q0; q < q0 + no_q; ++q)
                    for (std::size_t s = s0; s < s0 + no_s; ++s) {
                        to[q * dim_s + s] = *from;
                        if (twice)
                            to[s * dim_s + q] = *from;
                        ++from;
                    }
            }
        }

        void KetTransformer::flush()
        {
            const std::size_t q0 = m_space.m_first_ao[m_tile_q];
            const std::size_t s0 = m_space.m_first_ao[m_tile_s];
            const std::size_t dim_q = m_space.m_first_ao[m_tile_q + 1] - q0;
            const std::size_t dim_s = m_space.m_first_ao[m_tile_s + 1] - s0;
            const Eigen::MatrixXd& C = m_space.m_C_occupied;
            for (std::size_t x = 0; x < m_x->size(); ++x) {
                const Eigen::Map<const Eigen::MatrixXd> g(
                    m_g.data() + x * dim_q * dim_s, dim_s, dim_q);
                m_half[x].middleCols(q0, dim_q).noalias() +=
                    C.middleCols(s0, dim_s) * g;
                if (m_tile_q != m_tile_s)
                    m_half[x].middleCols(s0, dim_s).noalias() +=
                        C.middleCols(q0, dim_q) * g.transpose();
            }
            m_filled = false;
        }

        void KetTransformer::finish(double* y, std::size_t ldy)
        {
            if (m_filled)
                flush();
            const SymmetryOrbitals& sos = m_space.m_sos;
            for (std::size_t x = 0; x < m_x->size(); ++x) {
                const bool symmetry = sos.no_irreps() > 1;
                if (symmetry)
                    sos.transform(m_half[x], m_half_so);
                const Eigen::MatrixXd& half = symmetry ? m_half_so : m_half[x];

                std::size_t row = 0;
                for (std::size_t k = 0; k < m_space.m_kinds.size(); ++k) {
                    const KetSpace::Kind& kind = m_space.m_kinds[k];
                    const Range& virt = kind.orbitals->virtuals;
                    if (kind.no_i() == 0)
                        continue;
                    for (std::size_t g = 0; g < virt.no_irreps(); ++g) {
                        if (virt.size(g) == 0)
                            continue;
                        StridedMap(y + x * ldy + m_space.m_offsets[k] +
                                       virt.offset(g),
                                   virt.size(g),
                                   kind.no_i(),
                                   Eigen::OuterStride<>(kind.no_a()))
                            .noalias() = m_space.m_C_virtual[k][g] *
                                         half.block(row,
                                                    sos.offset(g),
                                                    kind.no_i(),
                                                    sos.size(g))
                                             .transpose();
                    }
                    row += kind.no_i();
                }
            }
        }
    }
}
