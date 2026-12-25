/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/rho0_adaptive_grid.hpp"

#include "core_kit/promolecule.hpp"

#include "io_kit/logger.hpp"

#include "grid_kit/angular_pruning.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace {
    // The values and derivatives of the functions of a block are stored
    // point by point: rows are points, columns contractions.
    typedef Eigen::Map<
        const Eigen::
            Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>>
        BlockMatrix;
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
            std::size_t max_spherical_grid_size,
            const xc::XCFunctional& xc_functional) :
            ProductGrid(system,
                        std::move(pf),
                        std::move(rg),
                        std::move(sg),
                        ao_value_engine_factory),
            _xc_functional(xc_functional),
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
            for (const core::Atom* atom : system->atoms)
                _atomic_numbers.push_back(atom->isotope->element->atomic_number);
        }

        std::size_t
        Rho0AdaptiveGrid::spherical_grid_size(std::size_t a,
                                              double r,
                                              const PartitionFunction& pf,
                                              const SphericalGrid& sg) const
        {
            const std::size_t n = sg.size_index(_max_spherical_grid_size);

            const AngularBounds bounds = angular_bounds(
                _atomic_numbers[a], r, _xc_functional.needs_tau());
            const std::size_t min_index =
                std::min(sg.size_index(bounds.min), n);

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

            if (bounds.fixed()) {
                scratch.prev_grid_index = min_index;
                return min_index;
            }

            // the first size that can be chosen is start + 1
            if (min_index > 0)
                start = std::max(start, min_index - 1);

            const auto shell = [&](std::size_t i) {
                return _shell(a, r, i, pf, sg);
            };

            // The smallest size whose integral agrees within accuracy with
            // those of the next smaller and the next larger size.  Two
            // consecutive sizes alone can agree by chance before the
            // integrals converge, which left single shells with far smaller
            // angular grids than their neighbours.
            std::size_t index = n;
            double rho_2 = 0, rho_1 = 0;
            for (std::size_t i = start; i <= n; ++i) {
                const double rho = _density(*shell(i), scratch.integrals);
                if (i >= start + 2 && std::abs(rho - rho_1) < _accuracy &&
                    std::abs(rho_1 - rho_2) < _accuracy) {
                    index = i - 1;
                    break;
                }
                rho_2 = rho_1;
                rho_1 = rho;
            }

            scratch.prev_grid_index = index;

            // the same for the XC energy, from the size found on.  LDA
            // functionals need no more points than the density.
            if (!_xc_functional.needs_gradient() || index == 0)
                return index;

            const auto xc_energy = [&](std::size_t i) {
                return _xc_energy(*shell(i), scratch.integrals);
            };
            if (index < n) {
                double e_1 = xc_energy(index - 1), e = xc_energy(index);
                while (index < n) {
                    const double next = xc_energy(index + 1);
                    if (std::abs(e - e_1) < _accuracy &&
                        std::abs(next - e) < _accuracy)
                        break;
                    e_1 = e;
                    e = next;
                    ++index;
                }
            }

            return index;
        }

        Rho0AdaptiveGrid::ShellIntegrals
        Rho0AdaptiveGrid::shell_integrals(std::size_t a,
                                          double r,
                                          std::size_t angular_index,
                                          const PartitionFunction& pf,
                                          const SphericalGrid& sg) const
        {
            const std::shared_ptr<const Grid::Block> block =
                _shell(a, r, angular_index, pf, sg);
            const GridIntegralImplementation& integrals =
                _scratch.local().integrals;
            return {_density(*block, integrals),
                    _xc_functional ? _xc_energy(*block, integrals) : 0};
        }

        std::shared_ptr<core::Grid::Block>
        Rho0AdaptiveGrid::_shell(std::size_t a,
                                 double r,
                                 std::size_t angular_index,
                                 const PartitionFunction& pf,
                                 const SphericalGrid& sg) const
        {
            const std::shared_ptr<Grid::Block> block =
                sg(a, r, angular_index, _accuracy / 1e3);
            pf(a, block->size, block->coords.data(), block->weights.data());
            block->weights *= r * r;
            return block;
        }

        Eigen::MatrixXd Rho0AdaptiveGrid::_block_density_matrix(
            const GridIntegralImplementation::BlockAOData& data,
            Eigen::Index nb) const
        {
            Eigen::MatrixXd P(nb, nb);
            for (Eigen::Index i = 0; i < nb; ++i)
                for (Eigen::Index j = 0; j < nb; ++j)
                    P(i, j) = _density_matrix(Eigen::Index(data.indices[i]),
                                              Eigen::Index(data.indices[j]));
            return P;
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

            const BlockMatrix C(data->values.get(), np, nb);
            const Eigen::VectorXd rho = (C * _block_density_matrix(*data, nb))
                                            .cwiseProduct(C)
                                            .rowwise()
                                            .sum();

            return rho.dot(block.weights);
        }

        double Rho0AdaptiveGrid::_xc_energy(
            const Grid::Block& block,
            const GridIntegralImplementation& integrals) const
        {
            std::shared_ptr<const GridIntegralImplementation::BlockAOData>
                data = integrals.block_ao_data(block, _accuracy / 1e3, 1);

            const Eigen::Index np = Eigen::Index(block.size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block.size);

            if (nb == 0)
                return 0;

            const Eigen::MatrixXd P = _block_density_matrix(*data, nb);
            const BlockMatrix C(data->values.get(), np, nb);
            const Eigen::MatrixXd B = C * P;

            const Eigen::VectorXd rho = B.cwiseProduct(C).rowwise().sum();
            Eigen::VectorXd gamma = Eigen::VectorXd::Zero(np);
            Eigen::VectorXd tau = Eigen::VectorXd::Zero(np);
            for (const double* const derivs : {data->derivs_x.get(),
                                               data->derivs_y.get(),
                                               data->derivs_z.get()}) {
                const BlockMatrix D(derivs, np, nb);
                gamma += (2 * B.cwiseProduct(D).rowwise().sum()).cwiseAbs2();
                if (_xc_functional.needs_tau())
                    tau += 0.5 * (D * P).cwiseProduct(D).rowwise().sum();
            }

            double e = 0;
            for (Eigen::Index p = 0; p < np; ++p) {
                const double r = 0.5 * std::max(rho(p), 0.0);
                const double g = 0.25 * gamma(p);
                const double t = 0.5 * tau(p);
                e += block.weights[p] *
                     _xc_functional({r, r, g, g, g, t, t}, 0).e;
            }

            return e;
        }
    }
}
