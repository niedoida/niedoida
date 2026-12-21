/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/rho0_adaptive_grid.hpp"

#include "core_kit/promolecule.hpp"

#include "io_kit/logger.hpp"

#include <cmath>
#include <limits>

namespace {
    std::size_t
    adjust_angular_size(std::size_t requested_size,
                        const std::vector<std::size_t>& allowed_sizes)
    {
        for (std::size_t i = 0; i < allowed_sizes.size(); ++i)
            if (allowed_sizes[i] >= requested_size)
                return i;

        return allowed_sizes.size() - 1;
    }
}

namespace niedoida {
    namespace grid {
        Rho0AdaptiveGrid::Rho0AdaptiveGrid(
            std::shared_ptr<const core::System> system,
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
            _density_matrix(
                system->promolecule->average_density_matrix(core::SPIN_ALPHA) +
                system->promolecule->average_density_matrix(core::SPIN_BETA)),
            _accuracy(accuracy),
            _max_spherical_grid_size(max_spherical_grid_size),
            _scratch([system, ao_value_engine_factory] {
                return std::make_unique<Scratch>(system,
                                                 *ao_value_engine_factory);
            })
        {
        }

        std::size_t
        Rho0AdaptiveGrid::spherical_grid_size(std::size_t a,
                                              double r,
                                              const PartitionFunction& pf,
                                              const SphericalGrid& sg) const
        {
            const double r2 = r * r;

            // the atoms are built concurrently, each by one thread
            Scratch& scratch = _scratch.local();

            // neighbouring shells of an atom need similar angular grids:
            // start a few sizes below that of the previous shell
            std::size_t start = 0;
            if (a != scratch.prev_atom)
                scratch.prev_atom = a;
            else
                start = scratch.prev_grid_index > 3
                            ? scratch.prev_grid_index - 3
                            : 0;

            const std::size_t n = adjust_angular_size(_max_spherical_grid_size,
                                                      sg.allowed_sizes());

            // r^2 times the integral of the partitioned promolecular
            // density over the sphere with angular grid i
            auto shell_density = [&](std::size_t i) {
                std::shared_ptr<Grid::Block> block =
                    sg(a, r, i, _accuracy / 1e3);
                pf(a, block->size, block->coords.data(), block->weights.data());
                block->weights *= r2;
                return _density(*block, scratch.integrals);
            };

            // The smallest size whose integral agrees within accuracy with
            // those of the next smaller and the next larger size.  Two
            // consecutive sizes alone can agree by chance before the
            // integrals converge, which left single shells with far smaller
            // angular grids than their neighbours.
            std::size_t index = n;
            double rho_2 = 0, rho_1 = 0;
            for (std::size_t i = start; i <= n; ++i) {
                const double rho = shell_density(i);
                if (i >= start + 2 && std::abs(rho - rho_1) < _accuracy &&
                    std::abs(rho_1 - rho_2) < _accuracy) {
                    index = i - 1;
                    break;
                }
                rho_2 = rho_1;
                rho_1 = rho;
            }

            scratch.prev_grid_index = index;
            return index;
        }

        double Rho0AdaptiveGrid::_density(
            const Grid::Block& block,
            const GridIntegralImplementation& integrals) const
        {
            std::shared_ptr<const GridIntegralImplementation::BlockAOData>
                data = integrals.block_ao_data(block, _accuracy / 1e3, 0);

            const Eigen::Index np = Eigen::Index(block.size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block.size);

            if (nb == 0)
                return 0;

            Eigen::MatrixXd P(nb, nb);
            for (Eigen::Index i = 0; i < nb; ++i)
                for (Eigen::Index j = 0; j < nb; ++j)
                    P(i, j) = _density_matrix(Eigen::Index(data->indices[i]),
                                              Eigen::Index(data->indices[j]));

            // the AO values are stored point by point: rows are points,
            // columns contractions
            const Eigen::Map<const Eigen::Matrix<double,
                                                 Eigen::Dynamic,
                                                 Eigen::Dynamic,
                                                 Eigen::RowMajor>>
                C(data->values.get(), np, nb);

            const Eigen::VectorXd rho = (C * P).cwiseProduct(C).rowwise().sum();

            return rho.dot(block.weights);
        }
    }
}
