/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/integral_cache.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <exception>
#include <functional>
#include <mutex>
#include <shared_mutex>
#include <tuple>

#include <boost/mpi.hpp>
#include <boost/unordered/unordered_flat_map.hpp>

#include "core_kit/basis_set_info.hpp"
#include "io_kit/io_kit.hpp"

namespace niedoida {

    namespace core {

        template <class Request>
        class RequestCache {
        public:
            using Index = decltype(Request::shells);

            static constexpr std::size_t no_centres =
                std::tuple_size<Index>::value;

            /// the sizes of the shells at each of the centres
            using ShellSizes =
                std::array<std::vector<std::size_t>, no_centres>;

            RequestCache(const ShellSizes& shell_sizes, std::size_t max_size) :
                m_shell_sizes(shell_sizes), m_max_size(max_size)
            {
            }

            template <class CalcMissing>
            void calc(std::vector<Request>& requests,
                      const CalcMissing& calc_missing)
            {
                std::vector<const double*> found;
                found.reserve(requests.size());

                {
                    // a full cache does not change any more
                    std::shared_lock<std::shared_mutex> lock(m_mutex,
                                                             std::defer_lock);
                    if (!m_full.load(std::memory_order_acquire))
                        lock.lock();

                    for (const Request& r : requests) {
                        const auto i = m_blocks.find(r.shells);
                        found.push_back(i == m_blocks.end() ? nullptr
                                                            : i->second);
                    }
                }

                std::vector<const Request*> missing;
                for (std::size_t i = 0; i < requests.size(); ++i) {
                    Request& r = requests[i];
                    if (found[i]) {
                        std::copy_n(found[i], no_integrals(r), r.results);
                        r.done = true;
                    } else
                        missing.push_back(&r);
                }

                // once for all the requests, as the threads share the counters
                m_no_hits.fetch_add(requests.size() - missing.size(),
                                    std::memory_order_relaxed);
                m_no_misses.fetch_add(missing.size(),
                                      std::memory_order_relaxed);

                if (missing.empty())
                    return;

                calc_missing(requests);

                if (!m_full.load(std::memory_order_relaxed))
                    store(missing);
            }

            std::size_t max_size() const { return m_max_size; }

            std::size_t size() const
            {
                std::shared_lock<std::shared_mutex> lock(m_mutex);
                return m_data_size + index_size(m_blocks.bucket_count());
            }

            unsigned long no_hits() const { return m_no_hits; }

            unsigned long no_misses() const { return m_no_misses; }

            void write_statistics() const
            {
                // The other processes, which may know nothing about the
                // exception, would not come to all_reduce.
                if (std::uncaught_exceptions() > 0)
                    return;

                const boost::mpi::communicator comm;
                const unsigned long hits = boost::mpi::all_reduce(
                    comm, no_hits(), std::plus<unsigned long>());
                const unsigned long misses = boost::mpi::all_reduce(
                    comm, no_misses(), std::plus<unsigned long>());
                const double searches = double(hits) + double(misses);

                // not every generator of matrices comes to use its cache
                if (searches == 0)
                    return;

                io::Log::instance().write(
                    io::Logger::NORMAL, "integral cache searches", searches);
                io::Log::instance().write(io::Logger::NORMAL,
                                          "integral cache hit ratio",
                                          double(hits) / searches);
            }

        private:
            struct Hash {
                std::size_t operator()(const Index& shells) const
                {
                    // the map mixes the bits
                    std::uint64_t h = 0;
                    for (const std::uint64_t s : shells)
                        h = ((h << 16) | (h >> 48)) ^ s;
                    return std::size_t(h);
                }
            };

            using Blocks =
                boost::unordered_flat_map<Index, const double*, Hash>;

            static std::size_t index_size(std::size_t no_slots)
            {
                // a byte of metadata for every slot
                return no_slots * (sizeof(typename Blocks::value_type) + 1);
            }

            std::size_t no_integrals(const Request& r) const
            {
                std::size_t n = 1;
                for (std::size_t c = 0; c < no_centres; ++c)
                    n *= m_shell_sizes[c][r.shells[c]];
                return n;
            }

