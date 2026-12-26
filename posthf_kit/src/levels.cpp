/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "levels.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <numeric>
#include <utility>

#include <Eigen/Dense>
#include <boost/mpi/collectives.hpp>

#include "core_kit/ao_group_action.hpp"
#include "core_kit/basis_set.hpp"
#include "core_kit/symmetry_data.hpp"

namespace niedoida {
    namespace posthf {

        namespace {
            // An operation of the point group turns an orbital p into
            // sum_q D(q,p) q.  This is how far D may be from what symmetry
            // demands: the norm of its columns from 1, and its elements from
            // 0, times the difference of the energies if p and q are both
            // occupied or both virtual.  SCF orbitals with the symmetry of
            // the molecule are within 1e-8, those without it are off by more
            // than 1e-3.
            constexpr double TOLERANCE = 1e-7;

            // The levels found in this process, as the number of the level of
            // each occupied orbital and whether each level is irreducible;
            // false if the orbitals do not have the symmetry of GROUP
            bool find_levels(const core::System& system,
                             const core::AOGroupAction& group,
                             const Orbitals& orbitals,
                             std::vector<std::size_t>& level,
                             std::vector<std::size_t>& irreducible)
            {
                // the orbitals in the AOs, the occupied ones first
                const Range& occ = orbitals.occupied;
                const Range& virt = orbitals.virtuals;
                const std::size_t no_occ = occ.total();
                const std::size_t n = no_occ + virt.total();
                Eigen::MatrixXd C(group.no_aos(), n);
                for (std::size_t g = 0; g < orbitals.no_irreps(); ++g) {
                    const Eigen::MatrixXd C_g =
                        orbitals.symmetry->so_basis(orbitals.irreps[g]) *
                        orbitals.C[g];
                    C.middleCols(occ.offset(g), occ.size(g)) =
                        C_g.leftCols(occ.size(g));
                    C.middleCols(no_occ + virt.offset(g), virt.size(g)) =
                        C_g.rightCols(virt.size(g));
                }
                Eigen::VectorXd e(n);
                e << orbitals.e_occupied, orbitals.e_virtual;
                const Eigen::MatrixXd SC = *system.basis_set.overlap_matrix * C;

                // each orbital belongs to one irrep of the abelian subgroup,
                // so that the elements outside it are enough
                level.resize(no_occ);
                std::iota(level.begin(), level.end(), std::size_t(0));
                for (const std::size_t x : group.generators()) {
                    const Eigen::MatrixXd D =
                        SC.transpose() * group.transform(x, C);
                    for (std::size_t p = 0; p < n; ++p) {
                        if (std::abs(D.col(p).squaredNorm() - 1) > TOLERANCE)
                            return false;
                        for (std::size_t q = 0; q < n; ++q) {
                            const double d = std::abs(D(q, p));
                            if ((p < no_occ) != (q < no_occ)
                                    ? d > TOLERANCE
                                    : d * std::abs(e(q) - e(p)) > TOLERANCE)
                                return false;
                            if (p < no_occ && q < no_occ && d > TOLERANCE &&
                                level[p] != level[q])
                                std::replace(level.begin(),
                                             level.end(),
                                             std::max(level[p], level[q]),
                                             std::min(level[p], level[q]));
                        }
                    }
                }
                std::vector<std::size_t> numbers = level;
                std::sort(numbers.begin(), numbers.end());
                numbers.erase(std::unique(numbers.begin(), numbers.end()),
                              numbers.end());
                for (std::size_t& x : level)
                    x = std::lower_bound(numbers.begin(), numbers.end(), x) -
                        numbers.begin();

                // the characters of each level
                const std::size_t order = group.order();
                Eigen::MatrixXd chi =
                    Eigen::MatrixXd::Zero(numbers.size(), order);
                for (std::size_t x = 0; x < order; ++x) {
                    const Eigen::MatrixXd Y =
                        group.transform(x, C.leftCols(no_occ));
                    for (std::size_t i = 0; i < no_occ; ++i)
                        chi(level[i], x) += SC.col(i).dot(Y.col(i));
                }
                // One orbital can stand for the level if every symmetric
                // matrix of the level that the group leaves invariant is a
                // multiple of the identity.  The number of independent ones:
                for (std::size_t l = 0; l < numbers.size(); ++l) {
                    double sum = 0;
                    for (std::size_t x = 0; x < order; ++x)
                        sum += chi(l, x) * chi(l, x) +
                               chi(l, group.product(x, x));
                    irreducible.push_back(sum / (2.0 * order) < 1.5);
                }
                return true;
            }
        }

        std::vector<Level> single_orbitals(std::size_t n)
        {
            std::vector<Level> levels;
            for (std::size_t i = 0; i < n; ++i)
                levels.push_back({{i}, true});
            return levels;
        }

