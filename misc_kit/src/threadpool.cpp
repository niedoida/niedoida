/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/threadpool.hpp"

#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace niedoida {
    namespace misc {

        ThreadPool::ThreadPool(std::size_t no_threads)
        {
            _threads.reserve(no_threads);

            try {
                for (std::size_t n = 0; n < no_threads; ++n)
                    _threads.emplace_back(
                        &ThreadPool::_run_tasks, this, std::get_terminate());
            } catch (const std::system_error& e) {
                // the destructor of a running std::thread ends the program
                _join();
                throw std::system_error(
                    e.code(),
                    "cannot start thread " +
                        std::to_string(_threads.size() + 1) + " of " +
                        std::to_string(no_threads) +
                        ", too little memory or too many processes");
            } catch (...) {
                _join();
                throw;
            }
        }

        ThreadPool::~ThreadPool() { _join(); }

        void ThreadPool::_join()
        {
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _shutdown = true;
            }

            _work_to_do.notify_all();

            for (std::thread& t : _threads)
                t.join();
        }

        void ThreadPool::run(std::size_t no_tasks,
                             const std::function<void(std::size_t)>& task)
        {
            std::unique_lock<std::mutex> lock(_mutex);

            _task = &task;
            _no_tasks = no_tasks;
            _next_task = 0;

            _work_to_do.notify_all();

            _work_done.wait(lock, [this] {
                return _next_task == _no_tasks && _no_running == 0;
            });

            if (_error)
                std::rethrow_exception(std::exchange(_error, nullptr));
        }

        void ThreadPool::_run_tasks(std::terminate_handler on_terminate)
        {
            // with Visual C++ each thread has its own
            std::set_terminate(on_terminate);

            std::unique_lock<std::mutex> lock(_mutex);

            for (;;) {
                _work_to_do.wait(lock, [this] {
                    return _shutdown || _next_task != _no_tasks;
                });

                if (_next_task == _no_tasks)
                    return;

                const std::size_t n = _next_task++;
                ++_no_running;

                lock.unlock();

                std::exception_ptr error;
                try {
                    (*_task)(n);
                } catch (const std::runtime_error&) {
                    error = std::current_exception();
                } catch (const std::logic_error&) {
                    error = std::current_exception();
                }

                lock.lock();

                if (error) {
                    if (!_error)
                        _error = std::move(error);
                    _next_task = _no_tasks;
                }

                if (--_no_running == 0 && _next_task == _no_tasks)
                    _work_done.notify_one();
            }
        }

        std::size_t GlobalThreadPool::no_threads() { return _no_threads; }

        void GlobalThreadPool::no_threads(std::size_t n)
        {
            if (n != _no_threads) {
                _tp.reset(nullptr);
                _no_threads = n;
            }
        }

        ThreadPool& GlobalThreadPool::instance()
        {
            if (!_tp)
                _tp.reset(new ThreadPool(_no_threads));

            return *_tp.get();
        }

        std::size_t GlobalThreadPool::_no_threads =
            std::thread::hardware_concurrency()
                ? std::thread::hardware_concurrency()
                : 1;

        std::unique_ptr<ThreadPool> GlobalThreadPool::_tp;
    }
}
