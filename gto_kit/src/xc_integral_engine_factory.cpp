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
                return make(system, nullptr);

            // the engine may outlive this factory
            return std::make_unique<SymmetricXCIntegralEngine>(
                system,
                _grid_factory,
                [factory = *this, system](
                    std::shared_ptr<const grid::GridSymmetry> symmetry) {
                    return factory.make(system, symmetry);
                });
        }

        XCIntegralEngineFactory::Product XCIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const grid::GridSymmetry> symmetry) const
        {
            std::unique_ptr<core::Grid> grid(_grid_factory->make(system, symmetry));

            // its double sum over the points takes the whole grid
            std::unique_ptr<core::QuasiOneElectronIntegralEngine> vv10;
            if (_vv10) {
                io::Log::Section section("vv10");
                vv10 = std::make_unique<VV10IntegralEngine>(
                    system,
                    _vv10->grid_factory->make(system),
                    _ao_value_engine_factory,
                    _vv10->parameters,
                    _cache_size,
                    _grid_response);
            }

            return std::unique_ptr<core::QuasiOneElectronIntegralEngine>(
                new XCIntegralEngine(system,
                                     std::move(grid),
                                     _ao_value_engine_factory,
                                     _xc_functional,
                                     _cache_size,
                                     _grid_response,
                                     std::move(vv10)));
        }
    }
}
