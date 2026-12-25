/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/symmetric_shell_pairs.hpp"

#include <algorithm>
#include <chrono>
#include <bit>
#include <cassert>
#include <limits>
#include <stdexcept>

#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/ao_group_action.hpp"
#include "io_kit/log.hpp"

namespace niedoida {

    namespace core {

        SymmetricShellPairs::SymmetricShellPairs(const BasisSetInfo& bs_info,
                                                 const SchwartzEstimator& schwarz,
                                                 double threshold,
                                                 const AOGroupAction* group) :
            m_group(group),
            m_order(group ? group->order() : 1),
            m_no_shells(bs_info.m_shell_sizes.size())
        {
            const SignificantShellPairsGenerator sspg(
                m_no_shells, schwarz, threshold);

            if (!m_group) {
                m_pairs = sspg.shell_pairs();
                m_schwarz.reserve(m_pairs.size());
                for (const auto& [a, b] : m_pairs)
                    m_schwarz.push_back(schwarz.pair_factor(a, b));
                const std::size_t n = m_pairs.size();
                m_no_quartets[0] = m_no_quartets[1] = n * (n + 1) / 2;
                return;
            }

            if (m_order > 128)
                throw std::logic_error(
                    "SymmetricShellPairs: more than 128 elements in the group");
            if (m_group->no_shells() != m_no_shells)
                throw std::logic_error(
                    "SymmetricShellPairs: the group acts on other shells");

            m_shell_image.resize(m_order * m_no_shells);
            for (std::size_t g = 0; g < m_order; ++g)
                for (std::size_t s = 0; s < m_no_shells; ++s)
                    m_shell_image[g * m_no_shells + s] = m_group->shell_image(g, s);
            m_product.resize(m_order * m_order);
            m_inverse.resize(m_order);
            for (std::size_t g = 0; g < m_order; ++g) {
                m_inverse[g] = std::uint8_t(m_group->inverse(g));
                for (std::size_t h = 0; h < m_order; ++h)
                    m_product[g * m_order + h] = std::uint8_t(m_group->product(g, h));
            }

            // the significant pairs with all their images, numbered in
            // lexicographic order
            constexpr std::uint32_t none = std::numeric_limits<std::uint32_t>::max();
            const std::size_t no_slots = m_no_shells * (m_no_shells + 1) / 2;
            m_index.assign(no_slots, none);
            const auto slot = [](unsigned a, unsigned b) {
                if (b < a)
                    std::swap(a, b);
                return std::size_t(b) * (b + 1) / 2 + a;
            };
            for (const auto& [a, b] : sspg.shell_pairs())
                for (std::size_t g = 0; g < m_order; ++g)
                    m_index[slot(shell_image(g, a), shell_image(g, b))] = 0;
            std::vector<std::pair<unsigned, unsigned>> lexicographic;
            for (unsigned a = 0; a < m_no_shells; ++a)
                for (unsigned b = a; b < m_no_shells; ++b)
                    if (m_index[slot(a, b)] != none) {
                        m_index[slot(a, b)] = lexicographic.size();
                        lexicographic.emplace_back(a, b);
                    }

            const std::size_t n = lexicographic.size();
            if (n >= none)
                throw std::length_error("SymmetricShellPairs: too many pairs");

            // the orbits: the first pair of each one comes first, and the
            // orbits in the order of their first pairs
            std::vector<std::uint32_t> position(n, none);
            std::vector<std::uint32_t> old_of_new;
            old_of_new.reserve(n);
            m_orbit.reserve(n);
            m_transporter.assign(n, 0);
            std::vector<std::uint32_t> members;
            std::vector<std::uint8_t> transporter(n, 0);
            for (std::size_t p = 0; p < n; ++p) {
                if (position[p] != none)
                    continue;
                const auto [a, b] = lexicographic[p];
                members.clear();
                for (std::size_t g = m_order; g-- > 0;) {
                    const std::uint32_t q = m_index[slot(shell_image(g, a), shell_image(g, b))];
                    members.push_back(q);
                    // the first element that takes p to q
                    transporter[q] = std::uint8_t(g);
                }
                std::sort(members.begin(), members.end());
                members.erase(std::unique(members.begin(), members.end()),
                              members.end());
                assert(members.front() == p);
                m_representatives.push_back(old_of_new.size());
                for (const std::uint32_t q : members) {
                    position[q] = old_of_new.size();
                    old_of_new.push_back(q);
                    m_orbit.push_back(m_representatives.size() - 1);
                }
            }

            m_pairs.resize(n);
            for (std::size_t p = 0; p < n; ++p) {
                m_pairs[p] = lexicographic[old_of_new[p]];
                m_transporter[p] = transporter[old_of_new[p]];
            }
            for (std::uint32_t& i : m_index)
                if (i != none)
                    i = position[i];

            // the stabilizers, and their elements for the first pairs
            m_stabilizer.resize(n);
            m_stabilizer_begin.assign(1, 0);
            for (std::size_t p = 0; p < n; ++p) {
                for (std::size_t g = 0; g < m_order; ++g)
                    if (image(g, p) == p)
                        m_stabilizer[p].set(g);
                if (m_representatives[m_orbit[p]] != p)
                    continue;
                for (std::size_t g = 1; g < m_order; ++g)
                    if (m_stabilizer[p].test(g))
                        m_stabilizer_elements.push_back(std::uint8_t(g));
                m_stabilizer_begin.push_back(m_stabilizer_elements.size());
            }

            // the Schwarz factors, the largest of each orbit
            m_schwarz.assign(n, 0);
            for (std::size_t r = 0; r < m_representatives.size(); ++r) {
                const std::size_t begin = m_representatives[r];
                const std::size_t end = r + 1 < m_representatives.size()
                                            ? m_representatives[r + 1]
                                            : n;
                double max = 0;
                for (std::size_t p = begin; p < end; ++p)
                    max = std::max(max,
                                   schwarz.pair_factor(m_pairs[p].first,
                                                       m_pairs[p].second));
                for (std::size_t p = begin; p < end; ++p)
                    m_schwarz[p] = max;
            }

            // the distinct quartets: with a trivial stabilizer of the bra,
            // only the kets in its own orbit need the test
            m_no_quartets[0] = n * (n + 1) / 2;
            m_no_quartets[1] = 0;
            for (std::size_t r = 0; r < m_representatives.size(); ++r) {
                const std::size_t p = m_representatives[r];
                const std::size_t end = r + 1 < m_representatives.size()
                                            ? m_representatives[r + 1]
                                            : n;
                const bool trivial = m_stabilizer_begin[r] == m_stabilizer_begin[r + 1];
                const std::size_t last = trivial ? end : n;
                for (std::size_t k = p; k < last; ++k)
                    if (is_distinct(p, k))
                        m_no_quartets[1] += 1;
                m_no_quartets[1] += n - last;
            }
        }

