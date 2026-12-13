/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/dFock.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "cphf_kit/cphf_linear_response.hpp"
#include "scf_kit/scf_utils.hpp"

#include <cstdio>

#include "scf_kit/scf_utils.hpp"

#include <cmath>
#include <string>
#include <vector>

#include <boost/numeric/ublas/matrix_proxy.hpp>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/shell_quartet.hpp"
#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace core {

        void
        calc_dS_dFock(std::shared_ptr<const System> system,
                      std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen,
                      const Eigen::MatrixXd& C,
                      std::vector<unsigned>& atoms,
                      std::vector<Eigen::MatrixXd>& dS_x_occ_occ,
                      std::vector<Eigen::MatrixXd>& dS_y_occ_occ,
                      std::vector<Eigen::MatrixXd>& dS_z_occ_occ,
                      std::vector<Eigen::MatrixXd>& dFock_x_occ_occ,
                      std::vector<Eigen::MatrixXd>& dFock_y_occ_occ,
                      std::vector<Eigen::MatrixXd>& dFock_z_occ_occ,
                      std::vector<Eigen::MatrixXd>& dS_x_occ_virt,
                      std::vector<Eigen::MatrixXd>& dS_y_occ_virt,
                      std::vector<Eigen::MatrixXd>& dS_z_occ_virt,
                      std::vector<Eigen::MatrixXd>& dFock_x_occ_virt,
                      std::vector<Eigen::MatrixXd>& dFock_y_occ_virt,
                      std::vector<Eigen::MatrixXd>& dFock_z_occ_virt)
        {

            dS_x_occ_occ.clear();
            dS_y_occ_occ.clear();
            dS_z_occ_occ.clear();
            dFock_x_occ_occ.clear();
            dFock_y_occ_occ.clear();
            dFock_z_occ_occ.clear();
            dS_x_occ_virt.clear();
            dS_y_occ_virt.clear();
            dS_z_occ_virt.clear();
            dFock_x_occ_virt.clear();
            dFock_y_occ_virt.clear();
            dFock_z_occ_virt.clear();

            const unsigned n_atoms = atoms.size();
            unsigned n_occ = system->no_electrons(SPIN_ALPHA);
            unsigned n_orbitals = C.rows();

            std::unique_ptr<FockMatrixGenerator> FMG =
                fm_gen->make(system);
            Eigen::MatrixXd C_occ = C(Eigen::seq(0, n_orbitals - 1), Eigen::seq(0, n_occ - 1));
            Eigen::MatrixXd C_occ_t = C_occ.transpose();
            Eigen::MatrixXd P = scf::density_matrix(C, n_occ);
            FMG->set_density_matrix(P, P);
            FMG->calc_matrix_core_gradient(atoms, P);

            std::vector<la::Tensor3> dF_core = FMG->matrix_core_gradient(atoms);

            core::OS1OneElectronIntegralGradientEngine gradient_engine(system);

            Eigen::MatrixXd C_t = C.transpose();

            for (std::size_t atom = 0; atom < n_atoms; atom++) {

                Eigen::MatrixXd dsx;
                Eigen::MatrixXd dsy;
                Eigen::MatrixXd dsz;

                gradient_engine.overlap_gradient(atom, dsx, dsy, dsz);

                Eigen::MatrixXd s_x_temp = C_t * dsx * C;
                Eigen::MatrixXd s_y_temp = C_t * dsy * C;
                Eigen::MatrixXd s_z_temp = C_t * dsz * C;

                dS_x_occ_occ.push_back(s_x_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));
                dS_y_occ_occ.push_back(s_y_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));
                dS_z_occ_occ.push_back(s_z_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));

                dS_x_occ_virt.push_back(
                    s_x_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));
                dS_y_occ_virt.push_back(
                    s_y_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));
                dS_z_occ_virt.push_back(
                    s_z_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));

                Eigen::MatrixXd Fx_temp = C_t * la::slice(dF_core[atom], 0) * C;
                Eigen::MatrixXd Fy_temp = C_t * la::slice(dF_core[atom], 1) * C;
                Eigen::MatrixXd Fz_temp = C_t * la::slice(dF_core[atom], 2) * C;

                dFock_x_occ_occ.push_back(Fx_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));
                dFock_y_occ_occ.push_back(Fy_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));
                dFock_z_occ_occ.push_back(Fz_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(0, n_occ - 1)));

                dFock_x_occ_virt.push_back(
                    Fx_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));
                dFock_y_occ_virt.push_back(
                    Fy_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));
                dFock_z_occ_virt.push_back(
                    Fz_temp(Eigen::seq(0, n_occ - 1), Eigen::seq(n_occ, n_orbitals - 1)));
            }
        }
    }
}
