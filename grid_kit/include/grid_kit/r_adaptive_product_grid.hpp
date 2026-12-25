/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_R_ADAPTIVE_PRODUCT_GRID_HPP
#define NIEDOIDA_GRID_KIT_R_ADAPTIVE_PRODUCT_GRID_HPP

#include "grid_kit/radial_mapping.hpp"
#include "grid_kit/rho0_adaptive_grid.hpp"

#include <functional>
#include <memory>
#include <optional>

namespace niedoida {
    namespace grid {
        /*
         * Rho0AdaptiveGrid with the number of radial shells of every atom
         * adapted as well: the smallest one with which the integrals of the
         * promolecular density and of its XC energy over the atom agree within
         * accuracy with those with the next smaller and the next larger
         * number.  An atom that needs more shells than the radial grid of the
         * constructor has gets that radial grid.
         */
        class RAdaptiveProductGrid : public Rho0AdaptiveGrid {
        public:
            // the radial mapping of an element, by its atomic number
            typedef std::function<std::unique_ptr<RadialMapping>(unsigned)>
                RadialMappingFactory;

            // radial_mapping is the mapping of the radial grid rg
            RAdaptiveProductGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf,
                std::unique_ptr<RadialGrid> rg,
                RadialMappingFactory radial_mapping,
                std::unique_ptr<SphericalGrid> sg,
                std::shared_ptr<const core::AOValueEngineFactory>
                    ao_value_engine_factory,
                double accuracy,
                std::size_t max_no_radial_grid_points,
                std::size_t max_spherical_grid_size,
                const xc::XCFunctional& xc_functional = {});

        protected:
            misc::Quadrature
            radial_grid(std::size_t a,
                        const PartitionFunction&,
                        const SphericalGrid&,
                        std::optional<std::size_t> no_shells) const override;

        private:
            std::shared_ptr<const core::System> _system;
            RadialMappingFactory _radial_mapping;
            double _accuracy;
        };
    }
}

#endif
