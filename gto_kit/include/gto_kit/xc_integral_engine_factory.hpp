/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_INTEGRAL_ENGINE_FACTORY_HPP
#define NIEDOIDA_XC_KIT_XC_INTEGRAL_ENGINE_FACTORY_HPP

#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/ao_value_engine_factory.hpp"
#include "core_kit/symmetry_data.hpp"
#include "xc_kit/xc_functional.hpp"
#include "xc_kit/xc_methods.hpp"
#include "grid_kit/grid_factory.hpp"

#include <optional>

namespace niedoida {
    namespace gto {
        class XCIntegralEngineFactory: 
            public core::QuasiOneElectronIntegralEngineFactory {
        public:
            // The non-local correlation VV10 and the grid it is integrated on.
            struct NonLocalCorrelation {
                xc::VV10Parameters parameters;
                std::shared_ptr<const grid::GridFactory> grid_factory;
            };

            XCIntegralEngineFactory(
                std::shared_ptr<const grid::GridFactory> grid_factory,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                const xc::XCFunctional&,
                std::size_t cache_size,
                bool grid_response = true,
                std::optional<NonLocalCorrelation> vv10 = std::nullopt);

            // With a symmetry of the SCF (core::System::scf_symmetry) an
            // engine that uses it (SymmetricXCIntegralEngine).
            Product make(std::shared_ptr<const core::System>) const;

        private:
            // the engine for the points of the grid, and of that of VV10, that
            // are unique under the operations of the reduction which the
            // grid has
            Product make(std::shared_ptr<const core::System>,
                         core::Reduction) const;

            std::shared_ptr<const grid::GridFactory> _grid_factory;
            std::shared_ptr<const core::AOValueEngineFactory> _ao_value_engine_factory;
            xc::XCFunctional _xc_functional;
            std::size_t _cache_size;
            bool _grid_response;
            std::optional<NonLocalCorrelation> _vv10;
        };
    }
}

#endif
