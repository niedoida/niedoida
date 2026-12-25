/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_RHO0_ADAPTIVE_GRID_HPP
#define NIEDOIDA_GRID_KIT_RHO0_ADAPTIVE_GRID_HPP

#include "grid_kit/product_grid.hpp"
#include "grid_kit/grid_integral_implementation.hpp"
#include "core_kit/ao_value_engine_factory.hpp"
#include "misc_kit/per_thread.hpp"
#include "xc_kit/xc_functional.hpp"

namespace niedoida {
    namespace grid {
        /*
         * Every radial shell gets the smallest angular grid on which the
         * integral of the promolecular density over the shell (partitioned,
         * times r^2) agrees within accuracy with those on the next smaller
         * and the next larger one, and with a GGA or meta-GGA functional also
         * the exchange-correlation energy of that density.
         *
         * The density alone does not show what these functionals need.
         * Their energy varies with the direction more than the density does,
         * by an amount that depends on the functional: with the grids that
         * are right for B3LYP and PBE (0.3 microhartree) the energies with
         * M06, M08-HX and BMK are 50 microhartree off, and those with B97M-V
         * and wB97X-D3 up to 20.
         */
        class Rho0AdaptiveGrid: public ProductGrid {
        public:
            // without a functional only the density counts
            Rho0AdaptiveGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf, 
                std::unique_ptr<RadialGrid> rg,
                std::unique_ptr<SphericalGrid> sg,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                double accuracy,
                std::size_t max_no_radial_grid_points,
                std::size_t max_spherical_grid_size,
                const xc::XCFunctional& xc_functional = {});

        protected:
            std::size_t spherical_grid_size(std::size_t a, double r, const PartitionFunction&, const SphericalGrid&) const override;

            bool concurrent_atoms() const override { return true; }

            // The integrals of the promolecular density and of its XC energy,
            // with both spins alike, over a radial shell, partitioned and
            // times r^2.  Without a functional the energy is zero.
            struct ShellIntegrals {
                double density = 0;
                double xc_energy = 0;
            };

            ShellIntegrals shell_integrals(std::size_t a,
                                           double r,
                                           std::size_t angular_index,
                                           const PartitionFunction&,
                                           const SphericalGrid&) const;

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

                // the atom of the last shell, and the index of the angular
                // grid its density needs
                std::size_t prev_atom = 0;
                std::size_t prev_grid_index = 0;
            };

            // the sphere of radius r around atom a with an angular grid,
            // partitioned, times r^2
            std::shared_ptr<Grid::Block> _shell(std::size_t a,
                                                double r,
                                                std::size_t angular_index,
                                                const PartitionFunction&,
                                                const SphericalGrid&) const;

            // the integral of the promolecular density over a block, and of
            // its XC energy, with both spins alike
            double _density(const Grid::Block& block,
                            const GridIntegralImplementation& integrals) const;
            double _xc_energy(const Grid::Block& block,
                              const GridIntegralImplementation& integrals) const;

            // _density_matrix of the functions of a block
            Eigen::MatrixXd _block_density_matrix(
                const GridIntegralImplementation::BlockAOData& data,
                Eigen::Index no_functions) const;

            const xc::XCFunctional _xc_functional;
            const Eigen::MatrixXd _density_matrix;
            std::vector<unsigned> _atomic_numbers;

            double _accuracy;
            std::size_t _max_spherical_grid_size;

            misc::PerThread<Scratch> _scratch;
        };
    }
}

#endif
