/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/dispersion.hpp"
#include "niedoida/niedoida.hpp"

namespace niedoida {
    unsigned storage_unit_factor(const InputData& input_data)
    {
        unsigned f = 1;
        switch (input_data.units.storage_unit) {
        case InputData::Units::STORAGE_UNIT_GIGABYTE:
            f *= 1024;
        case InputData::Units::STORAGE_UNIT_MEGABYTE:
            f *= 1024;
        case InputData::Units::STORAGE_UNIT_KILOBYTE:
            f *= 1024;
        case InputData::Units::STORAGE_UNIT_BYTE:
            f *= 1;
            break;
        }

        return f;
    }

    std::optional<xc::D3Parameters>
    d3_parameters(const InputData& input_data)
    {
        if (input_data.dispersion_correction !=
            InputData::DISPERSION_CORRECTION_GRIMME_D3)
            return std::nullopt;

        // check_input makes sure there are parameters
        return input_data.theory.method().d3.value();
    }

    double d3_energy(const xc::D3Parameters& d3,
                     const core::System& system,
                     Eigen::MatrixXd* gradient)
    {
        const double alpha6 = 14;
        const double alpha8 = alpha6 + 2;

        return core::grimme_d3(system,
                               d3.rs6,
                               d3.rs8,
                               alpha6,
                               alpha8,
                               d3.s6,
                               d3.s8,
                               gradient);
    }
}
