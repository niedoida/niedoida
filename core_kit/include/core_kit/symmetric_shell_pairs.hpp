/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_SYMMETRIC_SHELL_PAIRS_HPP
#define NIEDOIDA_CORE_KIT_SYMMETRIC_SHELL_PAIRS_HPP

#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/shell_quartet.hpp"
#include "core_kit/symmetry_data.hpp"

#include <boost/mpi/communicator.hpp>

#include <initializer_list>
#include <memory>
#include <string>

namespace niedoida {

    namespace core {

        class AOGroupAction;

        /// a set of elements of a group of at most 128 elements
        class ElementSet {
        public:
            void set(std::size_t g) { m_bits[g >> 6] |= std::uint64_t(1) << (g & 63); }

            bool test(std::size_t g) const { return (m_bits[g >> 6] >> (g & 63)) & 1; }

            std::size_t count() const
            {
                return std::popcount(m_bits[0]) + std::popcount(m_bits[1]);
            }

            ElementSet operator&(const ElementSet& rhs) const
            {
                ElementSet r;
                r.m_bits[0] = m_bits[0] & rhs.m_bits[0];
                r.m_bits[1] = m_bits[1] & rhs.m_bits[1];
                return r;
            }

            ElementSet& operator|=(const ElementSet& rhs)
            {
                m_bits[0] |= rhs.m_bits[0];
                m_bits[1] |= rhs.m_bits[1];
                return *this;
            }

        private:
            std::uint64_t m_bits[2] = {0, 0};
        };

        /**
         * @brief The significant shell pairs of the J and K builders, with
         * their orbits under a group of point operations.
         *
         * The pairs (i, j), i <= j, are those of
         * SignificantShellPairsGenerator. Without a group they stay in its
         * order. With one, the images of the pairs under the group are
         * added and the list is sorted into orbits: each orbit is
         * contiguous, in lexicographic order, and the orbits are in the
         * lexicographic order of their first pairs.
         *
         * The Schwarz factor of a pair, sqrt max |(ij|ij)|, is the largest of
         * its orbit, so that all the quartets of an orbit are screened alike.
         *
         * The group (G or its abelian subgroup H, see SymmetryData) has at
         * most 128 elements.
         */
        class SymmetricShellPairs {
        public:
            SymmetricShellPairs(const BasisSetInfo& bs_info,
                                const SchwartzEstimator& schwarz,
                                double threshold,
                                const AOGroupAction* group = nullptr);

            std::size_t size() const { return m_pairs.size(); }

            const std::pair<unsigned, unsigned>& pair(std::size_t p) const
            {
                return m_pairs[p];
            }

            /// sqrt max |(ij|ij)| of the pair, the largest of its orbit
            double schwarz(std::size_t p) const { return m_schwarz[p]; }

            /// the group of the orbits, or nullptr
            const AOGroupAction* group() const { return m_group; }

            /// the order of the group, 1 without one
            std::size_t order() const { return m_order; }

            /// the first pairs of the orbits, in order; empty without a
            /// group
            const std::vector<std::uint32_t>& representatives() const
            {
                return m_representatives;
            }

            /// the image of shell s under element g of the group
            unsigned shell_image(std::size_t g, std::size_t s) const
            {
                return m_shell_image[g * m_no_shells + s];
            }

            /// the pair of the shells a and b, in either order
            std::uint32_t index(unsigned a, unsigned b) const
            {
                if (b < a)
                    std::swap(a, b);
                return m_index[std::size_t(b) * (b + 1) / 2 + a];
            }

            /// the image of pair p under element g of the group
            std::uint32_t image(std::size_t g, std::size_t p) const
            {
                const auto& [a, b] = m_pairs[p];
                return index(shell_image(g, a), shell_image(g, b));
            }

            /// the elements that leave pair p as it is
            const ElementSet& stabilizer(std::size_t p) const { return m_stabilizer[p]; }

            std::uint32_t orbit(std::size_t p) const { return m_orbit[p]; }

            /// an element that takes the first pair of the orbit of p to p
            std::size_t transporter(std::size_t p) const { return m_transporter[p]; }

            /// With the representative p as the bra, whether the ket k >= p
            /// stands for its quartet (p|k): whether k is the first of the
            /// kets that the elements of the group taking the quartet to
            /// one with the bra p leave it with. These are h k for the h
            /// that fix p and, if k = t p is in the orbit of p, also h t^-1 p.
            bool is_distinct(std::size_t p, std::size_t k) const
            {
                const std::uint32_t r = m_orbit[p];
                const std::uint8_t* begin = m_stabilizer_elements.data() + m_stabilizer_begin[r];
                const std::uint8_t* end = m_stabilizer_elements.data() + m_stabilizer_begin[r + 1];
                for (const std::uint8_t* h = begin; h != end; ++h)
                    if (image(*h, k) < k)
                        return false;
                if (m_orbit[k] != r)
                    return true;
                const std::uint32_t q = image(m_inverse[m_transporter[k]], p);
                if (q < k)
                    return false;
                for (const std::uint8_t* h = begin; h != end; ++h)
                    if (image(*h, q) < k)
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

            /// M(i, j) <- the largest M(g i, g j) of the group, for a matrix
            /// over the shells
            void orbit_max(Eigen::MatrixXd& M) const;

        private:
            const AOGroupAction* m_group;
            std::size_t m_order;
            std::size_t m_no_shells;
            std::vector<std::pair<unsigned, unsigned>> m_pairs;
            std::vector<double> m_schwarz;
            std::vector<std::uint32_t> m_representatives;
            // the pair of the shells a <= b at b (b + 1) / 2 + a
            std::vector<std::uint32_t> m_index;
            std::vector<ElementSet> m_stabilizer;
            // the elements besides the identity that fix the first pair of
            // orbit r: m_stabilizer_elements[m_stabilizer_begin[r]...]
            std::vector<std::uint32_t> m_stabilizer_begin;
            std::vector<std::uint8_t> m_stabilizer_elements;
            std::vector<std::uint32_t> m_orbit;
            std::vector<std::uint8_t> m_transporter;
            std::vector<unsigned> m_shell_image;
            std::vector<std::uint8_t> m_product;
            std::vector<std::uint8_t> m_inverse;
            std::size_t m_no_quartets[2];
        };

