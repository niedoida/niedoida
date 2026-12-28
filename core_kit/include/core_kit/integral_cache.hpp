/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_INTEGRAL_CACHE_HPP
#define NIEDOIDA_CORE_KIT_INTEGRAL_CACHE_HPP

#include <memory>
#include <vector>

#include "core_kit/system.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/two_electron_operator.hpp"

namespace niedoida {

    namespace core {

        template <class Request>
        class RequestCache;

        /**
         * @brief Keeps two-electron integrals in memory.
         *
         * The integrals belong to one operator and to one geometry: a system
         * whose atoms move needs a new cache. They are kept as they are
         * computed until the cache is full, and are never replaced.
         *
         * calc() may be called by several threads at a time, each with its
         * own integral engine.
         */
        class IntegralCache {
        public:
            /// max_size is in bytes, and includes the index of the integrals.
            /// The memory is taken as the cache fills.
            IntegralCache(
                std::shared_ptr<const System> system,
                std::size_t max_size,
                const TwoElectronOperator& op = {});

            /// Writes the hit ratio to the log.  All the processes have to
            /// destroy it together, except when an exception does.
            ~IntegralCache();

            /// The same as engine.calc(requests), but takes the integrals it
            /// has from memory and keeps those the engine computes. The
            /// engine has to be one of op().
            void calc(const TwoElectronIntegralEngine& engine,
                      std::vector<Request>& requests);

            const TwoElectronOperator& op() const { return m_op; }

            /// in bytes, as in the constructor
            std::size_t max_size() const;

            /// the memory in use, in bytes
            std::size_t size() const;

            /// the number of the integral blocks found in the cache, and of
            /// those that had to be computed, by this process
            unsigned long no_hits() const;
            unsigned long no_misses() const;

        private:
            const TwoElectronOperator m_op;
            const std::unique_ptr<RequestCache<Request>> m_cache;
        };

        /// The same for the three-centre integrals of density fitting
        class ACDIntegralCache {
        public:
            ACDIntegralCache(
                std::shared_ptr<const System> system,
                std::size_t max_size);

            ~ACDIntegralCache();

            void calc_ACD(const QuasiTwoElectronIntegralEngine& engine,
                          std::vector<ACDRequest>& requests);

            std::size_t max_size() const;
            std::size_t size() const;
            unsigned long no_hits() const;
            unsigned long no_misses() const;

        private:
            const std::unique_ptr<RequestCache<ACDRequest>> m_cache;
        };
    }
}

#endif
