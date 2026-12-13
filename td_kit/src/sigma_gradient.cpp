/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/dFock.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "cphf_kit/cphf_hessian.hpp"
#include "cphf_kit/cphf_linear_response.hpp"
#include "td_kit/cis_gradient.hpp"
#include <boost/numeric/ublas/matrix_proxy.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {

        void CIS_gradient::calc_pseudo_fock(
            const std::vector<Eigen::MatrixXd>& ci_coeffs,
            core::PseudoFockMultiMatrixGenerator& m_fock_matrix_generator,
            Eigen::MatrixXd& F_mo_ov,
            Eigen::MatrixXd& F_mo_oo,
            Eigen::MatrixXd& F_mo_vv)
        {

            std::vector<la::Tensor3> P(2);

            P[core::SPIN_ALPHA].resize(_C.rows(), _C.rows(), 1);
            P[core::SPIN_BETA].resize(_C.rows(), _C.rows(), 1);

            la::slice(P[core::SPIN_ALPHA], 0) =
                core::pseudo_density_matrix(_C, ci_coeffs[_state_ind]);

            P[core::SPIN_BETA] = P[core::SPIN_ALPHA];

            m_fock_matrix_generator.set_density_matrix(P);

            const Eigen::MatrixXd J = m_fock_matrix_generator.coulomb_matrix(0);

            const Eigen::MatrixXd K =
                m_fock_matrix_generator.exchange_matrix(0, core::SPIN_ALPHA);

            const Eigen::MatrixXd F_ao = (_mult == SINGLET) ? J + K : K;

            // transform the pseudo-fock matrix to the MO basis
            const Eigen::MatrixXd F_temp_o = _C_occ.transpose() * F_ao;
            const Eigen::MatrixXd F_temp_v = _C_virt.transpose() * F_ao;
            F_mo_ov = F_temp_o * _C_virt;
            F_mo_oo = F_temp_o * _C_occ;
            F_mo_vv = F_temp_v * _C_virt;
        }

        Eigen::MatrixXd
        CIS_gradient::calc_sigma_gradient(const Eigen::MatrixXd& ci_coeffs,
                                          const Eigen::MatrixXd& u_virt_occ,
                                          const Eigen::MatrixXd& dS_occ_occ,
                                          const Eigen::MatrixXd& dS_virt_virt,
                                          const Eigen::MatrixXd& F_mo_ov,
                                          const Eigen::MatrixXd& F_mo_oo,
                                          const Eigen::MatrixXd& F_mo_vv)
        {
            Eigen::MatrixXd sigma = F_mo_ov * dS_virt_virt;
            sigma += (F_mo_ov.transpose() * dS_occ_occ).transpose() +
                     (F_mo_vv.transpose() * u_virt_occ).transpose();
            sigma *= 2;
            return sigma;
        }

        std::vector<Eigen::MatrixXd> CIS_gradient::calc_Z_vector(
            const Eigen::MatrixXd& F_mo_oo,
            const Eigen::MatrixXd& F_mo_vv,
            const Eigen::MatrixXd& ci_coeffs,
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& C,
            const Eigen::VectorXd& eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen)
        {
            Eigen::MatrixXd X_oo = 2 * F_mo_oo.transpose() * ci_coeffs;
            Eigen::MatrixXd X_vv = 2 * (F_mo_vv * ci_coeffs.transpose()).transpose();

            Eigen::MatrixXd P =
                _C_virt * ci_coeffs.transpose() * ci_coeffs * _C_virt.transpose() -
                _C_occ * ci_coeffs * ci_coeffs.transpose() * _C_occ.transpose();
            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator =
                fm_gen->make(system);
            m_fock_matrix_generator->set_density_matrix(P, P);
            Eigen::MatrixXd F_temp =
                m_fock_matrix_generator->coulomb_matrix() +
                m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
            F_temp = 2 * (_C_virt.transpose() * F_temp * _C_occ).transpose();

            cphf::CPHF_linearResponse_RHF cphf_lr_rhf(
                system, ie_factory, C, eps);

            cphf::CPHF_Hessian cphf_hess(cphf_lr_rhf);
            std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> cphf_input;

            cphf_input.push_back(std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(X_oo, X_oo));
            cphf_input.push_back(std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(X_vv, X_vv));
            cphf_input.push_back(
                std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(F_temp, F_temp));
            Eigen::MatrixXd result =
                cphf_hess.calculate_CPHF_Hessian_given_DDE(cphf_input);
            return cphf_hess.get_U();
        }

        void CIS_gradient::calc_sigma_gradient_core(
            const std::vector<Eigen::MatrixXd>& ci_coeffs,
            core::PseudoFockMultiMatrixGenerator& m_fock_matrix_generator,
            const Eigen::VectorXd& eps,
            std::shared_ptr<const core::System> system,
            std::size_t atom_ind,
            Eigen::MatrixXd& core_grad_dx,
            Eigen::MatrixXd& core_grad_dy,
            Eigen::MatrixXd& core_grad_dz)
        {
            Eigen::MatrixXd dJx, dJy, dJz, dKx, dKy, dKz;

            core_grad_dx.resize(0, 0);
            core_grad_dy.resize(0, 0);
            core_grad_dz.resize(0, 0);

            // const std::size_t no_vectors = ci_coeffs.size();

            boost::multi_array<Eigen::MatrixXd, 2> P(boost::extents[1][2]);

            P[0][0] = core::pseudo_density_matrix(_C, ci_coeffs[_state_ind]);
            P[0][1] = P[0][0];

            core::dF_matrix_generator(system,
                                      _C,
                                      eps,
                                      P[0][0],
                                      dKx,
                                      dKy,
                                      dKz,
                                      dJx,
                                      dJy,
                                      dJz,
                                      atom_ind);
            core_grad_dx = _C_occ.transpose() *
                           ((_mult == SINGLET) ? dJx + dKx : dKx) * _C_virt;
            core_grad_dy = _C_occ.transpose() *
                           ((_mult == SINGLET) ? dJy + dKy : dKy) * _C_virt;
            core_grad_dz = _C_occ.transpose() *
                           ((_mult == SINGLET) ? dJz + dKz : dKz) * _C_virt;
        }
    }
}

