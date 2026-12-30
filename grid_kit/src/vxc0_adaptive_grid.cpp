/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/vxc0_adaptive_grid.hpp"

#include "core_kit/promolecule.hpp"
#include "grid_kit/angular_pruning.hpp"

#include <algorithm>
#include <limits>

namespace niedoida {
    namespace grid {
        Vxc0AdaptiveGrid::Vxc0AdaptiveGrid(
            std::shared_ptr<const core::System> system,
            const xc::XCFunctional& xc_functional,
            std::unique_ptr<PartitionFunction> pf,
            std::unique_ptr<RadialGrid> rg,
            std::unique_ptr<SphericalGrid> sg,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            double accuracy,
            std::size_t max_no_radial_grid_points,
            std::size_t max_spherical_grid_size) :
            ProductGrid(system,
                        std::move(pf),
                        std::move(rg),
                        std::move(sg),
                        ao_value_engine_factory),
            GridIntegralImplementation(system,
                                       ao_value_engine_factory->make(system)),
            _xc_functional(xc_functional),
            _accuracy(accuracy),
            _max_spherical_grid_size(max_spherical_grid_size)
        {
            const std::size_t n = (m_bs_info.m_no_contractions *
                                   (m_bs_info.m_no_contractions + 1)) /
                                  2;

            for (int i = 0; i < 2; ++i)
                _overlap_buf[i].reset(new double[n]);

            _density_matrix[core::SPIN_ALPHA] =
                system->promolecule->average_density_matrix(core::SPIN_ALPHA);

            _density_matrix[core::SPIN_BETA] =
                system->promolecule->average_density_matrix(core::SPIN_BETA);

            for (const core::Atom* atom : system->atoms)
                _atomic_numbers.push_back(atom->isotope->element->atomic_number);
        }

        std::size_t
        Vxc0AdaptiveGrid::spherical_grid_size(std::size_t a,
                                              double r,
                                              const PartitionFunction& pf,
                                              const SphericalGrid& sg) const
        {
            const double r2 = r * r;

            const std::size_t n = sg.size_index(_max_spherical_grid_size);

            const AngularBounds bounds = angular_bounds(
                _atomic_numbers[a], r, _xc_functional.needs_tau());
            const std::size_t min_index =
                std::min(sg.size_index(bounds.min), n);
            if (bounds.fixed())
                return min_index;

            // the first size that can be chosen is start + 1
            const std::size_t start = min_index > 0 ? min_index - 1 : 0;

            // the smallest size whose XC energy agrees within accuracy with
            // those of the next smaller and the next larger size (two
            // consecutive sizes alone can agree by chance)
            double vxc_2 = 0, vxc_1 = 0;
            for (std::size_t i = start; i <= n; ++i) {
                std::shared_ptr<Grid::Block> block =
                    sg(a, r, i, _accuracy / 1e6);
                pf(a, block->size, block->coords.data(), block->weights.data());
                block->weights *= r2;

                const double vxc = _vxc(*block);
                if (i >= start + 2 && std::abs(vxc - vxc_1) < _accuracy &&
                    std::abs(vxc_1 - vxc_2) < _accuracy)
                    return i - 1;
                vxc_2 = vxc_1;
                vxc_1 = vxc;
            }

            return n;
        }

        double Vxc0AdaptiveGrid::_vxc(const Grid::Block& block) const
        {
            double result = 0;

            std::shared_ptr<const BlockAOData> data =
                block_ao_data(block,
                              _accuracy / 1e6,
                              _xc_functional.needs_gradient() ? 1 : 0);

            // in each point of the block...
            for (std::size_t p = 0; p < block.size; ++p) {

                std::size_t n = data->point_ao_data[p].no_contractions;
                const double* NIEDOIDA_RESTRICT const v =
                    data->point_ao_data[p].values;
                double* NIEDOIDA_RESTRICT s = _overlap_buf[0].get();

                calc_overlap(n, v, s);

                const std::size_t* NIEDOIDA_RESTRICT indices =
                    data->point_ao_data[p].indices;

                std::pair<double, double> rho =
                    density(_density_matrix, n, s, indices);

                if (rho.first < 0)
                    rho.first = 0;

                if (rho.second < 0)
                    rho.second = 0;

                xc::XCVariables x;
                x.rhoa = rho.first;
                x.rhob = rho.second;

                if (_xc_functional.needs_gradient()) {
                    const double* const derivs[3] = {
                        data->point_ao_data[p].derivs_x,
                        data->point_ao_data[p].derivs_y,
                        data->point_ao_data[p].derivs_z};

                    double* const ds = _overlap_buf[1].get();

                    for (const double* const d : derivs) {
                        calc_overlap_derivs(n, v, d, ds);
                        const std::pair<double, double> drho =
                            density(_density_matrix, n, ds, indices);

                        x.gammaaa += drho.first * drho.first;
                        x.gammaab += drho.first * drho.second;
                        x.gammabb += drho.second * drho.second;

                        if (_xc_functional.needs_tau()) {
                            calc_overlap(n, d, ds);
                            const std::pair<double, double> t =
                                density(_density_matrix, n, ds, indices);

                            x.taua += 0.5 * t.first;
                            x.taub += 0.5 * t.second;
                        }
                    }
                }

                const xc::XCFunctionalData functional = _xc_functional(x, 0);

                result +=
                    // 0.5 *
                    // block.weights[p] *
                    //(functional.de_drho_a + functional.de_drho_b);
                    block.weights[p] * functional.e;
            }

            return result;
        }
    }
}
