/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/cis_gradient.hpp"
#include "core_kit/dFock.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "cphf_kit/cphf_linear_response.hpp"
#include <boost/numeric/ublas/matrix_proxy.hpp>

namespace niedoida {
    namespace td {

        CIS_gradient::CIS_gradient(
            CIS_gradient::Multiplicity multiplicity,
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd C,
            const Eigen::VectorXd eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_roots,
            std::size_t state_ind,
            const std::vector<unsigned>& unique_atoms)
        {
            _no_frozen = no_frozen;
            _no_deleted = no_deleted;
            _no_states = no_states;
            _no_roots = no_roots;
            _no_occ = system->no_electrons(core::SPIN_ALPHA);
            _no_orbitals = eps.size();
            _no_virt = _no_orbitals - _no_occ;
            _C_virt = C(Eigen::seq(0, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1));
            _C_occ = C(Eigen::seq(0, _no_orbitals - 1), Eigen::seq(0, _no_occ - 1));
            _C = C;
            _mult = multiplicity;
            _no_atoms = system->atoms.size();
            _unique_atoms = unique_atoms;
            _state_ind = state_ind;
        }

        std::vector<Eigen::MatrixXd> transform_ci_coeffs(Eigen::MatrixXd ci_coeffs_v,
                                                   unsigned m_no_occ,
                                                   unsigned m_no_virt,
                                                   unsigned m_no_frozen,
                                                   unsigned m_no_deleted)
        {
            const std::size_t no_rows = ci_coeffs_v.rows();
            const std::size_t no_cols = ci_coeffs_v.cols();

            const std::size_t eno = m_no_occ - m_no_frozen;
            const std::size_t env = m_no_virt - m_no_deleted;

            assert(no_rows == eno * env);

            std::vector<Eigen::MatrixXd> ci_coeffs(no_cols);

            // all the operations we gonna do are easier to express using
            // matrices, so transform the vectors we've got to matrices
            for (std::size_t n = 0; n < no_cols; ++n) {
                ci_coeffs[n].resize(eno, env);

                // double* p = &(ci_coeffs[n](0, 0));
                for (std::size_t i = 0; i < no_rows; ++i)
                    ci_coeffs[n](i / env, i % env) = ci_coeffs_v(i, n);
            }

            return ci_coeffs;
        }

