/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GRID_FACTORY_HPP
#define GRID_FACTORY_HPP

#include "core_kit/ao_value_engine_factory.hpp"
#include "core_kit/factory.hpp"
#include "core_kit/grid.hpp"
#include "core_kit/symmetry_data.hpp"
#include "grid_kit/grid_symmetry.hpp"
#include "grid_kit/product_grid.hpp"
#include "xc_kit/xc_functional.hpp"

#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <vector>

namespace niedoida {
    namespace grid {
        class GridFactory: public core::Factory<core::Grid> {
        public:
            enum GridType {
                SIMPLE_GRID,
                PRUNED_GRID,
                ANGULAR_S_ADAPTIVE_GRID,
                ANGULAR_RHO0_ADAPTIVE_GRID,
                ANGULAR_VXC0_ADAPTIVE_GRID
            };

            enum AngularGridType {
                GAUSS_LEGENDRE_ANGULAR_GRID,
                LEBEDEV_LAIKOV_ANGULAR_GRID
            };

            enum RadialMappingType {
                LOGM_RADIAL_MAPPING,
                KOESTER_RADIAL_MAPPING,
                TREUTLER_RADIAL_MAPPING
            };

            // The largest angular grid is the smallest one with at least
            // max_no_angular_points points; make() throws
            // std::invalid_argument if there is none.  Without
            // max_no_angular_points it has 974 points for the Lebedev grids
            // and 1568 (1500 rounded up) for the Gauss-Legendre ones.
            GridFactory(
                std::shared_ptr<const core::AOValueEngineFactory> aove_factory,
                std::function<double (const core::Shell&, double)> shell_range,
                const xc::XCFunctional&,
                GridType grid_type,
                AngularGridType angular_grid_type,
                double accuracy,
                unsigned max_no_radial_points,
                std::optional<unsigned> max_no_angular_points,
                RadialMappingType radial_mapping = LOGM_RADIAL_MAPPING);

            // the whole grid
            Product make(std::shared_ptr<const core::System>) const override;

            // The symmetry of the grid of the system that an integral can
            // use when the densities allow the reduction: its operations
            // are among those of the group of the reduction. Null when only
            // the identity is left. The one for subgroup is a subgroup of
            // the one for full, so they are the same when their orders are.
            std::shared_ptr<const GridSymmetry>
            symmetry(const core::System&, core::Reduction) const;

            // One point of each orbit of a symmetry() of the system, with
            // the weight of the orbit; the whole grid if it is null.
            Product make(std::shared_ptr<const core::System>,
                         std::shared_ptr<const GridSymmetry>) const;

        private:
            static std::vector<double> layout_key(const core::System&);

            // the grids of a system by the order of their symmetry, 1 for
            // the whole grid
            typedef std::map<
                std::shared_ptr<const core::System>,
                std::map<std::size_t, std::shared_ptr<core::Grid>>> SystemGridMap;
            std::shared_ptr<const core::AOValueEngineFactory> _aove_factory;
            std::function<double (const core::Shell&, double)> _shell_range;
            xc::XCFunctional _xc_functional;
            GridType _grid_type;
            AngularGridType _angular_grid_type;
            RadialMappingType _radial_mapping;
            double _accuracy;
            unsigned _max_no_radial_points;
            std::optional<unsigned> _max_no_angular_points;
            mutable SystemGridMap _sg_map;
            // the systems of _sg_map, the oldest first
            mutable std::deque<std::shared_ptr<const core::System>> _sg_order;

            // The angular grids of the product grids, by layout_key(): those
            // of the first geometry of a system, which the grids of its
            // later geometries reuse.
            mutable std::map<std::vector<double>,
                             std::shared_ptr<AngularLayout>>
                _layouts;
        };
    }
}

#endif
