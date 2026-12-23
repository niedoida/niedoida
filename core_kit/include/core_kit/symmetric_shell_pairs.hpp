/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_SYMMETRIC_SHELL_PAIRS_HPP
#define NIEDOIDA_CORE_KIT_SYMMETRIC_SHELL_PAIRS_HPP

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iterator>
#include <utility>
#include <vector>

#include <Eigen/Dense>
#include <boost/mpi/communicator.hpp>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/shell_quartet.hpp"

namespace niedoida {

    namespace core {

        class SymmetryData;

        /**
         * @brief The significant shell pairs of the J and K builders, with
         * their orbits under the symmetry the SCF uses.
         *
         * The pairs (i, j), i <= j, are those of
         * SignificantShellPairsGenerator. Without symmetry they stay in its
         * order. With it, the images of the pairs under the group are added
         * and the list is sorted into orbits: each orbit is contiguous, in
         * lexicographic order, and the orbits are in the lexicographic order
         * of their first pairs.
         *
         * The Schwarz factor of a pair, sqrt max |(ij|ij)|, is the largest of
         * its orbit, so that all the quartets of an orbit are screened alike.
         *
         * The group is the abelian subgroup of SymmetryData, whose elements
         * are their own inverses; the distinct quartets and their weights
         * rely on that.
         */
        class SymmetricShellPairs {
        public:
            SymmetricShellPairs(const BasisSetInfo& bs_info,
                                const SchwartzEstimator& schwarz,
                                double threshold,
                                const SymmetryData* symmetry = nullptr);

            std::size_t size() const { return m_pairs.size(); }

            const std::pair<unsigned, unsigned>& pair(std::size_t p) const
            {
                return m_pairs[p];
            }

            /// sqrt max |(ij|ij)| of the pair, the largest of its orbit
            double schwarz(std::size_t p) const { return m_schwarz[p]; }

            /// the symmetry of the orbits, or nullptr
            const SymmetryData* symmetry() const { return m_symmetry; }

            /// the order of the group, 1 without symmetry
            std::size_t order() const { return m_order; }

            /// the first pairs of the orbits, in order; empty without
            /// symmetry
            const std::vector<std::uint32_t>& representatives() const
            {
                return m_representatives;
            }

            /// the image of pair p under element h of the group
            std::uint32_t image(std::size_t h, std::size_t p) const
            {
                return m_image[h * m_pairs.size() + p];
            }

            /// the elements that leave pair p as it is: bit h for element h
            std::uint8_t stabilizer(std::size_t p) const
            {
                return m_stabilizer[p];
            }

            std::uint32_t orbit(std::size_t p) const { return m_orbit[p]; }

            /// the image of shell s under element h of the group
            unsigned shell_image(std::size_t h, std::size_t s) const
            {
                return m_shell_image[h * m_no_shells + s];
            }

            /// With the representative p as the bra, whether the ket k >= p
            /// stands for its quartet: whether it is the first of the kets
            /// the stabilizer of p maps it to.
            bool is_distinct(std::size_t p, std::size_t k) const
            {
                const std::uint8_t s = m_stabilizer[p];
                if (s == 1)
                    return true;
                for (std::size_t h = 1; h < m_order; ++h)
                    if (((s >> h) & 1) && image(h, k) < k)
                        return false;
                return true;
            }

            /// the size of the orbit of the quartet (p|k), the order of the
            /// group over the number of elements that leave it as it is,
            /// those that swap the bra and the ket included
            double weight(std::size_t p, std::size_t k) const;

            /// the number of quartets (p|k), k >= p: all of them, or the
            /// distinct ones
            std::size_t no_quartets(bool distinct) const
            {
                return m_no_quartets[distinct];
            }

            /// M(i, j) <- the largest M(h i, h j) of the group, for a matrix
            /// over the shells
            void orbit_max(Eigen::MatrixXd& M) const;

        private:
            const SymmetryData* m_symmetry;
            std::size_t m_order;
            std::size_t m_no_shells;
            std::vector<std::pair<unsigned, unsigned>> m_pairs;
            std::vector<double> m_schwarz;
            std::vector<std::uint32_t> m_representatives;
            std::vector<std::uint32_t> m_image;
            std::vector<std::uint8_t> m_stabilizer;
            std::vector<std::uint32_t> m_orbit;
            std::vector<unsigned> m_shell_image;
            std::size_t m_no_quartets[2];
        };

