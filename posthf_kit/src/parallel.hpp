/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_PARALLEL_HPP
#define NIEDOIDA_POSTHF_KIT_PARALLEL_HPP

// Loops over niedoida's global thread pool.

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <exception>
#include <memory>
#include <mutex>
#include <utility>

#include <boost/mpi/communicator.hpp>

#include "misc_kit/threadpool.hpp"

namespace niedoida {
    namespace posthf {

        // std::allocator, except that a vector's elements without an
        // initial value are left uninitialized: the memory of a large
        // tensor is touched first by the threads that fill it
        template <typename T>
        struct UninitializedAllocator : std::allocator<T> {
            template <typename U> struct rebind {
                using other = UninitializedAllocator<U>;
            };
            template <typename U> void construct(U* p) noexcept
            {
                ::new (static_cast<void*>(p)) U;
            }
            template <typename U, typename... Args>
            void construct(U* p, Args&&... args)
            {
                ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...);
            }
        };

        /// The number of threads of the global thread pool, at least 1.
        inline std::size_t no_threads()
        {
            return std::max<std::size_t>(1,
                                         misc::GlobalThreadPool::no_threads());
        }

        /// Runs F(0), ..., F(NO_WORKERS - 1) at the same time on the
        /// global thread pool and waits for all of them.  Rethrows the
        /// first exception.
        template <typename F> void parallel_workers(std::size_t no_workers, F f)
        {
            if (no_workers == 1) {
                f(std::size_t(0));
                return;
            }
            std::mutex mutex;
            std::exception_ptr error;
            misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
            for (std::size_t t = 0; t < no_workers; ++t)
                pool.schedule([&f, &mutex, &error, t]() {
                    try {
                        f(t);
                    } catch (...) {
                        std::lock_guard<std::mutex> lock(mutex);
                        if (!error)
                            error = std::current_exception();
                    }
                });
            pool.wait();
            if (error)
                std::rethrow_exception(error);
        }

        /// Runs F(begin, end) on equal chunks of [0, N), one for each
        /// thread of the global pool, and waits for all of them.
        template <typename F> void parallel_for(std::size_t n, F f)
        {
            const std::size_t no_chunks = std::min(n, no_threads());
            if (no_chunks == 0)
                return;
            parallel_workers(no_chunks, [&](std::size_t t) {
                f(n * t / no_chunks, n * (t + 1) / no_chunks);
            });
        }

        /// Deals the numbers 0, ..., N - 1 out to threads, one by one.
        class TaskCounter {
        public:
            explicit TaskCounter(std::size_t n) : m_next(0), m_end(n) {}

            /// the next number in I, or false if there are no more
            bool take(std::size_t& i)
            {
                i = m_next.fetch_add(1, std::memory_order_relaxed);
                return i < m_end;
            }

        private:
            std::atomic<std::size_t> m_next;
            const std::size_t m_end;
        };

        /// Runs F(i) for every i < N on the global thread pool, each
        /// thread taking the next i when it is done with its last.
        template <typename F> void parallel_tasks(std::size_t n, F f)
        {
            if (n == 0)
                return;
            TaskCounter tasks(n);
            parallel_workers(std::min(n, no_threads()), [&](std::size_t) {
                for (std::size_t i; tasks.take(i);)
                    f(i);
            });
        }

        /// Throws std::runtime_error(MESSAGE) in all processes if OK is
        /// false in any, so that none waits for one that gave up.
        void require_in_all(const boost::mpi::communicator& comm,
                            bool ok,
                            const char* message);
    }
}

#endif
