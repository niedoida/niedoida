/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_PER_THREAD_HPP
#define NIEDOIDA_MISC_KIT_PER_THREAD_HPP

#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <thread>

namespace niedoida {
    namespace misc {
        // One object of type T for each thread that asks for one, made by
        // the factory on the first request of the thread: scratch that a
        // const member function keeps between its calls without sharing it
        // between threads.
        template <typename T>
        class PerThread {
        public:
            typedef std::function<std::unique_ptr<T>()> Factory;

            PerThread() : _make([] { return std::make_unique<T>(); }) {}

            explicit PerThread(Factory make) : _make(std::move(make)) {}

            PerThread(const PerThread&) = delete;
            PerThread& operator=(const PerThread&) = delete;

            // the object of the calling thread
            T& local() const
            {
                const std::thread::id id = std::this_thread::get_id();

                std::lock_guard<std::mutex> lock(_mutex);

                std::unique_ptr<T>& object = _objects[id];
                if (!object)
                    object = _make();

                return *object;
            }

        private:
            Factory _make;

            mutable std::mutex _mutex;
            mutable std::map<std::thread::id, std::unique_ptr<T>> _objects;
        };
    }
}

#endif
