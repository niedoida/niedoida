/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/fock_matrix_generator.hpp"
#include "core_kit/symmetry_data.hpp"

#include <cassert>

namespace niedoida {

    namespace core {

        HybridKSFockMatrixGenerator::HybridKSFockMatrixGenerator(
            std::shared_ptr<const System> system,
            std::unique_ptr<JKMatrixGenerator> jk_matrix_generator,
            std::unique_ptr<QuasiOneElectronIntegralEngine> xc_integral_engine,
            const TwoElectronOperator& fock_exchange,
            double xc_contrib) :
            m_system(system),
            m_jk_matrix_generator(std::move(jk_matrix_generator)),
            m_xc_integral_engine(std::move(xc_integral_engine)),
            m_fock_exchange(fock_exchange),
            m_xc_contrib(xc_contrib)
        {
            // at the short and at the long range
            assert(m_fock_exchange.coulomb >= 0);
            assert(m_fock_exchange.coulomb <= 1);
            assert(m_fock_exchange.coulomb + m_fock_exchange.erf >= -1e-12);
            assert(m_fock_exchange.coulomb + m_fock_exchange.erf <= 1 + 1e-12);
            assert(m_xc_contrib >= 0);
            assert(m_xc_contrib <= 1);

            const std::size_t s = system->basis_set.real_size();

            m_K[SPIN_ALPHA] = Eigen::MatrixXd::Zero(s, s);
            m_K[SPIN_BETA] = Eigen::MatrixXd::Zero(s, s);
        }

        void HybridKSFockMatrixGenerator::set_density_matrix(
            const Eigen::MatrixXd& P_alpha, const Eigen::MatrixXd& P_beta, bool incremental)
        {
            m_P[SPIN_ALPHA] = P_alpha;
            m_P[SPIN_BETA] = P_beta;

            // Fock exchange
            m_jk_matrix_generator->set_density_matrix(
                P_alpha, P_beta, incremental);
            // KS exchange-correlation
            m_xc_integral_engine->set_density_matrix(P_alpha, P_beta);

            // hybrid exchange-correlation potential
            m_K[SPIN_ALPHA] =
                m_fock_exchange.factor() *
                    m_jk_matrix_generator->exchange_matrix(SPIN_ALPHA) +
                m_xc_contrib * m_xc_integral_engine->integrals(SPIN_ALPHA);

            m_K[SPIN_BETA] =
                m_fock_exchange.factor() *
                    m_jk_matrix_generator->exchange_matrix(SPIN_BETA) +
                m_xc_contrib * m_xc_integral_engine->integrals(SPIN_BETA);

            symmetrize_xc(m_system->scf_symmetry.get(), P_alpha, P_beta, m_K);
        }

        void HybridKSFockMatrixGenerator::calc_matrix_core_gradient(
            std::vector<unsigned>& atoms, const Eigen::MatrixXd& P)
        {
            m_JK_matrix_core_gradient_generator->calc_matrix_core_gradient(
                atoms, P);
        }

        Eigen::MatrixXd HybridKSFockMatrixGenerator::energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& W,
            const std::vector<unsigned>& atoms) const
        {
            Eigen::MatrixXd g =
                one_electron_energy_gradient(
                    system, P_alpha + P_beta, W, atoms) +
                m_jk_matrix_generator->two_electron_energy_gradient(
                    system, P_alpha, P_beta, m_fock_exchange, atoms);

            m_xc_integral_engine->set_density_matrix(P_alpha, P_beta);

            g += m_xc_contrib *
                 m_xc_integral_engine->energy_gradient(atoms).transpose();

            return g;
        }
    }
}
