/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

namespace niedoida {
    std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory>
    create_xc_ie_factory(const InputData& input_data,
                         const xc::XCMethod& xc_method,
                         std::shared_ptr<const grid::GridFactory> grid_factory,
                         std::shared_ptr<const core::AOValueEngineFactory>
                             ao_value_engine_factory)
    {
        // without it the engine finds a size
        std::optional<std::size_t> ao_cache_size =
            input_data.grid_params.cache_size;
        if (ao_cache_size)
            *ao_cache_size *= storage_unit_factor(input_data);

        // what the caches of the two-electron integrals, those that
        // create_fm_gen_factory() makes, may take
        const InputData::IntegrationParams& ip = input_data.integration_params;
        const bool density_fitting = !input_data.aux_basis_set_name.empty();
        const core::TwoElectronOperator exchange =
            exact_exchange_operator(xc_method);
        std::size_t integral_caches =
            density_fitting ? ip.aux_cache_size : ip.cache_size;
        if (!exchange.zero() && (density_fitting || exchange.range_separated()))
            integral_caches += ip.cache_size;
        integral_caches *= storage_unit_factor(input_data);

        std::optional<gto::XCIntegralEngineFactory::NonLocalCorrelation> vv10;
        if (xc_method.vv10) {
            // a grid of the same kind, with fewer points
            InputData vv10_data = input_data;
            InputData::GridParams& gp = vv10_data.grid_params;
            gp.max_no_radial_points = gp.vv10_max_no_radial_points;
            gp.max_no_angular_points = gp.vv10_max_no_angular_points;

            // VV10 is a functional of the density, and its time grows with
            // the square of the number of points: its grid is not adapted to
            // the rest of the functional, unless the type of grid asks for it
            const bool adapt_to_functional =
                gp.grid_type == InputData::ANGULAR_VXC0_ADAPTIVE_GRID;

            vv10 = {*xc_method.vv10,
                    create_grid_factory(vv10_data,
                                        adapt_to_functional
                                            ? xc_method.functional
                                            : xc::XCFunctional(),
                                        ao_value_engine_factory)};
        }

        return std::make_shared<gto::XCIntegralEngineFactory>(
            grid_factory,
            ao_value_engine_factory,
            xc_method.functional,
            ao_cache_size,
            input_data.grid_params.weights_gradient,
            std::move(vv10),
            integral_caches);
    }
}