namespace {

    Eigen::MatrixXd multiply_by_vector(const Eigen::MatrixXd& mat, const Eigen::VectorXd& vec)
    {
        Eigen::MatrixXd mat_out = Eigen::MatrixXd::Zero(mat.rows(), mat.cols());
        for (unsigned row = 0; row < mat.rows(); row++) {
            for (unsigned col = 0; col < mat.cols(); col++) {
                mat_out(row, col) = mat(row, col) * vec(col);
            }
        }
        return mat_out;
    }
}

namespace niedoida {
    namespace td {

        Eigen::MatrixXd gradient_from_z_vector(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& C,
            const Eigen::VectorXd& eps,
            const std::vector<unsigned>& atoms,
            std::vector<Eigen::MatrixXd>& dS_x_occ_occ,
            std::vector<Eigen::MatrixXd>& dS_y_occ_occ,
            std::vector<Eigen::MatrixXd>& dS_z_occ_occ,
            std::vector<Eigen::MatrixXd>& dS_x_occ_virt,
            std::vector<Eigen::MatrixXd>& dS_y_occ_virt,
            std::vector<Eigen::MatrixXd>& dS_z_occ_virt,
            std::vector<Eigen::MatrixXd>& dFock_x_occ_virt,
            std::vector<Eigen::MatrixXd>& dFock_y_occ_virt,
            std::vector<Eigen::MatrixXd>& dFock_z_occ_virt,
            const std::vector<Eigen::MatrixXd>& z_vec,
            std::vector<Eigen::MatrixXd>& psFx,
            std::vector<Eigen::MatrixXd>& psFy,
            std::vector<Eigen::MatrixXd>& psFz,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen)
        {

            std::size_t n_occ_alpha = system->no_electrons(core::SPIN_ALPHA);
            // std::size_t n_occ_beta = system->no_electrons(core::SPIN_BETA);

            std::size_t n_orbitals = eps.size();
            // std::size_t n_virt_alpha = n_orbitals - n_occ_alpha;

            // const std::size_t no_atoms = system->atoms.size();
            const std::size_t no_un = atoms.size();

            Eigen::MatrixXd gradient = Eigen::MatrixXd::Zero(no_un, 3);

            Eigen::MatrixXd C_all_occ = C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(0, n_occ_alpha - 1));
            Eigen::MatrixXd C_all_occ_t = C_all_occ.transpose();
            Eigen::MatrixXd C_virt =
                C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(n_occ_alpha, n_orbitals - 1));
            Eigen::MatrixXd C_virt_t = C_virt.transpose();
            Eigen::MatrixXd C_t = C.transpose();

