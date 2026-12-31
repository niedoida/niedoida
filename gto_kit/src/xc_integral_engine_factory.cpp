/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/xc_integral_engine_factory.hpp"

#include "core_kit/core_utils.hpp"
#include "core_kit/grid.hpp"
#include "gto_kit/symmetric_xc_integral_engine.hpp"
#include "gto_kit/vv10_integral_engine.hpp"
#include "gto_kit/xc_integral_engine.hpp"

#include "gto_kit/gto_utils.hpp"
#include "io_kit/log.hpp"

#include <utility>
#include <vector>

namespace niedoida {
    namespace gto {
        XCIntegralEngineFactory::XCIntegralEngineFactory(
            std::shared_ptr<const grid::GridFactory> grid_factory,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            const xc::XCFunctional& xc_functional,
            std::size_t cache_size,
            bool grid_response,
            std::optional<NonLocalCorrelation> vv10) :
            _grid_factory(grid_factory),
            _ao_value_engine_factory(ao_value_engine_factory),
            _xc_functional(xc_functional),
            _cache_size(cache_size),
            _grid_response(grid_response),
            _vv10(std::move(vv10))
        {
        }

        XCIntegralEngineFactory::Product XCIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system) const
        {
            if (!system->scf_symmetry)
                return make(system, core::Reduction::none);

            std::vector<std::shared_ptr<const grid::GridFactory>> grid_factories = {
                _grid_factory};
            if (_vv10)
                grid_factories.push_back(_vv10->grid_factory);

            // the engine may outlive this factory
            return std::make_unique<SymmetricXCIntegralEngine>(
                system,
                std::move(grid_factories),
                [factory = *this, system](core::Reduction reduction) {
                    return factory.make(system, reduction);
                });
        }

        XCIntegralEngineFactory::Product XCIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system,
            core::Reduction reduction) const
        {
            const std::shared_ptr<const grid::GridSymmetry> symmetry =
                _grid_factory->symmetry(*system, reduction);
            std::unique_ptr<core::Grid> grid(_grid_factory->make(system, symmetry));

            std::unique_ptr<core::QuasiOneElectronIntegralEngine> vv10;
            if (_vv10) {
                io::Log::Section section("vv10");
                const std::shared_ptr<const grid::GridSymmetry> vv10_symmetry =
                    _vv10->grid_factory->symmetry(*system, reduction);
                vv10 = std::make_unique<VV10IntegralEngine>(
                    system,
                    _vv10->grid_factory->make(system, vv10_symmetry),
                    _ao_value_engine_factory,
                    _vv10->parameters,
                    _cache_size,
                    _grid_response,
                    vv10_symmetry);
            }

            return std::unique_ptr<core::QuasiOneElectronIntegralEngine>(
                new XCIntegralEngine(system,
                                     std::move(grid),
                                     _ao_value_engine_factory,
                                     _xc_functional,
                                     _cache_size,
                                     _grid_response,
                                     std::move(vv10),
                                     symmetry));
        }
    }
}
