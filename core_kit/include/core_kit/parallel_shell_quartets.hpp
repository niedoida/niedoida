/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_PARALLEL_SHELL_QUARTETS_HPP
#define NIEDOIDA_CORE_KIT_PARALLEL_SHELL_QUARTETS_HPP

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <exception>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
#include <immintrin.h>
#endif

#include <Eigen/Core>
#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>

#include "core_kit/shell_quartet.hpp"
#include "misc_kit/threadpool.hpp"

namespace niedoida {
    namespace core {

        // The number of tasks for_each_shell_quartet runs, one on each
        // thread of the global thread pool: the bound of the task numbers
        // it passes to its body.
        inline std::size_t no_shell_quartet_tasks()
        {
            return std::max<std::size_t>(1, misc::GlobalThreadPool::no_threads());
        }

        // Which of the shell quartets for_each_shell_quartet visits: those
        // of one of no_shares processes, or all of them by default.
        struct ShellQuartetShare {
            std::size_t share = 0;
            std::size_t no_shares = 1;
        };

        // The share of this process among those of comm.  What the processes
        // add up over their shares has to be summed, see sum_shares.
        inline ShellQuartetShare
        shell_quartet_share(const boost::mpi::communicator& comm)
        {
            return {std::size_t(comm.rank()), std::size_t(comm.size())};
        }

        // Calls body(sq, task) for each shell quartet index sq from first up
        // to last, and returns when all the calls are done.  The calls run
        // in no_shell_quartet_tasks() tasks on the threads of the global
        // thread pool, task = 0, 1, ... telling which; each task takes the
        // next chunk_size consecutive quartets whenever it is done with its
        // last, so which quartets a task gets changes from run to run.  With
        // a single task the calls are made in order, in the calling thread.
        // If a call throws, the tasks take no more quartets, and the first
        // exception is rethrown here.
        //
        // With a share given, only the quartets of that share are visited:
        // the shares deal the chunks out in turn, so that each gets its part
        // of the expensive quartets, which come in long runs.  first and
        // last have to be the same for all the shares, i.e. come from the
        // same list of significant pairs in every process.
        //
        // body runs in several threads at once, so it may change only what
        // belongs to its task (accumulators of its own, say, to be added up
        // when this returns) or what a mutex guards; sums then differ from
        // those of one task, and from run to run, by rounding.  Accumulators
        // of each task cost memory the size of the result times the number
        // of tasks, so large results, such as the derivatives of the J and K
        // matrices with respect to every atom, are better added to holding
        // a SpinMutex (see core_kit/shell_quartet_blocks.hpp).  Not to be called
        // from a task of the global thread pool, whose wait() would then
        // wait for its caller.
        template <typename Iterator, typename Body>
        void for_each_shell_quartet(Iterator first,
                                    const Iterator last,
                                    Body body,
                                    const ShellQuartetShare& share = {},
                                    const std::size_t chunk_size = 16)
        {
            const std::size_t no_tasks = no_shell_quartet_tasks();

            // the next chunk of the share, empty if there are no more
            const auto take_chunk = [&](std::vector<ShellQuartetIndex>& chunk) {
                chunk.clear();
                for (; first != last && chunk.size() < chunk_size; ++first)
                    chunk.push_back(*first);
                if (share.no_shares > 1)
                    first += (share.no_shares - 1) * chunk_size;
            };

            if (share.no_shares > 1)
                first += share.share * chunk_size;

            if (no_tasks == 1) {
                std::vector<ShellQuartetIndex> chunk;
                chunk.reserve(chunk_size);
                for (take_chunk(chunk); !chunk.empty(); take_chunk(chunk))
                    for (const ShellQuartetIndex& sq : chunk)
                        body(sq, std::size_t(0));
                return;
            }

            std::mutex mutex;
            std::exception_ptr error;

            const auto task = [&](const std::size_t t) {
                std::vector<ShellQuartetIndex> chunk;
                chunk.reserve(chunk_size);
                try {
                    for (;;) {
                        {
                            std::lock_guard<std::mutex> lock(mutex);
                            if (error)
                                return;
                            take_chunk(chunk);
                        }
                        if (chunk.empty())
                            return;
                        for (const ShellQuartetIndex& sq : chunk)
                            body(sq, t);
                    }
                } catch (...) {
                    std::lock_guard<std::mutex> lock(mutex);
                    if (!error)
                        error = std::current_exception();
                }
            };

            misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
            for (std::size_t t = 0; t < no_tasks; ++t)
                pool.schedule([&task, t]() { task(t); });
            pool.wait();

            if (error)
                std::rethrow_exception(error);
        }

        // The sum of what the tasks of for_each_shell_quartet added up, each
        // to a matrix of its own, over the tasks and the processes of comm.
        // All the processes have to call it, and all get the same matrix.
        inline Eigen::MatrixXd
        sum_shares(const boost::mpi::communicator& comm,
                   const std::vector<Eigen::MatrixXd>& of_tasks)
        {
            Eigen::MatrixXd sum = of_tasks.front();
            for (std::size_t t = 1; t < of_tasks.size(); ++t)
                sum += of_tasks[t];

            if (comm.size() > 1)
                boost::mpi::all_reduce(comm,
                                       boost::mpi::inplace(sum.data()),
                                       int(sum.size()),
                                       std::plus<double>());
            return sum;
        }

        // A mutex for the tasks of for_each_shell_quartet to hold while they
        // add to what they share, for much less time than it takes a thread
        // to go to sleep and wake up again, which is what a std::mutex makes
        // a thread that finds it locked do.  A thread waits for a SpinMutex
        // by spinning, yielding now and then in case the holder is not
        // running.  Each takes a cache line of its own, so that mutexes of
        // neighbouring atoms, say, do not share one.
        class alignas(64) SpinMutex {
        public:
            void lock() noexcept
            {
                while (m_locked.exchange(true, std::memory_order_acquire))
                    for (unsigned n = 1; m_locked.load(std::memory_order_relaxed); ++n) {
                        if (n % 1024 == 0)
                            std::this_thread::yield();
                        else
                            pause();
                    }
            }

            bool try_lock() noexcept
            {
                return !m_locked.load(std::memory_order_relaxed) &&
                       !m_locked.exchange(true, std::memory_order_acquire);
            }

            void unlock() noexcept { m_locked.store(false, std::memory_order_release); }

        private:
            static void pause() noexcept
            {
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
                _mm_pause();
#endif
            }

            std::atomic<bool> m_locked{false};
        };
    }
}

#endif
