/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_THREADPOOL_HPP
#define NIEDOIDA_MISC_KIT_THREADPOOL_HPP

#include <condition_variable>
#include <cstddef>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace niedoida {
    namespace misc {
        class ThreadPool {
        public:
            ThreadPool(const ThreadPool&) = delete;
            ThreadPool& operator=(const ThreadPool&) = delete;

            // Throws std::system_error if a thread cannot be started, for
            // want of memory for its stack, for example.
            explicit ThreadPool(std::size_t no_threads);
            ~ThreadPool();

            // Calls task(0), ..., task(no_tasks - 1) on the threads of the
            // pool, each when a thread is free, and returns when all the
            // calls are done.
            //
            // If some of them throw a std::runtime_error or a
            // std::logic_error, the first one is rethrown here, after the
            // calls already running have ended; the others are not made.
            // Any other exception ends the program with std::terminate, as
            // if there were nothing to catch it.  This is for
            // std::bad_alloc, after which the matrices of Eigen are not safe
            // to destroy, see niedoida/failure_handler.hpp.
            //
            // It allocates no memory.  Not to be called from a task, which
            // would wait for itself, nor from two threads at once.
            void run(std::size_t no_tasks,
                     const std::function<void(std::size_t)>& task);

        private:
            std::vector<std::thread> _threads;

            // guards everything below
            std::mutex _mutex;
            std::condition_variable _work_to_do;
            std::condition_variable _work_done;

            const std::function<void(std::size_t)>* _task = nullptr;
            std::size_t _no_tasks = 0;
            // the first of the tasks not started yet
            std::size_t _next_task = 0;
            std::size_t _no_running = 0;
            std::exception_ptr _error;

            bool _shutdown = false;

            void _run_tasks(std::terminate_handler on_terminate);
            void _join();
        };

        class GlobalThreadPool {
        public:
            static std::size_t no_threads();
            static void no_threads(std::size_t);

            static ThreadPool& instance();

        private:
            static std::size_t _no_threads;

            static std::unique_ptr<ThreadPool> _tp;
        };
    }
}

#endif