        Eigen::MatrixXd CIS_gradient::calc_cis_gradient(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd C,
            const Eigen::VectorXd eps,
            const Eigen::MatrixXd coeffs,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen)
        {

            // const std::size_t no_atoms = system->atoms.size();

            Eigen::VectorXd eps_virt = Eigen::VectorXd::Zero(_no_virt);

            for (unsigned virt_ind = 0; virt_ind < _no_virt; virt_ind++) {
                eps_virt(virt_ind) = eps(virt_ind + _no_occ);
            }

            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator =
                fm_gen->make(system);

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
                system,
                ie_factory,
                /*integral_threshold*/ 1e-10);
            core::calc_all_dS_dFock(system,
                                    _C,
                                    eps,
                                    _unique_atoms,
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

            unsigned u_size = _unique_atoms.size();
            if (_no_virt > 0) {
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
            std::vector<Eigen::MatrixXd> ci_coeffs_vec_mat = transform_ci_coeffs(
                coeffs, _no_occ, _no_virt, _no_frozen, _no_deleted);
            Eigen::MatrixXd pF_ov, pF_oo, pF_vv;
            calc_pseudo_fock(ci_coeffs_vec_mat, pfm_gen, pF_ov, pF_oo, pF_vv);
            calc_psF(system,
                     psFx,
                     psFy,
                     psFz,
                     _C,
                     eps,
                     _unique_atoms,
                     dS_x_occ_occ,
                     dS_y_occ_occ,
                     dS_z_occ_occ,
                     fm_gen);
            std::vector<Eigen::MatrixXd> Z_vec =
                calc_Z_vector(pF_oo,
                              pF_vv,
                              ci_coeffs_vec_mat[_state_ind],
                              system,
                              _C,
                              eps,
                              ie_factory,
                              fm_gen);
            Eigen::MatrixXd z_vec_grad = gradient_from_z_vector(system,
                                                          _C,
                                                          eps,
                                                          _unique_atoms,
                                                          dS_x_occ_occ,
                                                          dS_y_occ_occ,
                                                          dS_z_occ_occ,
                                                          dS_x_occ_virt,
                                                          dS_y_occ_virt,
                                                          dS_z_occ_virt,
                                                          dFock_x_occ_virt,
                                                          dFock_y_occ_virt,
                                                          dFock_z_occ_virt,
                                                          Z_vec,
                                                          psFx,
                                                          psFy,
                                                          psFz,
                                                          ie_factory,
                                                          fm_gen);
            calc_d_Fock_oo_vv(u_x_virt_occ,
                              u_y_virt_occ,
                              u_z_virt_occ,
                              m_fock_matrix_generator,
                              dFock_x_occ_occ,
                              dFock_y_occ_occ,
                              dFock_z_occ_occ,
                              dS_x_occ_occ,
                              dS_y_occ_occ,
                              dS_z_occ_occ,
                              dFock_x_virt_virt,
                              dFock_y_virt_virt,
                              dFock_z_virt_virt,
                              dS_x_virt_virt,
                              dS_y_virt_virt,
                              dS_z_virt_virt,
                              psFx,
                              psFy,
                              psFz,
                              eps,
                              eps_virt,
                              ci_coeffs_vec_mat[_state_ind]);

            Eigen::MatrixXd cis_gradient = m_fock_matrix_generator->energy_gradient(
                system, _C, eps, _unique_atoms);
            cis_gradient += z_vec_grad;
            for (std::size_t n = 0; n < _unique_atoms.size(); n++) {
                Eigen::MatrixXd multi_sigma_core_dx;
                Eigen::MatrixXd multi_sigma_core_dy;
                Eigen::MatrixXd multi_sigma_core_dz;

                calc_sigma_gradient_core(ci_coeffs_vec_mat,
                                         pfm_gen,
                                         eps,
                                         system,
                                         _unique_atoms[n],
                                         multi_sigma_core_dx,
                                         multi_sigma_core_dy,
                                         multi_sigma_core_dz);

                Eigen::MatrixXd multi_sigma_x =
                    calc_sigma_gradient(ci_coeffs_vec_mat[_state_ind],
                                        -dS_x_occ_virt[n].transpose(),
                                        -0.5 * dS_x_occ_occ[n],
                                        -0.5 * dS_x_virt_virt[n],
                                        pF_ov,
                                        pF_oo,
                                        pF_vv);
                Eigen::MatrixXd multi_sigma_y =
                    calc_sigma_gradient(ci_coeffs_vec_mat[_state_ind],
                                        -dS_y_occ_virt[n].transpose(),
                                        -0.5 * dS_y_occ_occ[n],
                                        -0.5 * dS_y_virt_virt[n],
                                        pF_ov,
                                        pF_oo,
                                        pF_vv);
                Eigen::MatrixXd multi_sigma_z =
                    calc_sigma_gradient(ci_coeffs_vec_mat[_state_ind],
                                        -dS_z_occ_virt[n].transpose(),
                                        -0.5 * dS_z_occ_occ[n],
                                        -0.5 * dS_z_virt_virt[n],
                                        pF_ov,
                                        pF_oo,
                                        pF_vv);

                cis_gradient(n, 0) +=
                    ci_coeffs_vec_mat[_state_ind].cwiseProduct(multi_sigma_core_dx + multi_sigma_x).sum() +
                    _d_delta_eps_accu_dx[n];

                cis_gradient(n, 1) +=
                    ci_coeffs_vec_mat[_state_ind].cwiseProduct(multi_sigma_core_dy + multi_sigma_y).sum() +
                    _d_delta_eps_accu_dy[n];

                cis_gradient(n, 2) +=
                    ci_coeffs_vec_mat[_state_ind].cwiseProduct(multi_sigma_core_dz + multi_sigma_z).sum() +
                    _d_delta_eps_accu_dz[n];
            }
            return cis_gradient;
        }

        Eigen::MatrixXd energy_gradient_cis(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd C,
            const Eigen::VectorXd eps,
            const Eigen::MatrixXd coefs,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_roots,
            const std::vector<unsigned>& unique_atoms,
            std::size_t state_ind,
            bool singlet = true)
        {

            CIS_gradient cis_grad(singlet ? CIS_gradient::SINGLET
                                          : CIS_gradient::TRIPLET,
                                  system,
                                  C,
                                  eps,
                                  ie_factory,
                                  no_frozen,
                                  no_deleted,
                                  no_states,
                                  no_roots,
                                  state_ind,
                                  unique_atoms);

            return cis_grad.calc_cis_gradient(
                system, C, eps, coefs, ie_factory, fm_gen);
        }
    }
}
