/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "gto_kit/default_integral_engines.hpp"

namespace niedoida {
    std::shared_ptr<const core::OneElectronIntegralEngineFactory>
    create_one_e_ie_factory(const Config& /*config*/,
                            const InputData& input_data)
    {
        return std::shared_ptr<const core::OneElectronIntegralEngineFactory>(
            new gto::DefaultOneElectronIntegralEngineFactory(
                input_data.integration_params.threshold));
    }
}
