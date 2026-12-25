/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_PRODUCT_GRID_HPP
#define NIEDOIDA_GRID_KIT_PRODUCT_GRID_HPP


#include "misc_kit/quadratures.hpp"
#include "grid_kit/atomic_grid.hpp"
#include "core_kit/ao_value_engine_factory.hpp"

#include <optional>

namespace niedoida {
    namespace grid {
        class RadialGrid {
        public:
            virtual ~RadialGrid() = default;

            virtual misc::Quadrature operator ()(const core::AtomicBasisSet&) const = 0;
        };

        class SphericalGrid {
        public:
            virtual ~SphericalGrid() = default;

            virtual const std::vector<std::size_t> allowed_sizes() const = 0;

            // The index in allowed_sizes() of the smallest grid with at
            // least no_points points; throws std::invalid_argument if all
            // the grids are smaller.
            std::size_t size_index(std::size_t no_points) const;

            virtual std::shared_ptr<core::Grid::Block> operator ()(
                std::size_t a, 
                double r,
                std::size_t no_points,
                double threshold) const = 0;

            // Whether any shell of basis functions may exceed threshold
            // somewhere on the sphere of radius r around atom a; if not,
            // operator () gives a block without shells there.
            virtual bool
            in_range(std::size_t a, double r, double threshold) const = 0;
        };

        // The angular grid of every radial shell of every atom of a
        // product grid: angular_indices[a][i] indexes
        // SphericalGrid::allowed_sizes() for radial shell i of atom a, or is
        // no_angular_grid for a shell that no basis function has reached at
        // any geometry so far, which has no points.
        // GridFactory has the grid of the first geometry of a system
        // record it and the grids of later geometries reuse it, so that the
        // adaptive grids do not choose their angular grids anew while the
        // atoms move; the energy on the grid then changes smoothly with the
        // geometry, and the analytic gradient is its derivative.
        struct AngularLayout {
            static constexpr std::size_t no_angular_grid = std::size_t(-1);

            std::vector<std::vector<std::size_t>> angular_indices;

            // every atom has been recorded
            bool complete = false;
        };

        class ProductGrid: public AtomicGrid {
        public:
            ProductGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf, 
                std::unique_ptr<RadialGrid> rg,
                std::unique_ptr<SphericalGrid> sg,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory);

            // Before the grid is built: if layout is complete, the grid
            // takes its angular grids from it instead of choosing them
            // with spherical_grid_size; otherwise the grid records the ones
            // it chooses in it.  A grid adds to a complete layout the
            // radial shells that come into the range of a basis function
            // for the first time.
            void set_angular_layout(std::shared_ptr<AngularLayout> layout);

        protected:
            // The radial shells of atom a, by default those the RadialGrid
            // of the constructor gives its element.  no_shells is the number
            // of shells the atom had at the first geometry, if the grid takes
            // its angular grids from there: the shells must be the same.
            virtual misc::Quadrature
            radial_grid(std::size_t a,
                        const PartitionFunction&,
                        const SphericalGrid&,
                        std::optional<std::size_t> no_shells) const;

            // The basis functions that nowhere exceed this on a shell of
            // radius r and radial weight r_w, one of no_shells, do not count
            // there.
            double
            ao_threshold(std::size_t no_shells, double r, double r_w) const;

            virtual std::size_t spherical_grid_size(std::size_t a, double r, const PartitionFunction&, const SphericalGrid&) const = 0;

            std::vector<std::shared_ptr<Block>>
            make_atomic_grid(std::size_t a,
                             const PartitionFunction&) const override;

            void grid_built() const override;

        private:
            std::shared_ptr<const core::System> _system;

            std::shared_ptr<AngularLayout> _layout;
            // whether the angular grids come from _layout
            bool _replay = false;

            std::unique_ptr<RadialGrid> _rg;
            std::unique_ptr<SphericalGrid> _sg;

            std::shared_ptr<const core::AOValueEngineFactory> _ao_value_engine_factory;
        };
    }
}

#endif
