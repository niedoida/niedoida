/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/promolecule.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/system.hpp"
#include "td_kit/cis_gradient.hpp"
#include <Eigen/Dense>

namespace {
    Eigen::MatrixXd
    pseudo_fock_u(const Eigen::MatrixXd& u_virt_occ,
                  const Eigen::MatrixXd& C_occ_t,
                  const Eigen::MatrixXd& C_virt,
                  const Eigen::MatrixXd& C_t,
                  const Eigen::MatrixXd& C,
                  std::unique_ptr<niedoida::core::FockMatrixGenerator>&
                      m_fock_matrix_generator)
    {
        Eigen::MatrixXd P = u_virt_occ * C_occ_t;
        P = C_virt * P;
        P = P + P.transpose().eval();
        m_fock_matrix_generator->set_density_matrix(P, P);
        Eigen::MatrixXd F_temp = m_fock_matrix_generator->coulomb_matrix() +
                           m_fock_matrix_generator->exchange_matrix(
                               niedoida::core::SPIN_ALPHA);
        F_temp = C_t * F_temp;
        return F_temp * C;
    }
}

namespace niedoida {
    namespace td {

        void CIS_gradient::calc_d_Fock_oo_vv(
            const std::vector<Eigen::MatrixXd>& u_x_virt_occ,
            const std::vector<Eigen::MatrixXd>& u_y_virt_occ,
            const std::vector<Eigen::MatrixXd>& u_z_virt_occ,
            std::unique_ptr<core::FockMatrixGenerator>& m_fock_matrix_generator,
            const std::vector<Eigen::MatrixXd>& dFock_x_occ_occ,
            const std::vector<Eigen::MatrixXd>& dFock_y_occ_occ,
            const std::vector<Eigen::MatrixXd>& dFock_z_occ_occ,
            const std::vector<Eigen::MatrixXd>& dS_x_occ_occ,
            const std::vector<Eigen::MatrixXd>& dS_y_occ_occ,
            const std::vector<Eigen::MatrixXd>& dS_z_occ_occ,
            const std::vector<Eigen::MatrixXd>& dFock_x_virt_virt,
            const std::vector<Eigen::MatrixXd>& dFock_y_virt_virt,
            const std::vector<Eigen::MatrixXd>& dFock_z_virt_virt,
            const std::vector<Eigen::MatrixXd>& dS_x_virt_virt,
            const std::vector<Eigen::MatrixXd>& dS_y_virt_virt,
            const std::vector<Eigen::MatrixXd>& dS_z_virt_virt,
            const std::vector<Eigen::MatrixXd>& psFx,
            const std::vector<Eigen::MatrixXd>& psFy,
            const std::vector<Eigen::MatrixXd>& psFz,
            const Eigen::VectorXd& eps,
            const Eigen::VectorXd& eps_virt,
            const Eigen::MatrixXd& ci_coeffs)
        {
            _d_delta_eps_accu_dx.resize(_unique_atoms.size());
            _d_delta_eps_accu_dy.resize(_unique_atoms.size());
            _d_delta_eps_accu_dz.resize(_unique_atoms.size());

            Eigen::RowVectorXd eps_occ = (eps.segment(0, (_no_occ - 1) + 1)).transpose();

            Eigen::MatrixXd C_t = _C.transpose();
            for (std::size_t n = 0; n < _unique_atoms.size(); n++) {

                Eigen::MatrixXd dF_all_occ_occ_dx, dF_all_occ_occ_dy,
                    dF_all_occ_occ_dz;
                Eigen::MatrixXd dF_all_virt_virt_dx, dF_all_virt_virt_dy,
                    dF_all_virt_virt_dz;

                Eigen::MatrixXd psF_ux = pseudo_fock_u(u_x_virt_occ[n],
                                                 _C_occ.transpose(),
                                                 _C_virt,
                                                 C_t,
                                                 _C,
                                                 m_fock_matrix_generator);
                Eigen::MatrixXd psF_uy = pseudo_fock_u(u_y_virt_occ[n],
                                                 _C_occ.transpose(),
                                                 _C_virt,
                                                 C_t,
                                                 _C,
                                                 m_fock_matrix_generator);
                Eigen::MatrixXd psF_uz = pseudo_fock_u(u_z_virt_occ[n],
                                                 _C_occ.transpose(),
                                                 _C_virt,
                                                 C_t,
                                                 _C,
                                                 m_fock_matrix_generator);

                dF_all_occ_occ_dx =
                    dFock_x_occ_occ[n] - (dS_x_occ_occ[n].array().rowwise() * eps_occ.array()).matrix() +
                    -psFx[n](Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1)) +
                    psF_ux(Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1));

                dF_all_occ_occ_dy = dFock_y_occ_occ[n] -
                                    (dS_y_occ_occ[n].array().rowwise() * eps_occ.array()).matrix() -
                                    psFy[n](Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1)) +
                                    psF_uy(Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1));

                dF_all_occ_occ_dz =
                    dFock_z_occ_occ[n] -
                    (dS_z_occ_occ[n].array().colwise() * eps_occ.transpose().array()).matrix() -
                    psFz[n](Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1)) +
                    psF_uz(Eigen::seq(0, _no_occ - 1), Eigen::seq(0, _no_occ - 1));

                dF_all_virt_virt_dx =
                    dFock_x_virt_virt[n] -
                    (dS_x_virt_virt[n].array().rowwise() * eps_virt.transpose().array()).matrix() -
                    psFx[n](Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1)) +
                    psF_ux(Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1));

                dF_all_virt_virt_dy =
                    dFock_y_virt_virt[n] -
                    (dS_y_virt_virt[n].array().rowwise() * eps_virt.transpose().array()).matrix() -
                    psFy[n](Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1)) +
                    psF_uy(Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1));

                dF_all_virt_virt_dz =
                    dFock_z_virt_virt[n] -
                    (dS_z_virt_virt[n].array().colwise() * eps_virt.array()).matrix() -
                    psFz[n](Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1)) +
                    psF_uz(Eigen::seq(_no_occ, _no_orbitals - 1), Eigen::seq(_no_occ, _no_orbitals - 1));

                _d_delta_eps_accu_dx[n] =
                    (ci_coeffs * dF_all_virt_virt_dx *
                                ci_coeffs.transpose()).trace() -
                    (ci_coeffs.transpose() * dF_all_occ_occ_dx *
                                ci_coeffs).trace();
                _d_delta_eps_accu_dy[n] =
                    (ci_coeffs * dF_all_virt_virt_dy *
                                ci_coeffs.transpose()).trace() -
                    (ci_coeffs.transpose() * dF_all_occ_occ_dy *
                                ci_coeffs).trace();
                _d_delta_eps_accu_dz[n] =
                    (ci_coeffs * dF_all_virt_virt_dz *
                                ci_coeffs.transpose()).trace() -
                    (ci_coeffs.transpose() * dF_all_occ_occ_dz *
                                ci_coeffs).trace();
            }
        }
    }
}
