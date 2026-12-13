/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/hessian_engine.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "cphf_kit/cphf_hessian.hpp"
#include "cphf_kit/cphf_linear_response.hpp"

#include "scf_kit/scf_utils.hpp"

#include <cstdio>

#include "scf_kit/scf_utils.hpp"

#include <cmath>
#include <string>
#include <utility>
#include <vector>

#include <boost/numeric/ublas/io.hpp>

#include "misc_kit/special_functions.hpp"

#include "core_kit/basis_set_info.hpp"
#include "core_kit/shell_quartet.hpp"
#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"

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
    namespace core {
        void energy_hessian_from_cphf(
            std::shared_ptr<const System> system,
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
            std::vector<Eigen::MatrixXd>& u_x,
            std::vector<Eigen::MatrixXd>& u_y,
            std::vector<Eigen::MatrixXd>& u_z,
            std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
            std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen)
        {

            std::size_t n_occ_alpha = system->no_electrons(SPIN_ALPHA);

            std::size_t n_orbitals = eps.size();
            std::size_t n_virt_alpha = n_orbitals - n_occ_alpha;

            const std::size_t no_atoms = system->atoms.size();

            Eigen::MatrixXd C_all_occ = C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(0, n_occ_alpha - 1));
            Eigen::MatrixXd C_all_occ_t = C_all_occ.transpose();
            Eigen::MatrixXd C_virt =
                C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(n_occ_alpha, n_orbitals - 1));

            Eigen::MatrixXd C_virt_t = C_virt.transpose();

            cphf::CPHF_linearResponse_RHF cphf_lr_rhf(
                system, ie_factory, fm_gen, C, eps);

            cphf::CPHF_Hessian cphf_hess(cphf_lr_rhf);

            std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> dde_dkappa_dr;

            Eigen::VectorXd eps_virt_vec = eps.segment(n_occ_alpha, (n_orbitals - 1) - n_occ_alpha + 1);

            std::unique_ptr<FockMatrixGenerator> m_fock_matrix_generator =
                fm_gen->make(system);

            const std::size_t lumo_idx = system->no_electrons(core::SPIN_ALPHA);
            Eigen::MatrixXd not_fake_P = scf::density_matrix(C, lumo_idx);

            for (std::size_t n = 0; n < no_atoms; n++) {
                Eigen::MatrixXd dde_dkappa_dx =
                    dFock_x_occ_virt[n] -
                    multiply_by_vector(dS_x_occ_virt[n], eps_virt_vec);
                Eigen::MatrixXd dde_dkappa_dy =
                    dFock_y_occ_virt[n] -
                    multiply_by_vector(dS_y_occ_virt[n], eps_virt_vec);
                Eigen::MatrixXd dde_dkappa_dz =
                    dFock_z_occ_virt[n] -
                    multiply_by_vector(dS_z_occ_virt[n], eps_virt_vec);

                Eigen::MatrixXd Px = C_all_occ * dS_x_occ_occ[n] * C_all_occ_t;

                Eigen::MatrixXd Py = C_all_occ * dS_y_occ_occ[n] * C_all_occ_t;

                Eigen::MatrixXd Pz = C_all_occ * dS_z_occ_occ[n] * C_all_occ_t;

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, Px, Px);
                Eigen::MatrixXd fock_m_x =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix_deriv_C(
                        SPIN_ALPHA);
                fock_m_x = C_all_occ_t * fock_m_x * C_virt;

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, Py, Py);
                Eigen::MatrixXd fock_m_y =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix_deriv_C(
                        SPIN_ALPHA);
                fock_m_y = C_all_occ_t * fock_m_y * C_virt;

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, Pz, Pz);
                Eigen::MatrixXd fock_m_z =
                    m_fock_matrix_generator->coulomb_matrix() +
                    m_fock_matrix_generator->exchange_matrix_deriv_C(
                        SPIN_ALPHA);
                fock_m_z = C_all_occ_t * fock_m_z * C_virt;

                dde_dkappa_dx -= fock_m_x;
                dde_dkappa_dy -= fock_m_y;
                dde_dkappa_dz -= fock_m_z;

                Eigen::MatrixXd PxA = dS_x_occ_virt[n] * C_virt_t;
                PxA = C_all_occ * PxA;
                PxA = PxA + PxA.transpose().eval();

                Eigen::MatrixXd PyA = dS_y_occ_virt[n] * C_virt_t;
                PyA = C_all_occ * PyA;
                PyA = PyA + PyA.transpose().eval();

                Eigen::MatrixXd PzA = dS_z_occ_virt[n] * C_virt_t;
                PzA = C_all_occ * PzA;
                PzA = PzA + PzA.transpose().eval();

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, PxA, PxA);
                fock_m_x = m_fock_matrix_generator->coulomb_matrix() +
                           m_fock_matrix_generator->exchange_matrix_deriv_C(
                               SPIN_ALPHA);

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, PyA, PyA);
                fock_m_y = m_fock_matrix_generator->coulomb_matrix() +
                           m_fock_matrix_generator->exchange_matrix_deriv_C(
                               SPIN_ALPHA);

                m_fock_matrix_generator->set_density_matrix_for_CPHF(
                    not_fake_P, not_fake_P, PzA, PzA);
                fock_m_z = m_fock_matrix_generator->coulomb_matrix() +
                           m_fock_matrix_generator->exchange_matrix_deriv_C(
                               SPIN_ALPHA);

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

                dde_dkappa_dr.push_back(std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(
                    dde_dkappa_dx, dde_dkappa_dx));
                dde_dkappa_dr.push_back(std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(
                    dde_dkappa_dy, dde_dkappa_dy));
                dde_dkappa_dr.push_back(std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(
                    dde_dkappa_dz, dde_dkappa_dz));
            }

            std::vector<Eigen::MatrixXd> u;
            if (n_virt_alpha > 0) {
                cphf_hess.calc_u_matrices(dde_dkappa_dr);
                u = cphf_hess.get_U();
                unsigned u_size = u.size() / 3;
                u_x.resize(u_size);
                u_y.resize(u_size);
                u_z.resize(u_size);

                for (unsigned i = 0; i < u_size; i++) {
                    u_x[i] = u[3 * i];
                    u_y[i] = u[3 * i + 1];
                    u_z[i] = u[3 * i + 2];
                }
            } else {
                for (unsigned i = 0; i < no_atoms; i++) {
                    u_x.push_back(
                        Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha));
                    u_y.push_back(
                        Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha));
                    u_z.push_back(
                        Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha));
                }
            }
        }
    }
}
