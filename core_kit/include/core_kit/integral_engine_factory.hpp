/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_INTEGRAL_ENGINE_FACTORY
#define NIEDOIDA_CORE_KIT_INTEGRAL_ENGINE_FACTORY

#include "factory.hpp"
#include "integral_engine.hpp"
#include "two_electron_operator.hpp"

#include <filesystem>
#include <map>
#include <stdexcept>

namespace niedoida {

    namespace core {

        class OneElectronIntegralEngineFactory: 
            public Factory<OneElectronIntegralEngine> {
        };

        class TwoElectronIntegralEngineFactory: 
            public Factory<TwoElectronIntegralEngine> {
        public:
            using Factory<TwoElectronIntegralEngine>::make;

            /// The engine for the integrals of the given operator.  Unless
            /// overridden, only the electron repulsion 1 / r is available.
            virtual Product make(std::shared_ptr<const System> system,
                                 const TwoElectronOperator& op) const
            {
                if (op != TwoElectronOperator())
                    throw std::logic_error(
                        "integrals of this two-electron operator are not "
                        "available from this integral engine");
                return make(system);
            }
        };

        class QuasiOneElectronIntegralEngineFactory: 
            public Factory<QuasiOneElectronIntegralEngine> {
        };

        class QuasiTwoElectronIntegralEngineFactory: 
            public Factory<QuasiTwoElectronIntegralEngine> {
        };

        class PoissonTwoElectronIntegralEngineFactory: 
            public Factory<PoissonTwoElectronIntegralEngine> {
        };

        class PostHFQuasiTwoElectronIntegralEngineFactory: 
            public Factory<QuasiTwoElectronIntegralEngine> {
        };

        class TwoElectronDiskIntegralEngineFactory: 
            public TwoElectronIntegralEngineFactory {
        public:
            TwoElectronDiskIntegralEngineFactory(
                TwoElectronDiskIntegralEngine::StorageType,
                const std::filesystem::path&,
                std::shared_ptr<const TwoElectronIntegralEngineFactory>,
                double threshold);

            using TwoElectronIntegralEngineFactory::make;
            Product make(std::shared_ptr<const System>) const;

        private:
            const TwoElectronDiskIntegralEngine::StorageType _storage_type;
            const std::filesystem::path _path;
            const std::shared_ptr<const TwoElectronIntegralEngineFactory> _ints_factory;
            const double _threshold;
            typedef std::map<std::shared_ptr<const System>, std::filesystem::path> SystemPathMap;
            mutable SystemPathMap _existing_files;
        };

        class TwoElectronInCoreIntegralEngineFactory: 
            public TwoElectronIntegralEngineFactory {
        public:
            TwoElectronInCoreIntegralEngineFactory(
                std::shared_ptr<const TwoElectronIntegralEngineFactory>,
                std::size_t max_size,
                double threshold);

            using TwoElectronIntegralEngineFactory::make;
            Product make(std::shared_ptr<const System>) const;

        private:
            const std::shared_ptr<const TwoElectronIntegralEngineFactory> _ints_factory;
            const std::size_t _max_size;
            const double _threshold;
            typedef std::map<std::shared_ptr<const System>, 
                             std::shared_ptr<TwoElectronInCoreIntegralEngine> > SystemEngineMap;
            mutable SystemEngineMap _existing_engines;
        };

        class TwoElectronIntegralCacheFactory: 
            public TwoElectronIntegralEngineFactory {
        public:
            TwoElectronIntegralCacheFactory(
                std::shared_ptr<const TwoElectronIntegralEngineFactory>,
                std::size_t max_size);

            using TwoElectronIntegralEngineFactory::make;
            Product make(std::shared_ptr<const System>) const;

        private:
            const std::shared_ptr<const TwoElectronIntegralEngineFactory> _ints_factory;
            const std::size_t _max_size;
        };

    }
}

#endif
