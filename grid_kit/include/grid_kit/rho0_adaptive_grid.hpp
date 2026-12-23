/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_RHO0_ADAPTIVE_GRID_HPP
#define NIEDOIDA_GRID_KIT_RHO0_ADAPTIVE_GRID_HPP

#include "grid_kit/product_grid.hpp"
#include "grid_kit/grid_integral_implementation.hpp"
#include "core_kit/ao_value_engine_factory.hpp"
#include "misc_kit/per_thread.hpp"

namespace niedoida {
    namespace grid {
        class Rho0AdaptiveGrid: public ProductGrid {
        public:
            Rho0AdaptiveGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf, 
                std::unique_ptr<RadialGrid> rg,
                std::unique_ptr<SphericalGrid> sg,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                double accuracy,
                std::size_t max_no_radial_grid_points,
                std::size_t max_spherical_grid_size);

        protected:
            std::size_t spherical_grid_size(std::size_t a, double r, const PartitionFunction&, const SphericalGrid&) const override;

            bool concurrent_atoms() const override { return true; }

        private:
            // what a thread choosing angular grids keeps between the radial
            // shells of the atom it works on
            struct Scratch {
                Scratch(std::shared_ptr<const core::System> system,
                        const core::AOValueEngineFactory& f) :
                    integrals(system, f.make(system))
                {
                }

                GridIntegralImplementation integrals;

                // the atom of the last shell, and the index of its
                // angular grid
                std::size_t prev_atom = 0;
                std::size_t prev_grid_index = 0;
            };

            double _density(const Grid::Block& block,
                            const GridIntegralImplementation& integrals) const;

            const Eigen::MatrixXd _density_matrix;
            std::vector<unsigned> _atomic_numbers;

            double _accuracy;
            std::size_t _max_spherical_grid_size;

            misc::PerThread<Scratch> _scratch;
        };
    }
}

#endif
