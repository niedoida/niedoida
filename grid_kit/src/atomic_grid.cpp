/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/atomic_grid.hpp"

#include "grid_kit/grid_integral_implementation.hpp"
#include "grid_kit/grid_utils.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/threadpool.hpp"
#include "symmetry_kit/symmetry_utils.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <mutex>
#include <utility>

namespace {
    using namespace niedoida;

    constexpr unsigned GRID_SIZE = 1024;

    // the (point, shell) pairs of the block with the point in the range
    // of the shell
    std::size_t no_shell_points(const core::Grid::Block& block)
    {
        std::size_t n = 0;
        for (std::uint64_t w : block.shell_points)
            n += std::popcount(w);
        return n;
    }

    inline double diff_norm(const double* NIEDOIDA_RESTRICT const p,
                            const double* NIEDOIDA_RESTRICT const q)
    {
        const double dx = p[0] - q[0];
        const double dy = p[1] - q[1];
        const double dz = p[2] - q[2];

        return dx * dx + dy * dy + dz * dz;
    }

    // Drops the points of the block with a weight at or below threshold
    // or in the range of no shell, and then the shells with no point left;
    // block becomes null when no point is left.
    void trim(std::shared_ptr<core::Grid::Block>& block, double threshold)
    {
        const std::size_t no_shells = block->shells.size();
        const std::size_t nw = block->no_words();
        constexpr std::size_t W = core::Grid::Block::points_per_word;

        // the points in the range of some shell
        std::vector<std::uint64_t> in_range(nw, 0);
        for (std::size_t i = 0; i < no_shells; ++i)
            for (std::size_t w = 0; w < nw; ++w)
                in_range[w] |= block->shell_points[i * nw + w];

        std::vector<std::size_t> kept;
        kept.reserve(block->size);
        for (std::size_t j = 0; j < block->size; ++j)
            if (block->weights(j) > threshold &&
                ((in_range[j / W] >> (j % W)) & 1))
                kept.push_back(j);

        if (kept.empty()) {
            block = std::shared_ptr<core::Grid::Block>();
            return;
        }

        if (kept.size() == block->size)
            return;

        block = block->subset(kept);
    }

    constexpr std::size_t no_slot = std::numeric_limits<std::size_t>::max();

    // The block of the points members (point p of block ag[b] for each
    // (b, p)), with the shells in range of them; slot is scratch of at
    // least the largest shell index + 1 entries, all no_slot, and is left
    // so.
    std::shared_ptr<core::Grid::Block>
    gather(const std::vector<std::shared_ptr<core::Grid::Block>>& ag,
           const std::vector<std::pair<std::size_t, std::size_t>>& members,
           std::vector<std::size_t>& slot)
    {
        std::shared_ptr<core::Grid::Block> block(
            new core::Grid::Block(members.size()));
        block->atom = ag[members[0].first]->atom;

        std::vector<std::size_t> shells;
        for (std::size_t k = 0; k < members.size(); ++k) {
            const auto [b, p] = members[k];
            const core::Grid::Block& source = *ag[b];
            block->coords.col(k) = source.coords.col(p);
            block->weights(k) = source.weights(p);
            for (std::size_t i = 0; i < source.shells.size(); ++i) {
                const std::size_t q = source.shells[i];
                if (slot[q] == no_slot && source.in_range(i, p)) {
                    slot[q] = 0;
                    shells.push_back(q);
                }
            }
        }

        std::sort(shells.begin(), shells.end());
        for (std::size_t i = 0; i < shells.size(); ++i)
            slot[shells[i]] = i;

        block->set_shells(shells);
        for (std::size_t k = 0; k < members.size(); ++k) {
            const auto [b, p] = members[k];
            const core::Grid::Block& source = *ag[b];
            for (std::size_t i = 0; i < source.shells.size(); ++i)
                if (source.in_range(i, p))
                    block->set_in_range(slot[source.shells[i]], k);
        }

        for (std::size_t q : shells)
            slot[q] = no_slot;

        return block;
    }

