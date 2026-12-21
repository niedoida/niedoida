/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/atomic_grid.hpp"

#include "grid_kit/grid_utils.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/threadpool.hpp"
#include "symmetry_kit/symmetry_utils.hpp"

#include <algorithm>
#include <atomic>
#include <cassert>
#include <exception>
#include <limits>
#include <mutex>
#include <set>

namespace {
    using namespace niedoida;

    constexpr unsigned GRID_SIZE = 1024;

    inline double diff_norm(const double* NIEDOIDA_RESTRICT const p,
                            const double* NIEDOIDA_RESTRICT const q)
    {
        const double dx = p[0] - q[0];
        const double dy = p[1] - q[1];
        const double dz = p[2] - q[2];

        return dx * dx + dy * dy + dz * dz;
    }

    void trim(std::shared_ptr<core::Grid::Block>& block, double threshold)
    {
        std::size_t diet_block_size = 0;
        for (std::size_t j = 0; j < block->size; ++j)
            if (block->weights(j) > threshold &&
                block->significant_shells[j].size() != 0)
                diet_block_size += 1;

        if (diet_block_size == 0) {
            block = std::shared_ptr<core::Grid::Block>();
            return;
        }

        std::shared_ptr<core::Grid::Block> diet_block(
            new core::Grid::Block(diet_block_size));
        diet_block->atom = block->atom;
        std::size_t k = 0;
        for (std::size_t j = 0; j < block->size; ++j) {
            if (block->weights[j] > threshold &&
                block->significant_shells[j].size() != 0) {
                diet_block->coords.col(k) = block->coords.col(j);
                diet_block->weights(k) = block->weights(j);
                diet_block->significant_shells[k] =
                    block->significant_shells[j];

                k += 1;
            }
        }

        block = diet_block;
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

        for (std::size_t b = 0; b < no_blocks; ++b) {
            char* taken_b = &taken[b * max_no_points];
            const std::size_t no_points_b = no_points[b];
            for (std::size_t p = 0; p < no_points_b; ++p) {

                if (taken_b[p])
                    continue;

                taken_b[p] = true;

                std::shared_ptr<core::Grid::Block> block(
                    new core::Grid::Block(chunk_size));
                block->atom = ag[b]->atom;

                block->coords.col(0) = ag[b]->coords.col(p);
                block->weights[0] = ag[b]->weights[p];
                block->significant_shells[0].swap(ag[b]->significant_shells[p]);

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

                    if (!found) {
                        // every point is in a batch: drop the unused end
                        trim(block, std::numeric_limits<double>::epsilon());
                        break;
                    } else {
                        taken[min_b * max_no_points + min_p] = true;

                        block->coords.col(i) = ag[min_b]->coords.col(min_p);
                        block->weights[i] = ag[min_b]->weights[min_p];
                        block->significant_shells[i].swap(
                            ag[min_b]->significant_shells[min_p]);
                    }
                }

                if (!!block) {
                    std::set<std::size_t> t;
                    for (std::size_t i = 0; i < block->size; ++i)
                        t.insert(block->significant_shells[i].begin(),
                                 block->significant_shells[i].end());
                    std::vector<std::size_t>& v =
                        block->block_significant_shells;
                    v.reserve(t.size());
                    std::copy(t.begin(), t.end(), std::back_inserter(v));
                    oag.push_back(block);
                }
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

            // The points where no shell is significant are dropped before
            // the partitioning, which leaves the weights of the others as
            // they are; then those with a negligible weight.
            const double threshold = std::numeric_limits<double>::epsilon();

            // Builds the blocks of atom a.  Without concurrent_atoms(),
            // make_atomic_grid runs for one atom at a time.
            std::mutex make_mutex;
            auto build_atom = [&](std::size_t a) {
                std::vector<std::shared_ptr<Block>> shells;
                {
                    std::unique_lock<std::mutex> lock(make_mutex,
                                                      std::defer_lock);
                    if (!concurrent_atoms())
                        lock.lock();
                    shells = make_atomic_grid(a, *_pf);
                }

                for (std::shared_ptr<Block>& block : shells) {
                    // trim and rebatch carry the atom over to their blocks
                    block->atom = a;

                    trim(block, threshold);
                    if (!block)
                        continue;
                    (*_pf)(a,
                           block->size,
                           block->coords.data(),
                           block->weights.data());
                    trim(block, threshold);
                }

                shells.erase(std::remove(shells.begin(), shells.end(), nullptr),
                             shells.end());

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
            };

            // Each task builds whole atoms, one after another; an exception
            // in a task stops the others and is rethrown here.
            {
                std::atomic<std::size_t> next_atom(0);
                std::mutex error_mutex;
                std::exception_ptr error;

                const std::size_t no_tasks =
                    std::min(n, misc::GlobalThreadPool::no_threads());

                misc::ThreadPool& pool = misc::GlobalThreadPool::instance();

                for (std::size_t t = 0; t < no_tasks; ++t)
                    pool.schedule([&]() {
                        try {
                            for (std::size_t a = next_atom++; a < n;
                                 a = next_atom++)
                                build_atom(a);
                        } catch (...) {
                            next_atom = n;
                            std::lock_guard<std::mutex> lock(error_mutex);
                            if (!error)
                                error = std::current_exception();
                        }
                    });

                pool.wait();

                if (error)
                    std::rethrow_exception(error);
            }

            for (std::size_t a = 0; a < n; ++a) {
                std::size_t no_points = 0;

                double no_block_shells = 0;
                double no_point_shells = 0;

                for (const std::shared_ptr<Block>& block : atom_blocks[a]) {
                    assert(block->atom == a);
                    _blocks->push_back(block);

                    no_points += block->size;
                    no_block_shells += block->block_significant_shells.size();

                    for (std::size_t p = 0; p < block->size; ++p)
                        no_point_shells += block->significant_shells[p].size();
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

            grid_built();

            double nss = 0;
            double nssb = 0;
            std::size_t np = 0;

            for (std::size_t b = 0; b < _blocks->size(); ++b) {
                const Block& block = *(*_blocks)[b];
                np += block.size;
                nssb += block.block_significant_shells.size();
                for (std::size_t p = 0; p < block.size; ++p)
                    nss += block.significant_shells[p].size();
            }

            io::Log::instance().write(io::Logger::TERSE, "no_points", np);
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
