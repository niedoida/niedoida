/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/symmetric_xc_integral_engine.hpp"

#include <utility>

namespace niedoida {
    namespace gto {
        namespace {
            // The averages over the group of the densities of both spins. The
            // unique points stand for the others exactly as far as the
            // densities are invariant. The engine takes equal matrices for a
            // closed shell.
            std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
            symmetrize(const core::AOGroupAction& group,
                       const Eigen::MatrixXd& P_alpha,
                       const Eigen::MatrixXd& P_beta)
            {
                const Eigen::MatrixXd Q = group.symmetrize(P_alpha);
                return {Q, P_alpha == P_beta ? Q : group.symmetrize(P_beta)};
            }
        }

        SymmetricXCIntegralEngine::SymmetricXCIntegralEngine(
            std::shared_ptr<const core::System> system,
            std::vector<std::shared_ptr<const grid::GridFactory>> grid_factories,
            std::function<Engine(core::Reduction)> make) :
            m_system(system),
            m_grid_factories(std::move(grid_factories)),
            m_make(std::move(make))
        {
        }

        core::QuasiOneElectronIntegralEngine&
        SymmetricXCIntegralEngine::engine(core::Reduction reduction)
        {
            if (!m_engine || reduction != m_reduction) {
                std::vector<std::size_t> orders;
                for (const auto& factory : m_grid_factories) {
                    const std::shared_ptr<const grid::GridSymmetry> symmetry =
                        factory->symmetry(*m_system, reduction);
                    orders.push_back(symmetry ? symmetry->order() : 1);
                }
                // the grids may have no more operations of G than those of H
                if (!m_engine || orders != m_orders) {
                    m_engine.reset();
                    m_engine = m_make(reduction);
                    m_orders = std::move(orders);
                }
                m_reduction = reduction;
            }
            return *m_engine;
        }

        void SymmetricXCIntegralEngine::set_density_matrix(
            const Eigen::MatrixXd& P_alpha, const Eigen::MatrixXd& P_beta)
        {
            const core::SymmetryData* const symmetry = m_system->scf_symmetry.get();
            const core::Reduction reduction =
                core::choose_reduction(symmetry, {&P_alpha, &P_beta}, m_comm);
            const core::AOGroupAction* const group =
                symmetry ? core::reduction_group(symmetry, reduction) : nullptr;
            core::QuasiOneElectronIntegralEngine& xc = engine(reduction);

            if (!group) {
                xc.set_density_matrix(P_alpha, P_beta);
                for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA})
                    m_integrals[s] = xc.integrals(s);
            } else {
                const auto [Q_alpha, Q_beta] = symmetrize(*group, P_alpha, P_beta);
                xc.set_density_matrix(Q_alpha, Q_beta);

                m_integrals[core::SPIN_ALPHA] =
                    group->symmetrize(xc.integrals(core::SPIN_ALPHA));
                m_integrals[core::SPIN_BETA] =
                    P_alpha == P_beta ? m_integrals[core::SPIN_ALPHA]
                                      : group->symmetrize(xc.integrals(core::SPIN_BETA));
            }

            m_energy = xc.energy();
        }

        void SymmetricXCIntegralEngine::set_density_matrix_for_CPHF(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& P_alpha_for_CPHF,
            const Eigen::MatrixXd& P_beta_for_CPHF)
        {
            core::QuasiOneElectronIntegralEngine& xc = engine(core::Reduction::none);
            xc.set_density_matrix_for_CPHF(
                P_alpha, P_beta, P_alpha_for_CPHF, P_beta_for_CPHF);
            for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                m_integrals[s] = xc.integrals(s);
                m_integrals_dC[s] = xc.integrals_dC(s);
            }
            m_energy = xc.energy();
        }

        void SymmetricXCIntegralEngine::calc_matrix_core_gradient(
            const Eigen::MatrixXd& P, const std::vector<unsigned>& atoms)
        {
            core::QuasiOneElectronIntegralEngine& xc = engine(core::Reduction::none);
            xc.calc_matrix_core_gradient(P, atoms);
            m_matrix_core_gradient = xc.matrix_core_gradient();
        }

        Eigen::MatrixXd SymmetricXCIntegralEngine::energy_gradient(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const std::vector<unsigned>& atoms)
        {
            const core::SymmetryData* const symmetry = m_system->scf_symmetry.get();
            const core::Reduction reduction =
                core::choose_reduction(symmetry, {&P_alpha, &P_beta}, m_comm);
            const core::AOGroupAction* const group =
                symmetry ? core::reduction_group(symmetry, reduction) : nullptr;
            core::QuasiOneElectronIntegralEngine& xc = engine(reduction);

            if (!group)
                return xc.energy_gradient(P_alpha, P_beta, atoms);

            const auto [Q_alpha, Q_beta] = symmetrize(*group, P_alpha, P_beta);
            return xc.energy_gradient(Q_alpha, Q_beta, atoms);
        }
    }
}