    void rebatch(const std::vector<std::shared_ptr<core::Grid::Block>>& ag,
                 std::size_t chunk_size,
                 std::vector<std::shared_ptr<core::Grid::Block>>& oag)
    {
        oag.clear();

        const std::size_t no_blocks = ag.size();

        std::vector<std::size_t> no_points(no_blocks);

        std::size_t max_no_points = 0;
        for (std::size_t b = 0; b < no_blocks; ++b) {
            const std::size_t n = ag[b]->size;
            no_points[b] = n;
            if (n > max_no_points)
                max_no_points = n;
        }

        // taken[b * max_no_points + p]: point p of block b is in a batch
        std::vector<char> taken(no_blocks * max_no_points, 0);

        std::size_t no_shells = 0;
        for (const std::shared_ptr<core::Grid::Block>& block : ag)
            if (!block->shells.empty())
                no_shells = std::max(no_shells, block->shells.back() + 1);
        std::vector<std::size_t> slot(no_shells, no_slot);

        // the points of a batch
        std::vector<std::pair<std::size_t, std::size_t>> members;
        members.reserve(chunk_size);

        for (std::size_t b = 0; b < no_blocks; ++b) {
            char* taken_b = &taken[b * max_no_points];
            const std::size_t no_points_b = no_points[b];
            for (std::size_t p = 0; p < no_points_b; ++p) {

                if (taken_b[p])
                    continue;

                taken_b[p] = true;

                members.clear();
                members.emplace_back(b, p);

                const double* const q = &(ag[b]->coords(0, p));

                for (std::size_t i = 1; i < chunk_size; ++i) {

                    double min_d = std::numeric_limits<double>::max();

                    bool found = false;
                    std::size_t min_b = 0;
                    std::size_t min_p = 0;

                    std::size_t tried = 0;

                    for (std::size_t bb = b; bb < no_blocks; ++bb) {
                        const std::size_t no_points_bb = no_points[bb];
                        const char* taken_bb = &taken[bb * max_no_points];
                        for (std::size_t pp = 0; pp < no_points_bb; ++pp) {
                            if (taken_bb[pp])
                                continue;

                            tried += 1;
                            if (tried > 512)
                                goto done;

                            const double* const r = &(ag[bb]->coords(0, pp));

                            const double d = diff_norm(q, r);

                            if (d < min_d) {
                                min_d = d;
                                min_b = bb;
                                min_p = pp;
                                found = true;
                            }
                        }
                    }

                done:

                    // every point is in a batch
                    if (!found)
                        break;

                    taken[min_b * max_no_points + min_p] = true;
                    members.emplace_back(min_b, min_p);
                }

                oag.push_back(gather(ag, members, slot));
            }
        }
    }
}

namespace niedoida {
    namespace grid {

        std::size_t AtomicGrid::no_blocks() const
        {
            if (!_blocks.get())
                create_grid();

            return _blocks->size();
        }

        std::shared_ptr<const core::Grid::Block>
        AtomicGrid::get_block(std::size_t block) const
        {
            if (!_blocks.get())
                create_grid();

            return (*_blocks)[block];
        }

        void
        AtomicGrid::add_weight_gradient(const Block& block,
                                        const double* f,
                                        Eigen::Ref<Eigen::MatrixXd> g) const
        {
            if (block.atom == NO_ATOM)
                throw std::logic_error("grid block without an atom");

            _pf->add_gradient(block.atom,
                              block.size,
                              block.coords.data(),
                              block.weights.data(),
                              f,
                              g);
        }

