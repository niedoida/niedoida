/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/symmetric_xc_integral_engine.hpp"

#include <numeric>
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
            std::shared_ptr<const grid::GridFactory> grid_factory,
            std::function<Engine(std::shared_ptr<const grid::GridSymmetry>)> make) :
            m_system(system),
            m_grid_factory(grid_factory),
            m_make(std::move(make))
        {
        }

        core::QuasiOneElectronIntegralEngine&
        SymmetricXCIntegralEngine::engine(core::Reduction reduction)
        {
            if (!m_engine || reduction != m_reduction) {
                const std::shared_ptr<const grid::GridSymmetry> symmetry =
                    m_grid_factory->symmetry(*m_system, reduction);
                const auto order = [](const auto& s) { return s ? s->order() : 1; };
                // the grid may have no more operations of G than those of H
                if (!m_engine || order(symmetry) != order(m_grid_symmetry)) {
                    m_engine.reset();
                    m_engine = m_make(symmetry);
                    m_grid_symmetry = symmetry;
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
            core::QuasiOneElectronIntegralEngine& xc = engine(reduction);

            if (!m_grid_symmetry)
                return xc.energy_gradient(P_alpha, P_beta, atoms);

            // A point and its image give the same to an atom and to its
            // image, also through the movement of the points and the
            // derivatives of their weights.
            const auto [Q_alpha, Q_beta] = symmetrize(
                *core::reduction_group(symmetry, reduction), P_alpha, P_beta);
            std::vector<unsigned> all_atoms(m_system->atoms.size());
            std::iota(all_atoms.begin(), all_atoms.end(), 0u);
            const Eigen::MatrixXd gradient = m_grid_symmetry->average_gradient(
                xc.energy_gradient(Q_alpha, Q_beta, all_atoms));
            return gradient(Eigen::all, atoms);
        }
    }
}
