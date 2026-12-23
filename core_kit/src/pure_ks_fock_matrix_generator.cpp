/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/fock_matrix_generator.hpp"
#include "core_kit/symmetry_data.hpp"

namespace niedoida {
    namespace core {

        PureKSFockMatrixGenerator::PureKSFockMatrixGenerator(
            std::shared_ptr<const System> system,
            std::unique_ptr<JMatrixGenerator> J_matrix_generator,
            std::unique_ptr<QuasiOneElectronIntegralEngine>
                xc_integral_engine) :
            m_system(system),
            m_J_matrix_generator(std::move(J_matrix_generator)),
            m_xc_integral_engine(std::move(xc_integral_engine))
        {

            m_J_matrix_core_gradient_generator =
                std::unique_ptr<JMatrixCoreGradientGenerator>(
                    new StandardJMatrixCoreGradientGenerator(
                        m_system, 1e-10, 64));
            const std::size_t s = system->basis_set.real_size();

            m_K[SPIN_ALPHA] = Eigen::MatrixXd::Zero(s, s);
            m_K[SPIN_BETA] = Eigen::MatrixXd::Zero(s, s);

            m_K_dC[SPIN_ALPHA] = Eigen::MatrixXd::Zero(s, s);
            m_K_dC[SPIN_BETA] = Eigen::MatrixXd::Zero(s, s);
        }

        void PureKSFockMatrixGenerator::set_density_matrix(
            const Eigen::MatrixXd& P_alpha, const Eigen::MatrixXd& P_beta, bool incremental)
        {
            m_P[SPIN_ALPHA] = P_alpha;
            m_P[SPIN_BETA] = P_beta;

            // J
            m_J_matrix_generator->set_density_matrix(P_alpha, P_beta);

            // KS exchange-correlation
            m_xc_integral_engine->set_density_matrix(P_alpha, P_beta);

            // exchange-correlation potential
            m_K[SPIN_ALPHA] = m_xc_integral_engine->integrals(SPIN_ALPHA);

            m_K[SPIN_BETA] = m_xc_integral_engine->integrals(SPIN_BETA);

            symmetrize_xc(m_system->scf_symmetry.get(), P_alpha, P_beta, m_K);
        }

        void PureKSFockMatrixGenerator::set_density_matrix_for_CPHF(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& P_alpha_for_CPHF,
            const Eigen::MatrixXd& P_beta_for_CPHF)
        {
            m_P[SPIN_ALPHA] = P_alpha;
            m_P[SPIN_BETA] = P_beta;
            m_P_for_CPHF[SPIN_ALPHA] = P_alpha_for_CPHF;
            m_P_for_CPHF[SPIN_BETA] = P_beta_for_CPHF;

            // J
            m_J_matrix_generator->set_density_matrix(P_alpha_for_CPHF,
                                                     P_beta_for_CPHF);

            // KS exchange-correlation
            m_xc_integral_engine->set_density_matrix_for_CPHF(
                P_alpha, P_beta, P_alpha_for_CPHF, P_beta_for_CPHF);

            // exchange-correlation potential
            // m_K[SPIN_ALPHA] =
            m_xc_integral_engine->integrals(SPIN_ALPHA);

            // m_K[SPIN_BETA] =
            m_xc_integral_engine->integrals(SPIN_BETA);

            m_K_dC[SPIN_ALPHA] = m_xc_integral_engine->integrals_dC(SPIN_ALPHA);

            m_K_dC[SPIN_BETA] = m_xc_integral_engine->integrals_dC(SPIN_BETA);
        }

        void PureKSFockMatrixGenerator::calc_matrix_core_gradient(
            std::vector<unsigned>& atoms, const Eigen::MatrixXd& P)
        {
            m_J_matrix_core_gradient_generator->calc_matrix_core_gradient(atoms,
                                                                          P);
            m_xc_integral_engine->calc_matrix_core_gradient(P, atoms);
        }

        Eigen::MatrixXd PureKSFockMatrixGenerator::energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& W,
            const std::vector<unsigned>& atoms) const
        {
            Eigen::MatrixXd g =
                one_electron_energy_gradient(
                    system, P_alpha + P_beta, W, atoms) +
                m_J_matrix_generator->two_electron_energy_gradient(
                    system, P_alpha, P_beta, 0, atoms);

            m_xc_integral_engine->set_density_matrix(P_alpha, P_beta);

            g += m_xc_integral_engine->energy_gradient(atoms).transpose();

            return g;
        }
    }
}
