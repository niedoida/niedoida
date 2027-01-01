/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/product_grid.hpp"

#include <numbers>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

#include "grid_kit/grid_integral_implementation.hpp"
#include "grid_kit/grid_utils.hpp"
#include "misc_kit/quadratures.hpp"

#include "symmetry_kit/symmetry_utils.hpp"

namespace niedoida {
    namespace grid {
        std::size_t SphericalGrid::size_index(std::size_t no_points) const
        {
            const std::vector<std::size_t> sizes = allowed_sizes();
            const auto i =
                std::lower_bound(sizes.begin(), sizes.end(), no_points);
            if (i == sizes.end())
                throw std::invalid_argument(
                    "an angular grid of " + std::to_string(no_points) +
                    " points was requested, but the largest one has " +
                    std::to_string(sizes.back()) +
                    " (grid: max_no_angular_points, or "
                    "vv10_max_no_angular_points for the grid of VV10)");
            return std::size_t(i - sizes.begin());
        }

        ProductGrid::ProductGrid(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<PartitionFunction> pf,
            std::unique_ptr<RadialGrid> rg,
            std::unique_ptr<SphericalGrid> sg,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory) :
            AtomicGrid(system,
                       std::move(pf),
                       max_ao_value(*system,
                                    *ao_value_engine_factory->make(system))),
            _system(system),
            _rg(std::move(rg)),
            _sg(std::move(sg)),
            _ao_value_engine_factory(ao_value_engine_factory)
        {
        }

        void
        ProductGrid::set_angular_layout(std::shared_ptr<AngularLayout> layout)
        {
            _layout = layout;
            _replay = layout && layout->complete;

            if (layout && !_replay) {
                layout->angular_indices.assign(_system->atoms.size(), {});
            } else if (_replay && layout->angular_indices.size() !=
                                      _system->atoms.size()) {
                throw std::logic_error(
                    "angular layout of a grid for another number of atoms");
            }
        }

        void ProductGrid::image_of_atom(std::size_t a, std::size_t b) const
        {
            if (_layout)
                _layout->angular_indices[a] = _layout->angular_indices[b];
        }

        void ProductGrid::grid_built() const
        {
            if (_layout && !_replay)
                _layout->complete = true;
        }

        std::vector<std::shared_ptr<core::Grid::Block>>
        ProductGrid::make_atomic_grid(std::size_t a,
                                      const PartitionFunction& pf) const
        {
            const misc::Quadrature rg =
                (*_rg)(*_system->basis_set.atomic_basis_sets()[a]);

            std::vector<std::size_t>* const angular_indices =
                _layout ? &_layout->angular_indices[a] : nullptr;

            if (_replay) {
                if (angular_indices->size() != rg.size())
                    throw std::logic_error(
                        "angular layout of a grid for another radial grid");
            } else if (angular_indices) {
                angular_indices->assign(rg.size(),
                                        AngularLayout::no_angular_grid);
            }

            // safety factor of the AO threshold below
            const double margin = 1000;

            std::vector<std::shared_ptr<Block>> ag;
            ag.reserve(rg.size());

            for (misc::Quadrature::const_iterator i = rg.begin(); i != rg.end();
                 ++i) {
                const double r = (*i).first;
                const double r2 = r * r;
                const double r_w = (*i).second;

                // The points of this shell keep the shells whose
                // functions may exceed ao_threshold there.  The XC
                // integrators drop the values below
                // xc_ao_threshold(N) / (w_p max_k |phi_k(p)|) anyway, N
                // the points of the atom, and a point p of a shell with n
                // points has the weight w_p of about 4 pi r^2 w_r / n.
                // N / n is the number of radial shells when all have the
                // same angular grid.  The margin leaves room for shells
                // with fewer points than the average, and for the
                // derivatives, which the integrators compare as well.
                const double ao_threshold =
                    xc_ao_threshold(rg.size()) /
                    (margin * _max_ao_value * 4 * std::numbers::pi * r2 * r_w);

                // Beyond the range of all basis functions there is nothing
                // to integrate: choosing an angular grid and making its
                // points, which would all be dropped, can be skipped.
                if (!_sg->in_range(a, r, ao_threshold))
                    continue;

                std::size_t angular_index = AngularLayout::no_angular_grid;
                if (_replay)
                    angular_index = (*angular_indices)[i - rg.begin()];
                if (angular_index == AngularLayout::no_angular_grid) {
                    angular_index = spherical_grid_size(a, r, pf, *_sg);
                    if (angular_indices)
                        (*angular_indices)[i - rg.begin()] = angular_index;
                }

                const std::shared_ptr<core::Grid::Block> block =
                    (*_sg)(a, r, angular_index, ao_threshold);

                block->weights *= r2 * r_w;

                ag.push_back(block);
            }

            return ag;
        }
    }
}