        void AtomicGrid::create_grid() const
        {
            io::Log::Section section("molecular grid construction");

            _blocks.reset(new std::vector<std::shared_ptr<Block>>());

            const std::size_t n = _system->atoms.size();

            // the blocks of every atom
            std::vector<std::vector<std::shared_ptr<Block>>> atom_blocks(n);

            // radial shells per subgrid of rebatch; every atom with points
            // left gets at least one subgrid, also when fewer than
            // subgrid_size of its shells survived the trimming
            const std::size_t subgrid_size = 10;

            // safety factor of the smallest weight below
            const double margin = 10;

            // Builds the blocks of atom a.  Without concurrent_atoms(),
            // make_atomic_grid runs for one atom at a time.
            std::mutex make_mutex;
            auto build_atom = [&](std::size_t a) {
                if (_symmetry && _symmetry->unique_atom(a) != a)
                    return;

                std::vector<std::shared_ptr<Block>> shells;
                {
                    std::unique_lock<std::mutex> lock(make_mutex,
                                                      std::defer_lock);
                    if (!concurrent_atoms())
                        lock.lock();
                    shells = make_atomic_grid(a, *_pf);
                }

                std::size_t no_points = 0;
                for (const std::shared_ptr<Block>& block : shells)
                    no_points += block->size;

                // At a point p with a smaller weight than this the XC
                // integrators would drop all the functions, as no
                // |phi_k(p)| exceeds _max_ao_value.  The margin is for the
                // derivatives, which they compare as well, and for functions
                // that are largest away from the nuclei.
                const double min_weight =
                    xc_ao_threshold(no_points) /
                    (margin * _max_ao_value * _max_ao_value);

                // Only the points that stand for others are kept. Their
                // weights are multiplied at the end, so that they and
                // their images are dropped below as from the whole grid.
                if (_symmetry)
                    for (const std::shared_ptr<Block>& block : shells)
                        for (std::size_t p = 0; p < block->size; ++p)
                            if (!_symmetry->multiplicity(a, block->coords.col(p)))
                                block->weights(p) = 0;

                // The points where no shell is significant and those with a
                // negligible weight are dropped before the partitioning,
                // which leaves the weights of the others as they are, and
                // those it gives a negligible weight after it.
                for (std::shared_ptr<Block>& block : shells) {
                    // trim and rebatch carry the atom over to their blocks
                    block->atom = a;

                    trim(block, min_weight);
                    if (!block)
                        continue;
                    (*_pf)(a,
                           block->size,
                           block->coords.data(),
                           block->weights.data());
                    trim(block, min_weight);
                }

                shells.erase(std::remove(shells.begin(), shells.end(), nullptr),
                             shells.end());

                no_points = 0;
                for (const std::shared_ptr<Block>& block : shells)
                    if (!_symmetry)
                        no_points += block->size;
                    else
                        for (std::size_t p = 0; p < block->size; ++p) {
                            const std::size_t m =
                                _symmetry->multiplicity(a, block->coords.col(p));
                            no_points += m;
                            block->weights(p) *= double(m * _symmetry->no_images(a));
                        }

                const std::size_t no_subgrids =
                    shells.empty()
                        ? 0
                        : std::max<std::size_t>(1, shells.size() / subgrid_size);

                std::vector<std::shared_ptr<Block>>& blocks = atom_blocks[a];
                for (std::size_t i = 0; i < no_subgrids; ++i) {
                    const std::vector<std::shared_ptr<Block>> subgrid(
                        shells.begin() + i * subgrid_size,
                        i != no_subgrids - 1
                            ? shells.begin() + (i + 1) * subgrid_size
                            : shells.end());

                    std::vector<std::shared_ptr<Block>> rebatched;
                    rebatch(subgrid, GRID_SIZE, rebatched);

                    blocks.insert(blocks.end(), rebatched.begin(), rebatched.end());
                }

                for (const std::shared_ptr<Block>& block : blocks)
                    block->no_atom_points = no_points;
            };

            misc::GlobalThreadPool::instance().run(n, build_atom);

            // the points of the whole grid
            std::size_t no_grid_points = 0;

            for (std::size_t a = 0; a < n; ++a) {
                if (_symmetry && _symmetry->unique_atom(a) != a)
                    continue;

                if (!atom_blocks[a].empty())
                    no_grid_points += atom_blocks[a].front()->no_atom_points *
                                      (_symmetry ? _symmetry->no_images(a) : 1);

                std::size_t no_points = 0;

                double no_block_shells = 0;
                double no_point_shells = 0;

                for (const std::shared_ptr<Block>& block : atom_blocks[a]) {
                    assert(block->atom == a);
                    _blocks->push_back(block);

                    no_points += block->size;
                    no_block_shells += block->shells.size();
                    no_point_shells += no_shell_points(*block);
                }

                const std::size_t no_blocks = atom_blocks[a].size();

                io::Log::instance().write(io::Logger::VERBOSE, "atom", a);
                io::Log::instance().write(
                    io::Logger::VERBOSE, "no_points", no_points);
                io::Log::instance().write(
                    io::Logger::VERBOSE, "no_blocks", no_blocks);
                if (no_points != 0) {
                    io::Log::instance().write(io::Logger::VERBOSE,
                                              "average_shells_per_point",
                                              no_point_shells / no_points);
                    io::Log::instance().write(io::Logger::VERBOSE,
                                              "average_shells_per_block",
                                              no_block_shells / no_blocks);
                }
            }

            if (_symmetry)
                for (std::size_t a = 0; a < n; ++a)
                    if (const std::size_t b = _symmetry->unique_atom(a); b != a)
                        image_of_atom(a, b);

            grid_built();

            double nss = 0;
            double nssb = 0;
            std::size_t np = 0;

            for (std::size_t b = 0; b < _blocks->size(); ++b) {
                const Block& block = *(*_blocks)[b];
                np += block.size;
                nssb += block.shells.size();
                nss += no_shell_points(block);
            }

            io::Log::instance().write(
                io::Logger::TERSE, "no_points", no_grid_points);
            if (_symmetry) {
                io::Log::instance().write(io::Logger::TERSE,
                                          "no_symmetry_operations",
                                          _symmetry->order());
                io::Log::instance().write(
                    io::Logger::TERSE, "no_unique_points", np);
            }
            io::Log::instance().write(
                io::Logger::TERSE, "no_blocks", _blocks->size());
            if (np != 0) {
                io::Log::instance().write(
                    io::Logger::TERSE, "average_shells_per_point", nss / np);
                io::Log::instance().write(io::Logger::TERSE,
                                          "average_shells_per_block",
                                          nssb / _blocks->size());
            }
        }
    }
}