        /**
         * @brief The shell quartets of SymmetricShellPairs, all of them or
         * those of the distinct orbits, with their weights.
         *
         * Without symmetry these are the quartets of
         * SignificantShellQuartetIndexGenerator, in its order, with weight 1.
         * With it, the bra runs over the first pairs of the orbits and the
         * ket over the pairs from it on that stand for their quartets
         * (SymmetricShellPairs::is_distinct); the weight is the size of the
         * orbit of the quartet. Either way a quartet is given as the
         * integral (ab|cd) with (a, b) <= (c, d), as the builders expect.
         *
         * A J or K matrix of a density invariant under the group is then
         * the projection onto the invariant matrices of the sum of the
         * contributions of the distinct quartets, each times its weight
         * (Dupuis and King, IJQC 11, 613 (1977)).
         */
        class DistinctShellQuartetIndexGenerator {
        public:
            using iterator_category = std::input_iterator_tag;
            using value_type = ShellQuartetIndex;
            using difference_type = std::ptrdiff_t;
            using pointer = const ShellQuartetIndex*;
            using reference = const ShellQuartetIndex&;

            /// distinct: those of the distinct orbits, if pairs has a
            /// symmetry; otherwise all the quartets
            DistinctShellQuartetIndexGenerator(const SymmetricShellPairs& pairs,
                                               bool distinct);

            bool operator==(const DistinctShellQuartetIndexGenerator& rhs) const
            {
                return _r == rhs._r && _j == rhs._j;
            }

            bool operator!=(const DistinctShellQuartetIndexGenerator& rhs) const
            {
                return !(*this == rhs);
            }

            const ShellQuartetIndex& operator*() const { return _sqi; }

            /// the size of the orbit of the quartet, 1 for all the quartets
            double weight() const { return _weight; }

            /// the Schwarz bound of the quartet
            double max_integral() const
            {
                return _pairs->schwarz(_i) * _pairs->schwarz(_j);
            }

            DistinctShellQuartetIndexGenerator& operator++()
            {
                inc();
                return *this;
            }

            DistinctShellQuartetIndexGenerator operator++(int)
            {
                const DistinctShellQuartetIndexGenerator t(*this);
                inc();
                return t;
            }

            DistinctShellQuartetIndexGenerator make_end() const
            {
                DistinctShellQuartetIndexGenerator t(*this);
                t._r = _no_bras;
                t._j = 0;
                return t;
            }

            /// the number of the quartets from the first to the end
            std::size_t count() const { return _pairs->no_quartets(_distinct); }

        private:
            std::size_t bra(std::size_t r) const
            {
                return _distinct ? _pairs->representatives()[r] : r;
            }

            void inc();
            void set();

            const SymmetricShellPairs* _pairs;
            bool _distinct;
            std::size_t _no_pairs;
            std::size_t _no_bras;
            std::size_t _r;
            std::size_t _i;
            std::size_t _j;
            ShellQuartetIndex _sqi;
            double _weight;
        };

        inline void DistinctShellQuartetIndexGenerator::inc()
        {
            if (_r == _no_bras)
                return;

            for (;;) {
                if (_j + 1 < _no_pairs)
                    _j += 1;
                else {
                    _r += 1;
                    if (_r == _no_bras) {
                        _j = 0;
                        return;
                    }
                    _i = bra(_r);
                    _j = _i;
                    break;
                }
                if (!_distinct || _pairs->is_distinct(_i, _j))
                    break;
            }

            set();
        }

        inline void DistinctShellQuartetIndexGenerator::set()
        {
            const std::pair<unsigned, unsigned>& a = _pairs->pair(_i);
            const std::pair<unsigned, unsigned>& b = _pairs->pair(_j);
            if (b < a)
                _sqi = {{b.first, b.second, a.first, a.second}};
            else
                _sqi = {{a.first, a.second, b.first, b.second}};
            _weight = _distinct ? _pairs->weight(_i, _j) : 1.0;
        }

        /**
         * Whether a J or K matrix of these density matrices may be built
         * from the distinct quartets of symmetry: whether they are
         * symmetric and invariant under it, on every process, to tol
         * relative to their largest elements. Null pointers among the
         * matrices are skipped; false without symmetry.
         */
        bool use_distinct_quartets(
            const SymmetryData* symmetry,
            std::initializer_list<const Eigen::MatrixXd*> densities,
            const boost::mpi::communicator& comm,
            double tol = 1e-10);
    }
}

#endif
