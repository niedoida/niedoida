/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/threadpool.hpp"

#include <boost/test/unit_test.hpp>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <future>
#include <new>
#include <stdexcept>
#include <thread>
#include <vector>

#ifndef _WIN32
#    include <sys/wait.h>
#    include <unistd.h>
#endif

using niedoida::misc::ThreadPool;

namespace {
    // Fails, instead of waiting for ever, if f does not return in a minute.
    template <typename F> void in_time(F f)
    {
        std::promise<void> done;
        std::future<void> future = done.get_future();
        std::thread watchdog([&future] {
            if (future.wait_for(std::chrono::minutes(1)) !=
                std::future_status::ready) {
                std::fputs("a thread pool hangs\n", stderr);
                std::_Exit(1);
            }
        });
        f();
        done.set_value();
        watchdog.join();
    }
}

BOOST_AUTO_TEST_SUITE(threadpool_test)

BOOST_AUTO_TEST_CASE(every_task_runs_once)
{
    in_time([] {
        ThreadPool pool(4);
        for (std::size_t n : {0, 1, 3, 4, 100}) {
            std::vector<std::atomic<int>> no_calls(n);
            pool.run(n, [&](std::size_t i) { ++no_calls[i]; });
            for (std::size_t i = 0; i < n; ++i)
                BOOST_CHECK_EQUAL(no_calls[i], 1);
        }
    });
}

BOOST_AUTO_TEST_CASE(tasks_run_at_the_same_time)
{
    in_time([] {
        ThreadPool pool(4);
        std::atomic<int> no_running = 0;
        pool.run(4, [&](std::size_t) {
            ++no_running;
            while (no_running < 4)
                std::this_thread::yield();
        });
        BOOST_CHECK_EQUAL(no_running, 4);
    });
}

// The exception has to reach the caller, after the other tasks have ended, and
// the pool has to stay usable.  It used to end the program.
BOOST_AUTO_TEST_CASE(exception_reaches_the_caller)
{
    in_time([] {
        ThreadPool pool(4);
        for (int repeat = 0; repeat < 100; ++repeat) {
            std::atomic<int> no_ended = 0;
            BOOST_CHECK_THROW(pool.run(4,
                                       [&](std::size_t i) {
                                           if (i == 2)
                                               throw std::runtime_error("");
                                           std::this_thread::sleep_for(
                                               std::chrono::microseconds(100));
                                           ++no_ended;
                                       }),
                              std::runtime_error);
            const int n = no_ended;
            BOOST_CHECK_LE(n, 3);

            int sum = 0;
            pool.run(1, [&](std::size_t) { sum = 1; });
            BOOST_CHECK_EQUAL(sum, 1);
            BOOST_CHECK_EQUAL(no_ended, n);
        }
    });
}

BOOST_AUTO_TEST_CASE(all_tasks_throw)
{
    in_time([] {
        ThreadPool pool(4);
        for (int repeat = 0; repeat < 100; ++repeat)
            BOOST_CHECK_THROW(
                pool.run(20, [](std::size_t) { throw std::runtime_error(""); }),
                std::runtime_error);
    });
}

BOOST_AUTO_TEST_CASE(no_tasks_are_started_after_an_exception)
{
    in_time([] {
        ThreadPool pool(1);
        int no_calls = 0;
        BOOST_CHECK_THROW(pool.run(10,
                                   [&](std::size_t i) {
                                       ++no_calls;
                                       if (i == 3)
                                           throw std::runtime_error("");
                                   }),
                          std::runtime_error);
        BOOST_CHECK_EQUAL(no_calls, 4);
    });
}

#ifndef _WIN32
// An allocation that fails in a task ends the program through the terminate
// handler, and nothing is destroyed on the way, as a matrix may not survive it.
BOOST_AUTO_TEST_CASE(bad_alloc_is_not_caught)
{
    const pid_t child = fork();
    BOOST_REQUIRE(child != -1);

    if (child == 0) {
        struct Matrix {
            ~Matrix() { std::_Exit(3); }
        };

        alarm(60);
        std::set_terminate([] {
            try {
                std::rethrow_exception(std::current_exception());
            } catch (const std::bad_alloc&) {
                std::_Exit(2);
            } catch (...) {
            }
            std::_Exit(4);
        });

        ThreadPool pool(4);
        try {
            pool.run(4, [](std::size_t i) {
                Matrix matrix;
                if (i == 2)
                    throw std::bad_alloc();
                for (;;)
                    std::this_thread::sleep_for(std::chrono::seconds(1));
            });
        } catch (const std::runtime_error&) {
        }
        std::_Exit(5);
    }

    int status = 0;
    BOOST_REQUIRE_EQUAL(waitpid(child, &status, 0), child);
    BOOST_REQUIRE(WIFEXITED(status));
    BOOST_CHECK_EQUAL(WEXITSTATUS(status), 2);
}
#endif

BOOST_AUTO_TEST_SUITE_END()
