/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_SYMMETRIC_XC_INTEGRAL_ENGINE_HPP
#define NIEDOIDA_GTO_KIT_SYMMETRIC_XC_INTEGRAL_ENGINE_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

#include <boost/mpi/communicator.hpp>

#include "core_kit/integral_engine.hpp"
#include "core_kit/symmetry_data.hpp"
#include "core_kit/system.hpp"
#include "grid_kit/grid_factory.hpp"

namespace niedoida {
    namespace gto {
        /**
         * @brief The exchange-correlation energy, matrix and gradient of
         * densities with the symmetry of the SCF, from the symmetry-unique
         * points of the grid.
         *
         * Each call of set_density_matrix() and energy_gradient() chooses
         * the reduction from its densities (core::choose_reduction): the
         * whole point group G, its subgroup H or none. The energy is integrated over one point of
         * each orbit of the operations of that group which the grid has
         * (grid::GridSymmetry), and the matrix is averaged over the group.
         * As those operations take the grid into itself, the energy is that
         * of the whole grid, and so is the matrix with H. The grid does not
         * have the rest of the operations of G, so neither has the matrix,
         * by about the grid error. Its average over G is the gradient of
         * the energy with respect to the invariant densities, which keeps
         * the SCF variational. The gradient is averaged over the operations
         * of the grid only (XCIntegralEngine), so it is that of the whole
         * grid. All this holds for VV10 and its grid as well.
         *
         * The other quantities are integrated over the whole grid.
         */
        class SymmetricXCIntegralEngine : public core::QuasiOneElectronIntegralEngine {
        public:
            typedef std::unique_ptr<core::QuasiOneElectronIntegralEngine> Engine;

            /// make: the engine for the points of its grids unique under a
            /// reduction; grid_factories: those of these grids
            SymmetricXCIntegralEngine(
                std::shared_ptr<const core::System> system,
                std::vector<std::shared_ptr<const grid::GridFactory>> grid_factories,
                std::function<Engine(core::Reduction)> make);

            void set_density_matrix(const Eigen::MatrixXd& P_alpha,
                                    const Eigen::MatrixXd& P_beta) override;

            void set_density_matrix_for_CPHF(
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const Eigen::MatrixXd& P_alpha_for_CPHF,
                const Eigen::MatrixXd& P_beta_for_CPHF) override;

            void calc_matrix_core_gradient(const Eigen::MatrixXd& P,
                                           const std::vector<unsigned>& atoms) override;

            const Eigen::MatrixXd& integrals(core::Spin s) const override
            {
                return m_integrals[s];
            }
            const Eigen::MatrixXd& integrals_dC(core::Spin s) const override
            {
                return m_integrals_dC[s];
            }
            double energy() const override { return m_energy; }

            Eigen::MatrixXd
            energy_gradient(const Eigen::MatrixXd& P_alpha,
                            const Eigen::MatrixXd& P_beta,
                            const std::vector<unsigned>& atoms) override;

            const std::vector<la::Tensor3>& matrix_core_gradient() const override
            {
                return m_matrix_core_gradient;
            }

        private:
            /// Makes m_engine the engine for the reduction. One is kept at a
            /// time, as each has its own cache of the values of the AOs.
            core::QuasiOneElectronIntegralEngine& engine(core::Reduction);

            std::shared_ptr<const core::System> m_system;
            std::vector<std::shared_ptr<const grid::GridFactory>> m_grid_factories;
            std::function<Engine(core::Reduction)> m_make;
            boost::mpi::communicator m_comm;

            Engine m_engine;
            // those of m_engine: the reduction, and the orders of the
            // symmetries of its grids, 1 for a whole one
            core::Reduction m_reduction = core::Reduction::none;
            std::vector<std::size_t> m_orders;

            Eigen::MatrixXd m_integrals[2];
            Eigen::MatrixXd m_integrals_dC[2];
            double m_energy = 0;
            std::vector<la::Tensor3> m_matrix_core_gradient;
        };
    }
}

#endif