        std::optional<std::vector<Level>>
        occupied_levels(const boost::mpi::communicator& comm,
                        const core::System& system,
                        const Orbitals& orbitals)
        {
            const core::AOGroupAction* group =
                orbitals.symmetry ? orbitals.symmetry->full_group() : nullptr;
            std::vector<std::size_t> level, irreducible;
            // rounding may make a difference, so one process decides
            bool found = false;
            if (comm.rank() == 0)
                found = group && find_levels(system,
                                             *group,
                                             orbitals,
                                             level,
                                             irreducible);
            boost::mpi::broadcast(comm, found, 0);
            if (!found)
                return std::nullopt;

            std::size_t no_levels = irreducible.size();
            boost::mpi::broadcast(comm, no_levels, 0);
            level.resize(orbitals.occupied.total());
            irreducible.resize(no_levels);
            boost::mpi::broadcast(comm, level.data(), int(level.size()), 0);
            boost::mpi::broadcast(comm, irreducible.data(), int(no_levels), 0);

            std::vector<Level> levels;
            for (const std::size_t x : irreducible)
                levels.push_back({{}, x != 0});
            for (std::size_t i = 0; i < level.size(); ++i)
                levels[level[i]].orbitals.push_back(i);
            return levels;
        }

        std::vector<OccupiedPair>
        distinct_pairs(const std::vector<std::vector<Level>>& levels)
        {
            // Of the levels of a pair, the one that comes first here has i,
            // and one orbital of it stands for as many as possible
            struct Entry {
                const Level* level;
                std::size_t kind;
            };
            std::vector<Entry> all;
            for (std::size_t k = 0; k < levels.size(); ++k)
                for (const Level& x : levels[k])
                    all.push_back({&x, k});
            std::stable_sort(all.begin(),
                             all.end(),
                             [](const Entry& x, const Entry& y) {
                                 return x.level->multiplicity() >
                                        y.level->multiplicity();
                             });

            std::vector<OccupiedPair> pairs;
            for (auto x = all.begin(); x != all.end(); ++x) {
                const std::vector<std::size_t>& own = x->level->orbitals;
                const std::size_t m = x->level->multiplicity();
                for (std::size_t n = 0; n < own.size(); n += m)
                    for (std::size_t k = 0; k < levels.size(); ++k)
                        for (auto y = x; y != all.end(); ++y) {
                            if (y->kind != k)
                                continue;
                            for (const std::size_t j : y->level->orbitals) {
                                // of a level with itself, ij and ji are one
                                if (y == x && m == 1 && j > own[n])
                                    continue;
                                const bool both = y == x && j != own[n];
                                pairs.push_back({x->kind,
                                                 own[n],
                                                 k,
                                                 j,
                                                 both && m > 1 ? 0.5 * m : m});
                            }
                        }
            }
            return pairs;
        }

        std::vector<OccupiedTriple>
        distinct_triples(const std::vector<Level>& levels)
        {
            std::vector<OccupiedTriple> triples;
            for (std::size_t x = 0; x < levels.size(); ++x)
                for (std::size_t y = 0; y <= x; ++y)
                    for (std::size_t z = 0; z <= y; ++z) {
                        const std::array<const Level*, 3> l = {
                            &levels[x], &levels[y], &levels[z]};
                        // the level one orbital of which is used
                        const std::size_t one =
                            std::max_element(l.begin(),
                                             l.end(),
                                             [](const Level* a, const Level* b) {
                                                 return a->multiplicity() <
                                                        b->multiplicity();
                                             }) -
                            l.begin();
                        const std::size_t m = l[one]->multiplicity();
                        const double orderings = x == y && y == z   ? 1
                                                 : x == y || y == z ? 3
                                                                    : 6;

                        // the same triple may come in several orderings
                        std::map<std::array<std::size_t, 3>, double> weights;
                        std::array<std::size_t, 3> n;
                        const auto step = [&](std::size_t p) {
                            return p == one ? m : 1;
                        };
                        for (n[0] = 0; n[0] < l[0]->orbitals.size();
                             n[0] += step(0))
                            for (n[1] = 0; n[1] < l[1]->orbitals.size();
                                 n[1] += step(1))
                                for (n[2] = 0; n[2] < l[2]->orbitals.size();
                                     n[2] += step(2)) {
                                    std::array<std::size_t, 3> t;
                                    for (std::size_t p = 0; p < 3; ++p)
                                        t[p] = l[p]->orbitals[n[p]];
                                    std::sort(t.rbegin(), t.rend());
                                    weights[t] += orderings * m;
                                }
                        for (const auto& [t, weight] : weights)
                            triples.push_back({t[0], t[1], t[2], weight});
                    }
            return triples;
        }
    }
}
