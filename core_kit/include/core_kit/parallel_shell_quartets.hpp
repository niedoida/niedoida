/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_PARALLEL_SHELL_QUARTETS_HPP
#define NIEDOIDA_CORE_KIT_PARALLEL_SHELL_QUARTETS_HPP

#include <algorithm>
#include <cstddef>
#include <exception>
#include <mutex>
#include <vector>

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
        // body runs in several threads at once, so it may change only what
        // belongs to its task: accumulators of its own, say, to be added up
        // when this returns; the sums then differ from those of one task,
        // and from run to run, by rounding.  Not to be called from a task of
        // the global thread pool, whose wait() would then wait for its
        // caller.
        template <typename Iterator, typename Body>
        void for_each_shell_quartet(Iterator first,
                                    const Iterator last,
                                    Body body,
                                    const std::size_t chunk_size = 16)
        {
            const std::size_t no_tasks = no_shell_quartet_tasks();

            if (no_tasks == 1) {
                for (; first != last; ++first) {
                    const ShellQuartetIndex sq = *first;
                    body(sq, std::size_t(0));
                }
                return;
            }

            std::mutex mutex;
            std::exception_ptr error;

            const auto task = [&](const std::size_t t) {
                std::vector<ShellQuartetIndex> chunk;
                chunk.reserve(chunk_size);
                try {
                    for (;;) {
                        chunk.clear();
                        {
                            std::lock_guard<std::mutex> lock(mutex);
                            if (error)
                                return;
                            for (; first != last && chunk.size() < chunk_size; ++first)
                                chunk.push_back(*first);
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
    }
}

#endif