        /**
         * @brief The shell quartets of SymmetricShellPairs, all of them or
         * those of the distinct orbits, with their weights.
         *
         * Without a group these are the quartets of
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
            /// group; otherwise all the quartets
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

            /// The same as n increments, which stop at the end, but without
            /// the quartets in between: in one step for each bra when these
            /// are all the quartets
            DistinctShellQuartetIndexGenerator& operator+=(std::size_t n);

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
            bool next();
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

        // goes to the next quartet, without set(); false at the end
        inline bool DistinctShellQuartetIndexGenerator::next()
        {
            if (_r == _no_bras)
                return false;

            for (;;) {
                if (_j + 1 < _no_pairs)
                    _j += 1;
                else {
                    _r += 1;
                    if (_r == _no_bras) {
                        _j = 0;
                        return false;
                    }
                    _i = bra(_r);
                    _j = _i;
                    return true;
                }
                if (!_distinct || _pairs->is_distinct(_i, _j))
                    return true;
            }
        }

        inline void DistinctShellQuartetIndexGenerator::inc()
        {
            if (next())
                set();
        }

        inline DistinctShellQuartetIndexGenerator&
        DistinctShellQuartetIndexGenerator::operator+=(std::size_t n)
        {
            if (_distinct) {
                while (n > 0 && next())
                    n -= 1;
            } else {
                // the bra _r = _i has the kets _i, ..., _no_pairs - 1
                while (_r < _no_bras && n >= _no_pairs - _j) {
                    n -= _no_pairs - _j;
                    _r += 1;
                    _i = _r;
                    _j = _r;
                }
                if (_r < _no_bras)
                    _j += n;
                else
                    _j = 0;
            }

            if (_r < _no_bras)
                set();
            return *this;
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
         * @brief The shell pairs of a J or K builder, in orbits of the
         * groups of the symmetry of the SCF, and the group the densities
         * of the current build are reduced with.
         *
         * The pairs are in orbits of H and, when SymmetryData has G, also
         * in orbits of G. Each build chooses its reduction
         * (choose_reduction()): with G or H it uses the distinct quartets
         * of that group and averages the densities and the results over
         * it; with none it uses all the quartets of the pairs of H.
         *
         * Densities that belong to another irrep of H than the totally
         * symmetric one, such as the response to an electric field along x,
         * are also reduced with H: the contribution of the image of a
         * quartet under h is then that of the quartet times the character
         * of h, and the averages become projections onto the irrep.
         */
        class ReducedShellPairs {
        public:
            ReducedShellPairs(const BasisSetInfo& bs_info,
                              const SchwartzEstimator& schwarz,
                              double threshold,
                              const SymmetryData* symmetry);

            /// chooses the reduction of the build from its densities (see
            /// core::choose_reduction; subgroup also for those of another
            /// irrep of H) and returns it
            Reduction choose(std::initializer_list<const Eigen::MatrixXd*> densities,
                             const boost::mpi::communicator& comm);

            Reduction reduction() const { return m_reduction; }

            /// whether the build uses the distinct quartets of a group
            bool distinct() const { return m_reduction != Reduction::none; }

            /// the pairs of the reduction: those of G for full, of H
            /// otherwise
            const SymmetricShellPairs& pairs() const
            {
                return m_reduction == Reduction::full ? *m_full : m_subgroup;
            }

            /// the group of the reduction, or nullptr for none
            const AOGroupAction* group() const
            {
                return reduction_group(m_symmetry, m_reduction);
            }

            /// the irrep of H of the densities, 0 (the totally symmetric
            /// one) unless the reduction is subgroup
            std::size_t irrep() const { return m_irrep; }

            /// the name of the group of the reduction, C1 for none
            std::string group_name() const
            {
                return group() ? group()->name() : std::string("C1");
            }

            /// the average of R(g) A R(g)^T over the group of the
            /// reduction, or the part of A in irrep(); A itself for none
            Eigen::MatrixXd symmetrize(const Eigen::MatrixXd& A) const;

            /// P[s] <- the average of P[s], and dP[s] <- that of P[s] -
            /// P_prev[s], for both spins; the beta matrices are copies of
            /// the alpha ones when the densities of the spins are equal
            void symmetrize_densities(Eigen::MatrixXd P[2],
                                      Eigen::MatrixXd dP[2],
                                      const Eigen::MatrixXd P_prev[2]) const;

            /// logs (verbose) the wall times of the choice of the build and
            /// of its averages so far
            void log_times() const;

        private:
            const SymmetryData* m_symmetry;
            SymmetricShellPairs m_subgroup;
            std::unique_ptr<SymmetricShellPairs> m_full;
            Reduction m_reduction = Reduction::none;
            std::size_t m_irrep = 0;
            double m_choice_time = 0;
            mutable double m_symmetrize_time = 0;
        };
    }
}

#endif
