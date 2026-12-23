/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

namespace niedoida {
    std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory>
    create_xc_ie_factory(const InputData& input_data,
                         const xc::XCFunctional& xc_functional,
                         std::shared_ptr<const grid::GridFactory> grid_factory,
                         std::shared_ptr<const core::AOValueEngineFactory>
                             ao_value_engine_factory)
    {
        const std::size_t ao_cache_size =
            input_data.grid_params.cache_size * storage_unit_factor(input_data);

        return std::make_shared<gto::XCIntegralEngineFactory>(
            grid_factory,
            ao_value_engine_factory,
            xc_functional,
            ao_cache_size,
            input_data.grid_params.weights_gradient);
    }
}
