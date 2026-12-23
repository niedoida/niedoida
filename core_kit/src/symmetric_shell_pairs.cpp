/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/symmetric_shell_pairs.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <stdexcept>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/operations.hpp>

#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/symmetry_data.hpp"

namespace niedoida {

    namespace core {

        namespace {

            std::uint64_t key(unsigned a, unsigned b)
            {
                if (b < a)
                    std::swap(a, b);
                return (std::uint64_t(a) << 32) | b;
            }

            std::pair<unsigned, unsigned> unkey(std::uint64_t k)
            {
                return {unsigned(k >> 32), unsigned(k & 0xffffffffu)};
            }
        }

        SymmetricShellPairs::SymmetricShellPairs(const BasisSetInfo& bs_info,
                                                 const SchwartzEstimator& schwarz,
                                                 double threshold,
                                                 const SymmetryData* symmetry) :
            m_symmetry(symmetry),
            m_order(symmetry ? symmetry->order() : 1),
            m_no_shells(bs_info.m_shell_sizes.size())
        {
            const SignificantShellPairsGenerator sspg(
                m_no_shells, schwarz, threshold);

            if (!m_symmetry) {
                m_pairs = sspg.shell_pairs();
                m_schwarz.reserve(m_pairs.size());
                for (const auto& [a, b] : m_pairs)
                    m_schwarz.push_back(schwarz.pair_factor(a, b));
                const std::size_t n = m_pairs.size();
                m_no_quartets[0] = m_no_quartets[1] = n * (n + 1) / 2;
                return;
            }

            if (m_order > 8)
                throw std::logic_error(
                    "SymmetricShellPairs: more than 8 elements in the group");

            // the shells: the first AO of a shell goes to the first AO of its
            // image, as the elements are diagonal in the standard frame
            std::vector<unsigned> shell_of_ao(bs_info.m_no_contractions);
            for (std::size_t s = 0; s < m_no_shells; ++s)
                for (std::size_t c = 0; c < bs_info.m_shell_sizes[s]; ++c)
                    shell_of_ao[bs_info.m_first_contraction_in_shell[s] + c] =
                        s;
            m_shell_image.resize(m_order * m_no_shells);
            for (std::size_t h = 0; h < m_order; ++h)
                for (std::size_t s = 0; s < m_no_shells; ++s)
                    m_shell_image[h * m_no_shells + s] = shell_of_ao[m_symmetry->ao_image(
                        h, bs_info.m_first_contraction_in_shell[s])];

            // the significant pairs with all their images, in lexicographic
            // order
            std::vector<std::uint64_t> keys;
            keys.reserve(sspg.shell_pairs().size() * m_order);
            for (const auto& [a, b] : sspg.shell_pairs())
                for (std::size_t h = 0; h < m_order; ++h)
                    keys.push_back(key(shell_image(h, a), shell_image(h, b)));
            std::sort(keys.begin(), keys.end());
            keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

            const std::size_t n = keys.size();
            if (n >= std::numeric_limits<std::uint32_t>::max())
                throw std::length_error("SymmetricShellPairs: too many pairs");

            // the images in that order
            std::vector<std::uint32_t> image(m_order * n);
            for (std::size_t p = 0; p < n; ++p) {
                const auto [a, b] = unkey(keys[p]);
                for (std::size_t h = 0; h < m_order; ++h) {
                    const auto i =
                        std::lower_bound(keys.begin(),
                                         keys.end(),
                                         key(shell_image(h, a), shell_image(h, b)));
                    assert(i != keys.end());
                    image[h * n + p] = std::uint32_t(i - keys.begin());
                }
            }

            // the orbits: the first pair of each one comes first, and the
            // orbits in the order of their first pairs
            constexpr std::uint32_t none = std::numeric_limits<std::uint32_t>::max();
            std::vector<std::uint32_t> position(n, none);
            std::vector<std::uint32_t> old_of_new;
            old_of_new.reserve(n);
            m_orbit.reserve(n);
            std::vector<std::uint32_t> members;
            for (std::size_t p = 0; p < n; ++p) {
                if (position[p] != none)
                    continue;
                members.clear();
                for (std::size_t h = 0; h < m_order; ++h)
                    members.push_back(image[h * n + p]);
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
            m_image.resize(m_order * n);
            m_stabilizer.assign(n, 0);
            m_schwarz.assign(n, 0);
            for (std::size_t p = 0; p < n; ++p) {
                const std::uint32_t q = old_of_new[p];
                m_pairs[p] = unkey(keys[q]);
                for (std::size_t h = 0; h < m_order; ++h) {
                    m_image[h * n + p] = position[image[h * n + q]];
                    if (image[h * n + q] == q)
                        m_stabilizer[p] |= std::uint8_t(1u << h);
                }
            }

            // the Schwarz factors, the largest of each orbit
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

            m_no_quartets[0] = n * (n + 1) / 2;
            m_no_quartets[1] = 0;
            for (const std::uint32_t p : m_representatives) {
                if (m_stabilizer[p] == 1) {
                    m_no_quartets[1] += n - p;
                    continue;
                }
                for (std::size_t k = p; k < n; ++k)
                    if (is_distinct(p, k))
                        m_no_quartets[1] += 1;
            }
        }

        DistinctShellQuartetIndexGenerator::DistinctShellQuartetIndexGenerator(
            const SymmetricShellPairs& pairs, bool distinct) :
            _pairs(&pairs),
            _distinct(distinct && pairs.symmetry()),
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
            std::uint8_t s = m_stabilizer[p] & m_stabilizer[k];
            if (m_orbit[p] == m_orbit[k])
                for (std::size_t h = 0; h < m_order; ++h)
                    if (image(h, p) == k)
                        s |= std::uint8_t(1u << h);
            return double(m_order) / std::popcount(s);
        }

        void SymmetricShellPairs::orbit_max(Eigen::MatrixXd& M) const
        {
            if (!m_symmetry)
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

        bool use_distinct_quartets(
            const SymmetryData* symmetry,
            std::initializer_list<const Eigen::MatrixXd*> densities,
            const boost::mpi::communicator& comm,
            double tol)
        {
            if (!symmetry)
                return false;

            double max = 0;
            for (const Eigen::MatrixXd* P : densities) {
                if (!P || P->size() == 0)
                    continue;
                const double scale = std::max(1.0, P->cwiseAbs().maxCoeff());
                const double asymmetry =
                    std::max(symmetry->asymmetry(*P),
                             (*P - P->transpose()).cwiseAbs().maxCoeff());
                max = std::max(max, asymmetry / scale);
            }

            // the same choice on every process, whose matrices may differ in
            // the last bits
            return boost::mpi::all_reduce(comm, max, boost::mpi::maximum<double>()) <= tol;
        }
    }
}
