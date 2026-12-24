/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

namespace {
    using namespace niedoida;

    // max_no_radial_points by default.  With these the default grids of the
    // three mappings have about the same number of points (within 13%) and are
    // equally accurate: 1.3 to 1.8 microhartree on average, over 16 molecules
    // with elements from H to I (B3LYP).  logm needs the most shells, as many
    // of them are close to the nucleus, where they have few points, or out of
    // the range of the basis functions.
    unsigned default_no_radial_points(InputData::RadialMapping mapping)
    {
        switch (mapping) {
        case InputData::KOESTER_RADIAL_MAPPING:
            return 85;
        case InputData::TREUTLER_RADIAL_MAPPING:
            return 70;
        case InputData::LOGM_RADIAL_MAPPING:
            break;
        }
        return 110;
    }
}

namespace niedoida {
    std::shared_ptr<const grid::GridFactory>
    create_grid_factory(const InputData& input_data,
                        const xc::XCFunctional& xc_functional,
                        std::shared_ptr<const core::AOValueEngineFactory>
                            ao_value_engine_factory)
    {
        grid::GridFactory::GridType grid_type;

        switch (input_data.grid_params.grid_type) {
        case InputData::SIMPLE_GRID:
            grid_type = grid::GridFactory::SIMPLE_GRID;
            break;
        case InputData::PRUNED_GRID:
            grid_type = grid::GridFactory::PRUNED_GRID;
            break;
        case InputData::ANGULAR_S_ADAPTIVE_GRID:
            grid_type = grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID;
            break;
        case InputData::ANGULAR_RHO0_ADAPTIVE_GRID:
            grid_type = grid::GridFactory::ANGULAR_RHO0_ADAPTIVE_GRID;
            break;
        case InputData::ANGULAR_VXC0_ADAPTIVE_GRID:
            grid_type = grid::GridFactory::ANGULAR_VXC0_ADAPTIVE_GRID;
            break;
        case InputData::FULL_RHO0_ADAPTIVE_GRID:
            grid_type = grid::GridFactory::FULL_RHO0_ADAPTIVE_GRID;
            break;
        }

        grid::GridFactory::AngularGridType angular_grid_type;

        switch (input_data.grid_params.angular_grid_type) {
        case InputData::GAUSS_LEGENDRE_ANGULAR_GRID:
            angular_grid_type = grid::GridFactory::GAUSS_LEGENDRE_ANGULAR_GRID;
            break;
        case InputData::LEBEDEV_LAIKOV_ANGULAR_GRID:
            angular_grid_type = grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID;
            break;
        }

        grid::GridFactory::RadialMappingType radial_mapping =
            grid::GridFactory::LOGM_RADIAL_MAPPING;

        switch (input_data.grid_params.radial_mapping) {
        case InputData::LOGM_RADIAL_MAPPING:
            radial_mapping = grid::GridFactory::LOGM_RADIAL_MAPPING;
            break;
        case InputData::KOESTER_RADIAL_MAPPING:
            radial_mapping = grid::GridFactory::KOESTER_RADIAL_MAPPING;
            break;
        case InputData::TREUTLER_RADIAL_MAPPING:
            radial_mapping = grid::GridFactory::TREUTLER_RADIAL_MAPPING;
            break;
        }

        return std::make_shared<grid::GridFactory>(
            ao_value_engine_factory,
            &gto::gto_shell_range,
            xc_functional,
            grid_type,
            angular_grid_type,
            input_data.grid_params.accuracy,
            input_data.grid_params.max_no_radial_points.value_or(
                default_no_radial_points(
                    input_data.grid_params.radial_mapping)),
            input_data.grid_params.max_no_angular_points,
            radial_mapping);
    }
}
