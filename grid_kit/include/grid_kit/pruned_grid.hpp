/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_PRUNED_GRID_HPP
#define NIEDOIDA_GRID_KIT_PRUNED_GRID_HPP

#include "grid_kit/product_grid.hpp"

namespace niedoida {
    namespace grid {
        // The radial shells near the nucleus get angular grids of 1/16, 1/4
        // and 1/2 of spherical_grid_size points, those further out of
        // spherical_grid_size points; none gets a larger one than for
        // max_spherical_grid_size points.  The bounds of angular_bounds()
        // hold as well.
        class PrunedGrid: public ProductGrid {
        public:
            PrunedGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf, 
                std::unique_ptr<RadialGrid> rg,
                std::unique_ptr<SphericalGrid> sg,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                std::size_t spherical_grid_size,
                std::size_t max_spherical_grid_size,
                bool meta_gga = false);

        protected:
            std::size_t spherical_grid_size(std::size_t a, double r, const PartitionFunction&, const SphericalGrid&) const override;

            bool concurrent_atoms() const override { return true; }

        private:
            std::shared_ptr<const core::System> _system;
            std::size_t _spherical_grid_size;
            std::size_t _max_spherical_grid_size;
            bool _meta_gga;
        };
    }
}

#endif
