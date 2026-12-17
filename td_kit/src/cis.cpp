/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/cis.hpp"
#include "td_kit/response_builder.hpp"

#include "core_kit/dFock.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"

#include <functional>

#include <cmath>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {

        RCIS::RCIS(Multiplicity multiplicity,
                   std::shared_ptr<const core::System> system,
                   const Eigen::MatrixXd mo_coeffs,
                   const Eigen::VectorXd eps,
                   std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                       ie_factory,
                   unsigned no_frozen,
                   unsigned no_deleted,
                   unsigned no_states,
                   unsigned no_roots,
                   unsigned no_iterations,
                   double diagonalization_threshold,
                   double integral_threshold) :
            RestrictedTD(system, eps, no_frozen, no_deleted, no_roots),
            m_fm_gen(system, ie_factory, integral_threshold)
        {
            assert(no_iterations >= 1);
            assert(system->no_electrons(core::SPIN_ALPHA) ==
                   system->no_electrons(core::SPIN_BETA));
            io::Log::Section cis_section("restricted cis");

            if (no_roots > m_n)
                no_roots = m_n;

            // starting vectors for the true CIS problem
            const ResponseBuilder ig_builder(system,
                                             mo_coeffs,
                                             eps,
                                             m_ig_no_frozen,
                                             m_ig_no_deleted,
                                             multiplicity,
                                             m_fm_gen,
                                             nullptr,
                                             1.0);

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)>
                ig_a = [&ig_builder](const Eigen::MatrixXd& b) {
                    return ig_builder.a(b);
                };

            const Eigen::MatrixXd v_0 =
                initial_guess(ig_a, no_frozen, no_deleted, no_roots);

            io::Log::Section main_section("full hamiltonian diagonalization");

            // solve true CIS problem
            core::PseudoFockMultiMatrixGenerator fmm_gen(
                system, ie_factory, integral_threshold);

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          no_frozen,
                                          no_deleted,
                                          multiplicity,
                                          fmm_gen,
                                          nullptr,
                                          1.0);

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> a =
                [&builder](const Eigen::MatrixXd& b) { return builder.a(b); };

            m_no_states_converged =
                misc::davidson_liu_diagonalize(a,
                                               builder.delta_eps(),
                                               v_0,
                                               no_states,
                                               no_roots,
                                               m_energies,
                                               m_coefficients,
                                               no_iterations,
                                               diagonalization_threshold);

            m_transition_dipoles = Eigen::MatrixXd::Zero(no_states, 3);

            if (multiplicity == SINGLET)
                m_transition_dipoles =
                    transition_dipoles(*system,
                                       mo_coeffs,
                                       no_frozen,
                                       no_deleted,
                                       m_coefficients.leftCols(no_states));
        }

        Eigen::MatrixXd RCIS::gradient(const std::vector<unsigned>& atoms,
                                 unsigned state)
        {
            Eigen::VectorXd eps_virt = Eigen::VectorXd::Zero(m_no_virt);

            for (unsigned i = 0; i < m_no_virt; i++) {
                // eps_virt(i) = eps(m_no_occ + i);
            }

            std::unique_ptr<core::FockMatrixGenerator>
                m_fock_matrix_generator; // = std::move(fm_gen->make(system));

            std::vector<Eigen::MatrixXd> dS_x_occ_occ;
            std::vector<Eigen::MatrixXd> dS_y_occ_occ;
            std::vector<Eigen::MatrixXd> dS_z_occ_occ;

            std::vector<Eigen::MatrixXd> dFock_x_occ_occ;
            std::vector<Eigen::MatrixXd> dFock_y_occ_occ;
            std::vector<Eigen::MatrixXd> dFock_z_occ_occ;

            std::vector<Eigen::MatrixXd> dS_x_occ_virt;
            std::vector<Eigen::MatrixXd> dS_y_occ_virt;
            std::vector<Eigen::MatrixXd> dS_z_occ_virt;

            std::vector<Eigen::MatrixXd> dFock_x_occ_virt;
            std::vector<Eigen::MatrixXd> dFock_y_occ_virt;
            std::vector<Eigen::MatrixXd> dFock_z_occ_virt;

            std::vector<Eigen::MatrixXd> dS_x_virt_virt;
            std::vector<Eigen::MatrixXd> dS_y_virt_virt;
            std::vector<Eigen::MatrixXd> dS_z_virt_virt;

            std::vector<Eigen::MatrixXd> dFock_x_virt_virt;
            std::vector<Eigen::MatrixXd> dFock_y_virt_virt;
            std::vector<Eigen::MatrixXd> dFock_z_virt_virt;

            std::vector<Eigen::MatrixXd> u_x_occ_virt;
            std::vector<Eigen::MatrixXd> u_y_occ_virt;
            std::vector<Eigen::MatrixXd> u_z_occ_virt;

            std::vector<Eigen::MatrixXd> u_x_virt_occ;
            std::vector<Eigen::MatrixXd> u_y_virt_occ;
            std::vector<Eigen::MatrixXd> u_z_virt_occ;

            std::vector<Eigen::MatrixXd> psFx;
            std::vector<Eigen::MatrixXd> psFy;
            std::vector<Eigen::MatrixXd> psFz;

            core::PseudoFockMultiMatrixGenerator pfm_gen(
                m_system,
                m_2eie_factory,
                /*integral_threshold*/ 1e-10);
            core::calc_all_dS_dFock(m_system,
                                    m_C,
                                    m_eps,
                                    atoms,
                                    dS_x_occ_occ,
                                    dS_y_occ_occ,
                                    dS_z_occ_occ,
                                    dFock_x_occ_occ,
                                    dFock_y_occ_occ,
                                    dFock_z_occ_occ,
                                    dS_x_occ_virt,
                                    dS_y_occ_virt,
                                    dS_z_occ_virt,
                                    dFock_x_occ_virt,
                                    dFock_y_occ_virt,
                                    dFock_z_occ_virt,
                                    dS_x_virt_virt,
                                    dS_y_virt_virt,
                                    dS_z_virt_virt,
                                    dFock_x_virt_virt,
                                    dFock_y_virt_virt,
                                    dFock_z_virt_virt);

            unsigned u_size = atoms.size();
            if (m_no_virt > 0) {
                for (unsigned u_ind = 0; u_ind < u_size; u_ind++) {
                    u_x_virt_occ.push_back(-dS_x_occ_virt[u_ind].transpose());
                    u_y_virt_occ.push_back(-dS_y_occ_virt[u_ind].transpose());
                    u_z_virt_occ.push_back(-dS_z_occ_virt[u_ind].transpose());
                }
            } else {
                for (unsigned u_ind = 0; u_ind < u_size; u_ind++) {
                    u_z_virt_occ.push_back(Eigen::MatrixXd::Zero(0, 0));
                    u_z_virt_occ.push_back(Eigen::MatrixXd::Zero(0, 0));
                    u_z_virt_occ.push_back(Eigen::MatrixXd::Zero(0, 0));
                }
            }
            std::vector<Eigen::MatrixXd>
                ci_coeffs_vec_mat; // = transform_ci_coeffs(m_coefficients,
                                   // m_no_occ, m_no_virt, m_no_frozen,
                                   // m_no_deleted);
            Eigen::MatrixXd pF_ov, pF_oo, pF_vv;
            // calc_pseudo_fock(ci_coeffs_vec_mat, pfm_gen, pF_ov, pF_oo,
            // pF_vv); calc_psF(system, psFx, psFy, psFz, m_C, m_eps, atoms,
            // dS_x_occ_occ, dS_y_occ_occ, dS_z_occ_occ, fm_gen);
            std::vector<Eigen::MatrixXd>
                Z_vec; // = calc_Z_vector(pF_oo, pF_vv, ci_coeffs_vec_mat[
                       // _state_ind], system, _C, eps, ie_factory, fm_gen);
            Eigen::MatrixXd z_vec_grad; // = gradient_from_z_vector(system, m_C,
                                  // m_eps, atoms,
            //                    dS_x_occ_occ, dS_y_occ_occ, dS_z_occ_occ,
            //                    dS_x_occ_virt, dS_y_occ_virt, dS_z_occ_virt,
            //                    dFock_x_occ_virt, dFock_y_occ_virt,
            //                    dFock_z_occ_virt, Z_vec, psFx, psFy, psFz,
            //                    m_2eie_factory, m_fm_gen);
            //            calc_d_Fock_oo_vv(u_x_virt_occ, u_y_virt_occ,
            //            u_z_virt_occ,
            //                    m_fock_matrix_generator,
            //                    dFock_x_occ_occ, dFock_y_occ_occ,
            //                    dFock_z_occ_occ, dS_x_occ_occ, dS_y_occ_occ,
            //                    dS_z_occ_occ, dFock_x_virt_virt,
            //                    dFock_y_virt_virt, dFock_z_virt_virt,
            //                    dS_x_virt_virt, dS_y_virt_virt,
            //                    dS_z_virt_virt, psFx, psFy, psFz, m_eps,
            //                    eps_virt, ci_coeffs_vec_mat[_state_ind ]);

            Eigen::MatrixXd cis_gradient = m_fock_matrix_generator->energy_gradient(
                m_system, m_C, m_eps, atoms);
            cis_gradient += z_vec_grad;
            for (std::size_t n = 0; n < atoms.size(); n++) {
                Eigen::MatrixXd multi_sigma_core_dx;
                Eigen::MatrixXd multi_sigma_core_dy;
                Eigen::MatrixXd multi_sigma_core_dz;

                // calc_sigma_gradient_core(ci_coeffs_vec_mat, pfm_gen, m_eps,
                // system, atoms[n], multi_sigma_core_dx, multi_sigma_core_dy,
                // multi_sigma_core_dz);

                Eigen::MatrixXd
                    multi_sigma_x; // = calc_sigma_gradient(ci_coeffs_vec_mat[
                                   // _state_ind],
                                   //-dS_x_occ_virt[n].transpose(), -0.5 *
                                   //dS_x_occ_occ[n], -0.5 * dS_x_virt_virt[n],
                                   //pF_ov, pF_oo, pF_vv);
                Eigen::MatrixXd
                    multi_sigma_y; // = calc_sigma_gradient(ci_coeffs_vec_mat[
                                   // _state_ind],
                                   //-dS_y_occ_virt[n].transpose(), -0.5 *
                                   //dS_y_occ_occ[n], -0.5 * dS_y_virt_virt[n],
                                   //pF_ov, pF_oo, pF_vv);
                Eigen::MatrixXd
                    multi_sigma_z; // = calc_sigma_gradient(ci_coeffs_vec_mat[
                                   // _state_ind],
                                   //-dS_z_occ_virt[n].transpose(), -0.5 *
                                   //dS_z_occ_occ[n], -0.5 * dS_z_virt_virt[n],
                                   //pF_ov, pF_oo, pF_vv);

                // cis_gradient(n, 0) += (ci_coeffs_vec_mat[state] %
                // (multi_sigma_core_dx + multi_sigma_x)).sum() + _d_delta_eps_accu_dx[
                // n ];

                // cis_gradient(n, 1) += (ci_coeffs_vec_mat[state] %
                // (multi_sigma_core_dy + multi_sigma_y)).sum() + _d_delta_eps_accu_dy[
                // n ];

                // cis_gradient(n, 2) += (ci_coeffs_vec_mat[state] %
                // (multi_sigma_core_dz + multi_sigma_z)).sum() + _d_delta_eps_accu_dz[
                // n ];
            }
            return cis_gradient;
        }
    }
}