        DistinctShellQuartetIndexGenerator::DistinctShellQuartetIndexGenerator(
            const SymmetricShellPairs& pairs, bool distinct) :
            _pairs(&pairs),
            _distinct(distinct && pairs.group()),
            _no_pairs(pairs.size()),
            _no_bras(_distinct ? pairs.representatives().size() : pairs.size()),
            _r(0),
            _i(0),
            _j(0),
            _sqi{},
            _weight(1)
        {
            // no pairs: at the end
            if (_no_bras == 0)
                return;
            _i = bra(0);
            _j = _i;
            set();
        }

        double SymmetricShellPairs::weight(std::size_t p, std::size_t k) const
        {
            ElementSet s = m_stabilizer[p] & m_stabilizer[k];
            if (m_orbit[p] == m_orbit[k]) {
                // the elements that swap p and k: those that take p to k
                // are t(k) t(p)^-1 times the stabilizer of p
                const std::size_t t = m_product[m_transporter[k] * m_order +
                                                m_inverse[m_transporter[p]]];
                ElementSet swap;
                for (std::size_t h = 0; h < m_order; ++h)
                    if (m_stabilizer[p].test(h)) {
                        const std::size_t g = m_product[t * m_order + h];
                        assert(image(g, p) == k);
                        if (image(g, k) == p)
                            swap.set(g);
                    }
                s |= swap;
            }
            return double(m_order) / s.count();
        }