            std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> dde_dkappa_dr;

            Eigen::VectorXd eps_virt_vec = eps.segment(n_occ_alpha, (n_orbitals - 1) - n_occ_alpha + 1);

            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator =
                fm_gen->make(system);

            for (std::size_t un_it = 0; un_it < no_un; un_it++) {
                std::size_t n = atoms[un_it];
                Eigen::MatrixXd dde_dkappa_dx =
                    dFock_x_occ_virt[n] -
                    multiply_by_vector(dS_x_occ_virt[n], eps_virt_vec);
                Eigen::MatrixXd dde_dkappa_dy =
                    dFock_y_occ_virt[n] -
                    multiply_by_vector(dS_y_occ_virt[n], eps_virt_vec);
                Eigen::MatrixXd dde_dkappa_dz =
                    dFock_z_occ_virt[n] -
                    multiply_by_vector(dS_z_occ_virt[n], eps_virt_vec);

                Eigen::MatrixXd Px = dS_x_occ_occ[n] * C_all_occ_t;
                Px = C_all_occ * Px;

                Eigen::MatrixXd Py = dS_y_occ_occ[n] * C_all_occ_t;
                Py = C_all_occ * Py;

                Eigen::MatrixXd Pz = dS_z_occ_occ[n] * C_all_occ_t;
                Pz = C_all_occ * Pz;

                m_fock_matrix_generator->set_density_matrix(Px, Px);
                Eigen::MatrixXd fock_m_x =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                fock_m_x = C_all_occ_t * fock_m_x;
                fock_m_x = fock_m_x * C_virt;

                m_fock_matrix_generator->set_density_matrix(Py, Py);
                Eigen::MatrixXd fock_m_y =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                fock_m_y = C_all_occ_t * fock_m_y;
                fock_m_y = fock_m_y * C_virt;

                m_fock_matrix_generator->set_density_matrix(Pz, Pz);
                Eigen::MatrixXd fock_m_z =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                fock_m_z = C_all_occ_t * fock_m_z;
                fock_m_z = fock_m_z * C_virt;

                dde_dkappa_dx -= fock_m_x;
                dde_dkappa_dy -= fock_m_y;
                dde_dkappa_dz -= fock_m_z;

                // TU JEST B KTOREGO SZUKAM
                Eigen::MatrixXd PxA = dS_x_occ_virt[n] * C_virt_t;
                PxA = C_all_occ * PxA;
                PxA = PxA + PxA.transpose().eval();

                Eigen::MatrixXd PyA = dS_y_occ_virt[n] * C_virt_t;
                PyA = C_all_occ * PyA;
                PyA = PyA + PyA.transpose().eval();

                Eigen::MatrixXd PzA = dS_z_occ_virt[n] * C_virt_t;
                PzA = C_all_occ * PzA;
                PzA = PzA + PzA.transpose().eval();

                m_fock_matrix_generator->set_density_matrix(PxA, PxA);
                fock_m_x =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);

