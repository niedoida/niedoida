/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/fock_matrix_generator.hpp"

#include "core_kit/os1_integral_gradient_engine.hpp"

#include "scf_kit/scf_utils.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace core {

        std::vector<la::Tensor3> PureKSFockMatrixGenerator::matrix_core_gradient(
            const std::vector<unsigned>& atoms) const
        {
            const std::size_t n = atoms.size();
            const std::size_t no_orbitals = m_P[SPIN_ALPHA].rows();

            std::vector<la::Tensor3> g(
                n, la::zeros(no_orbitals, no_orbitals, 3));
            for (std::size_t index = 0; index < n; ++index) {
                const std::size_t a = atoms[index];

                OS1OneElectronIntegralGradientEngine gradient_engine(m_system);

                Eigen::MatrixXd dTx;
                Eigen::MatrixXd dTy;
                Eigen::MatrixXd dTz;

                Eigen::MatrixXd dVnex;
                Eigen::MatrixXd dVney;
                Eigen::MatrixXd dVnez;

                gradient_engine.kinetic_gradient(a, dTx, dTy, dTz);

                gradient_engine.ne_gradient(a, dVnex, dVney, dVnez);

                // summing up T and Vne gradient matrices
                dTx -= dVnex;
                dTy -= dVney;
                dTz -= dVnez;

                la::slice(g[index], 0) += dTx;
                la::slice(g[index], 1) += dTy;
                la::slice(g[index], 2) += dTz;
            }

            std::vector<la::Tensor3> g_coulomb = coulomb_matrix_core_gradient();
            std::vector<la::Tensor3> g_exchange =
                exchange_matrix_core_gradient();

            for (std::size_t atom_ind = 0; atom_ind < n; atom_ind++)
                g[atom_ind] += g_coulomb[atom_ind] - g_exchange[atom_ind];

            return g;
        }
    }
}