            void store(const std::vector<const Request*>& requests)
            {
                std::size_t n = 0;
                for (const Request* r : requests)
                    n += no_integrals(*r);

                const std::size_t size = n * sizeof(double);
                if (size > m_max_size) {
                    const std::unique_lock<std::shared_mutex> lock(m_mutex);
                    m_full.store(true, std::memory_order_release);
                    return;
                }

                // the integrals are copied before the other threads have to
                // wait
                std::unique_ptr<double[]> data(new double[n]);
                double* p = data.get();
                for (const Request* r : requests)
                    p = std::copy_n(r->results, no_integrals(*r), p);

                const std::unique_lock<std::shared_mutex> lock(m_mutex);

                if (m_full.load(std::memory_order_relaxed))
                    return;

                // the index doubles when it runs out of slots
                std::size_t no_slots = m_blocks.bucket_count();
                if (m_blocks.size() + requests.size() > m_blocks.max_load())
                    no_slots = 2 * std::max(no_slots, requests.size());

                if (m_data_size + size + index_size(no_slots) > m_max_size) {
                    m_full.store(true, std::memory_order_release);
                    return;
                }

                const double* block = data.get();
                for (const Request* r : requests) {
                    m_blocks.try_emplace(r->shells, block);
                    block += no_integrals(*r);
                }
                m_data.push_back(std::move(data));
                m_data_size += size;
            }

            const ShellSizes m_shell_sizes;
            const std::size_t m_max_size;

            mutable std::shared_mutex m_mutex;
            // where the integrals of the shells are in m_data
            Blocks m_blocks;
            std::vector<std::unique_ptr<double[]>> m_data;
            std::size_t m_data_size = 0;

            // no more integrals are stored
            std::atomic<bool> m_full = false;

            std::atomic<unsigned long> m_no_hits = 0;
            std::atomic<unsigned long> m_no_misses = 0;
        };

        IntegralCache::IntegralCache(std::shared_ptr<const System> system,
                                     std::size_t max_size,
                                     const TwoElectronOperator& op) :
            m_op(op),
            m_cache([&] {
                const std::vector<std::size_t> s =
                    BasisSetInfo(system->basis_set).m_shell_sizes;
                return std::make_unique<RequestCache<Request>>(
                    RequestCache<Request>::ShellSizes{s, s, s, s}, max_size);
            }())
        {
        }

        IntegralCache::~IntegralCache() { m_cache->write_statistics(); }

        void IntegralCache::calc(const TwoElectronIntegralEngine& engine,
                                 std::vector<Request>& requests)
        {
            m_cache->calc(requests, [&engine](std::vector<Request>& r) {
                engine.calc(r);
            });
        }

        std::size_t IntegralCache::max_size() const
        {
            return m_cache->max_size();
        }

        std::size_t IntegralCache::size() const { return m_cache->size(); }

        unsigned long IntegralCache::no_hits() const
        {
            return m_cache->no_hits();
        }

        unsigned long IntegralCache::no_misses() const
        {
            return m_cache->no_misses();
        }

        ACDIntegralCache::ACDIntegralCache(std::shared_ptr<const System> system,
                                           std::size_t max_size) :
            m_cache([&] {
                const std::vector<std::size_t> s =
                    BasisSetInfo(system->basis_set).m_shell_sizes;
                const std::vector<std::size_t> aux =
                    BasisSetInfo(*system->aux_basis_set).m_shell_sizes;
                return std::make_unique<RequestCache<ACDRequest>>(
                    RequestCache<ACDRequest>::ShellSizes{aux, s, s}, max_size);
            }())
        {
        }

        ACDIntegralCache::~ACDIntegralCache() { m_cache->write_statistics(); }

        void
        ACDIntegralCache::calc_ACD(const QuasiTwoElectronIntegralEngine& engine,
                                   std::vector<ACDRequest>& requests)
        {
            m_cache->calc(requests, [&engine](std::vector<ACDRequest>& r) {
                engine.calc_ACD(r);
            });
        }

        std::size_t ACDIntegralCache::max_size() const
        {
            return m_cache->max_size();
        }

        std::size_t ACDIntegralCache::size() const { return m_cache->size(); }

        unsigned long ACDIntegralCache::no_hits() const
        {
            return m_cache->no_hits();
        }

        unsigned long ACDIntegralCache::no_misses() const
        {
            return m_cache->no_misses();
        }
    }
}