                m_fock_matrix_generator->set_density_matrix(PyA, PyA);
                fock_m_y =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);

                m_fock_matrix_generator->set_density_matrix(PzA, PzA);
                fock_m_z =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);

                fock_m_x = C_all_occ_t * fock_m_x;
                fock_m_x = fock_m_x * C_virt;

                fock_m_y = C_all_occ_t * fock_m_y;
                fock_m_y = fock_m_y * C_virt;

                fock_m_z = C_all_occ_t * fock_m_z;
                fock_m_z = fock_m_z * C_virt;

                dde_dkappa_dx -= fock_m_x;
                dde_dkappa_dy -= fock_m_y;
                dde_dkappa_dz -= fock_m_z;

                dde_dkappa_dx *= 2;
                dde_dkappa_dy *= 2;
                dde_dkappa_dz *= 2;

                gradient(un_it, 0) = (dde_dkappa_dx.cwiseProduct((z_vec[1] - z_vec[0] + z_vec[2]))).sum();
                gradient(un_it, 1) = (dde_dkappa_dy.cwiseProduct((z_vec[1] - z_vec[0] + z_vec[2]))).sum();
                gradient(un_it, 2) = (dde_dkappa_dz.cwiseProduct((z_vec[1] - z_vec[0] + z_vec[2]))).sum();
            }
            return gradient;
        }

        void
        calc_psF(std::shared_ptr<const core::System> system,
                 std::vector<Eigen::MatrixXd>& psFx,
                 std::vector<Eigen::MatrixXd>& psFy,
                 std::vector<Eigen::MatrixXd>& psFz,
                 const Eigen::MatrixXd& C,
                 const Eigen::VectorXd& eps,
                 const std::vector<unsigned>& atoms,
                 std::vector<Eigen::MatrixXd>& dS_x_occ_occ,
                 std::vector<Eigen::MatrixXd>& dS_y_occ_occ,
                 std::vector<Eigen::MatrixXd>& dS_z_occ_occ,
                 std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen)
        {
            psFx.clear();
            psFy.clear();
            psFz.clear();

            std::size_t n_occ_alpha = system->no_electrons(core::SPIN_ALPHA);
            // std::size_t n_occ_beta = system->no_electrons(core::SPIN_BETA);

            std::size_t n_orbitals = eps.size();
            // std::size_t n_virt_alpha = n_orbitals - n_occ_alpha;

            // const std::size_t no_atoms = system->atoms.size();
            const std::size_t no_un = atoms.size();

            Eigen::MatrixXd C_all_occ = C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(0, n_occ_alpha - 1));
            Eigen::MatrixXd C_all_occ_t = C_all_occ.transpose();
            Eigen::MatrixXd C_virt =
                C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(n_occ_alpha, n_orbitals - 1));
            Eigen::MatrixXd C_virt_t = C_virt.transpose();
            Eigen::MatrixXd C_t = C.transpose();

            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator =
                fm_gen->make(system);

            for (std::size_t un_it = 0; un_it < no_un; un_it++) {
                std::size_t n = atoms[un_it];

                Eigen::MatrixXd Px = dS_x_occ_occ[n] * C_all_occ_t;
                Px = C_all_occ * Px;

                Eigen::MatrixXd Py = dS_y_occ_occ[n] * C_all_occ_t;
                Py = C_all_occ * Py;

                Eigen::MatrixXd Pz = dS_z_occ_occ[n] * C_all_occ_t;
                Pz = C_all_occ * Pz;

                m_fock_matrix_generator->set_density_matrix(Px, Px);
                Eigen::MatrixXd fock_m_x =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                Eigen::MatrixXd fock_m_x_full = C_t * fock_m_x;
                fock_m_x_full = fock_m_x_full * C;

                m_fock_matrix_generator->set_density_matrix(Py, Py);
                Eigen::MatrixXd fock_m_y =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                Eigen::MatrixXd fock_m_y_full = C_t * fock_m_y;
                fock_m_y_full = fock_m_y_full * C;

                m_fock_matrix_generator->set_density_matrix(Pz, Pz);
                Eigen::MatrixXd fock_m_z =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
                Eigen::MatrixXd fock_m_z_full = C_t * fock_m_z;
                fock_m_z_full = fock_m_z_full * C;

                psFx.push_back(fock_m_x_full);
                psFy.push_back(fock_m_y_full);
                psFz.push_back(fock_m_z_full);
            }
        }
    }
}
