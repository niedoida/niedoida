/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_SHELL_QUARTET_BLOCKS_HPP
#define NIEDOIDA_CORE_KIT_SHELL_QUARTET_BLOCKS_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace core {

        // What a shell quartet (IJ|KL) adds to the derivatives of the J
        // matrix, the K matrix or both, each a tensor with a slice for each
        // of the coordinates x, y and z, gathered in blocks: block (p, q)
        // holds the elements whose row is a function of shell p and whose
        // column is a function of shell q, p and q being 0, 1, 2 and 3 for
        // I, J, K and L.  A task of for_each_shell_quartet
        // (core_kit/parallel_shell_quartets.hpp) adds up a quartet's
        // contributions here, and holds the mutex of a derivative only to
        // add the blocks to it.
        //
        // The blocks are those of a matrix for each slice whose rows and
        // columns are the functions of I, J, K and L in turn (of a shell
        // twice if it is two of them), so that all the elements are at one
        // stride.  Only the blocks are ever written to, and add_to makes
        // them zero again, so that reset need not.
        class ShellQuartetBlocks {
        public:
            using Blocks = std::vector<std::pair<std::size_t, std::size_t>>;

            // the blocks (I, J), (J, I), (K, L) and (L, K) that J gets
            static const Blocks& coulomb()
            {
                static const Blocks blocks{{0, 1}, {1, 0}, {2, 3}, {3, 2}};
                return blocks;
            }

            // the blocks (I, K), (K, I), (I, L), (L, I), (J, K), (K, J),
            // (J, L) and (L, J) that K gets
            static const Blocks& exchange()
            {
                static const Blocks blocks{{0, 2}, {2, 0}, {0, 3}, {3, 0},
                                           {1, 2}, {2, 1}, {1, 3}, {3, 1}};
                return blocks;
            }

            // the blocks of derivatives m = 0, 1, ... are *blocks[m], and
            // their slices 3 m, 3 m + 1 and 3 m + 2
            explicit ShellQuartetBlocks(std::vector<const Blocks*> blocks)
                : m_blocks(std::move(blocks))
            {
            }

            // the least number of elements nI nJ nK nL of a quartet whose
            // contributions are worth gathering in blocks: those of a
            // smaller quartet, a few, are better added to the derivatives
            // directly (see DerivativeTensors), than written twice
            static constexpr std::size_t min_quartet_size = 9;

            // makes the blocks zero, for shells whose first functions are
            // first[p] and whose numbers of functions are size[p]
            void reset(const std::array<std::size_t, 4>& first,
                       const std::array<std::size_t, 4>& size)
            {
                // blocks of the last quartet not added (after an exception,
                // say) are still to be made zero
                if (m_no_pending != 0)
                    std::fill(m_data.begin(), m_data.end(), 0.0);
                m_no_pending = m_blocks.size();

                m_first = first;
                m_size = size;
                m_n = 0;
                for (std::size_t p = 0; p < 4; ++p) {
                    m_start[p] = m_n;
                    // modulo 2^64: i + m_shift[p] is the row of function i
                    m_shift[p] = m_n - first[p];
                    m_n += size[p];
                }
                if (m_data.size() < 3 * m_blocks.size() * m_n * m_n)
                    m_data.resize(3 * m_blocks.size() * m_n * m_n, 0.0);
            }

            // element (i, j) of slice c, i being a function of shell p and j
            // one of shell q, and (p, q) one of the blocks of the slice's
            // derivative
            double& operator()(std::size_t p, std::size_t q,
                               std::size_t i, std::size_t j, std::size_t c)
            {
                assert(i - m_first[p] < m_size[p] && j - m_first[q] < m_size[q]);
                return m_data[(c * m_n + j + m_shift[q]) * m_n + i + m_shift[p]];
            }

            // adds the blocks of derivative m to d, and makes them zero
            void add_to(la::Tensor3& d, std::size_t m = 0)
            {
                const std::size_t rows = d.dimension(0);
                for (std::size_t c = 0; c < 3; ++c) {
                    double* const s = d.data() + c * rows * d.dimension(1);
                    double* const b = m_data.data() + (3 * m + c) * m_n * m_n;
                    for (const auto& [p, q] : *m_blocks[m])
                        for (std::size_t j = 0; j < m_size[q]; ++j) {
                            double* const to = s + (m_first[q] + j) * rows + m_first[p];
                            double* const from = b + (m_start[q] + j) * m_n + m_start[p];
                            for (std::size_t i = 0; i < m_size[p]; ++i) {
                                to[i] += from[i];
                                from[i] = 0;
                            }
                        }
                }
                --m_no_pending;
            }

        private:
            const std::vector<const Blocks*> m_blocks;
            std::array<std::size_t, 4> m_first{}, m_size{}, m_start{}, m_shift{};
            std::size_t m_n = 0;
            // the number of derivatives whose blocks are not added yet
            std::size_t m_no_pending = 0;
            std::vector<double> m_data;
        };

        // The derivatives themselves, to be added to with the calls of
        // ShellQuartetBlocks: d0 has slices 0, 1 and 2, d1 slices 3, 4 and 5.
        class DerivativeTensors {
        public:
            explicit DerivativeTensors(la::Tensor3& d0) : m_d{&d0, nullptr} {}
            DerivativeTensors(la::Tensor3& d0, la::Tensor3& d1) : m_d{&d0, &d1} {}

            // element (i, j) of slice c (p and q, the shells of i and j,
            // being of no account here)
            double& operator()(std::size_t, std::size_t,
                               std::size_t i, std::size_t j, std::size_t c)
            {
                return la::slice(*m_d[c / 3], c % 3)(i, j);
            }

        private:
            std::array<la::Tensor3*, 2> m_d;
        };
    }
}

#endif