        void SymmetricShellPairs::orbit_max(Eigen::MatrixXd& M) const
        {
            if (!m_group)
                return;
            assert(std::size_t(M.rows()) == m_no_shells);
            assert(std::size_t(M.cols()) == m_no_shells);
            const Eigen::MatrixXd M0 = M;
            for (std::size_t h = 1; h < m_order; ++h)
                for (std::size_t j = 0; j < m_no_shells; ++j) {
                    const unsigned hj = shell_image(h, j);
                    for (std::size_t i = 0; i < m_no_shells; ++i)
                        M(i, j) = std::max(M(i, j), M0(shell_image(h, i), hj));
                }
        }

        ReducedShellPairs::ReducedShellPairs(const BasisSetInfo& bs_info,
                                             const SchwartzEstimator& schwarz,
                                             double threshold,
                                             const SymmetryData* symmetry) :
            m_symmetry(symmetry),
            m_subgroup(bs_info, schwarz, threshold,
                       symmetry ? &symmetry->subgroup() : nullptr)
        {
            if (symmetry && symmetry->full_group())
                m_full = std::make_unique<SymmetricShellPairs>(
                    bs_info, schwarz, threshold, symmetry->full_group());
        }

        Reduction ReducedShellPairs::choose(
            std::initializer_list<const Eigen::MatrixXd*> densities,
            const boost::mpi::communicator& comm)
        {
            const auto start = std::chrono::steady_clock::now();
            m_reduction = choose_reduction(m_symmetry, densities, comm);
            m_irrep = 0;
            if (m_symmetry && m_reduction == Reduction::none) {
                // the builders need symmetric matrices
                const bool symmetric = std::all_of(
                    densities.begin(), densities.end(), [](const Eigen::MatrixXd* P) {
                        return !P || P->size() == 0 ||
                               (*P - P->transpose()).cwiseAbs().maxCoeff() <=
                                   1e-10 * P->cwiseAbs().maxCoeff();
                    });
                const std::vector<std::size_t> irrep = agreed_irreps(
                    {symmetric ? m_symmetry->common_irrep(densities) : std::nullopt}, comm);
                if (!irrep.empty()) {
                    m_irrep = irrep.front();
                    m_reduction = Reduction::subgroup;
                }
            }
            m_choice_time =
                std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            m_symmetrize_time = 0;
            return m_reduction;
        }

        Eigen::MatrixXd ReducedShellPairs::symmetrize(const Eigen::MatrixXd& A) const
        {
            const AOGroupAction* g = group();
            if (!g)
                return A;
            const auto start = std::chrono::steady_clock::now();
            Eigen::MatrixXd B =
                m_irrep == 0 ? g->symmetrize(A) : m_symmetry->project(m_irrep, A);
            m_symmetrize_time +=
                std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            return B;
        }

        void ReducedShellPairs::symmetrize_densities(Eigen::MatrixXd P[2],
                                                     Eigen::MatrixXd dP[2],
                                                     const Eigen::MatrixXd P_prev[2]) const
        {
            const auto same = [](const Eigen::MatrixXd& A, const Eigen::MatrixXd& B) {
                return A.rows() == B.rows() && A.cols() == B.cols() && A == B;
            };
            const bool closed_shell = same(P[1], P[0]) && same(P_prev[1], P_prev[0]);
            P[0] = symmetrize(P[0]);
            dP[0] = symmetrize(P[0] - P_prev[0]);
            if (closed_shell) {
                P[1] = P[0];
                dP[1] = dP[0];
            } else {
                P[1] = symmetrize(P[1]);
                dP[1] = symmetrize(P[1] - P_prev[1]);
            }
        }

        void ReducedShellPairs::log_times() const
        {
            if (!m_symmetry)
                return;
            io::Log::instance().write(io::Logger::VERBOSE, "symmetry choice time", m_choice_time);
            io::Log::instance().write(io::Logger::VERBOSE, "symmetrization time", m_symmetrize_time);
        }
    }
}
