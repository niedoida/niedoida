/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "td_kit/restricted_td.hpp"

#include "gto_kit/os1_integral_engine.hpp"
#include "td_kit/excitation_irreps.hpp"

#include <cmath>

namespace niedoida {
    namespace td {
        RestrictedTD::RestrictedTD(std::shared_ptr<const core::System> system,
                                   const Eigen::MatrixXd& mo_coeffs,
                                   unsigned no_frozen,
                                   unsigned no_deleted) :
            m_no_frozen(no_frozen),
            m_no_deleted(no_deleted),
            m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
            m_no_virt(system->basis_set.real_size() - m_no_occ),
            m_n((m_no_occ - no_frozen) * (m_no_virt - no_deleted)),
            m_irreps(excitation_irreps(
                *system,
                mo_coeffs.middleCols(no_frozen, m_no_occ - no_frozen),
                mo_coeffs.middleCols(m_no_occ, m_no_virt - no_deleted))),
            m_no_states_converged(0)
        {
            log_excitation_irreps(*system, m_irreps);
        }

        Eigen::MatrixXd RestrictedTD::transition_dipoles(
            const core::System& system,
            const Eigen::MatrixXd& mo_coeffs,
            unsigned no_frozen,
            unsigned no_deleted,
            const Eigen::MatrixXd& amplitudes) const
        {
            const Eigen::Index eff_no_occ = m_no_occ - no_frozen;
            const Eigen::Index eff_no_virt = m_no_virt - no_deleted;

            const Eigen::MatrixXd C_occ =
                mo_coeffs.middleCols(no_frozen, eff_no_occ);
            const Eigen::MatrixXd C_virt =
                mo_coeffs.middleCols(m_no_occ, eff_no_virt);

            gto::OS1MultipoleIntegralEngine mie(system);
            const Eigen::MatrixXd d[3] = {mie.dipole_matrices()[0],
                                          mie.dipole_matrices()[1],
                                          mie.dipole_matrices()[2]};

            typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic,
                                  Eigen::RowMajor> RowMajorMatrix;

            Eigen::MatrixXd dipoles =
                Eigen::MatrixXd::Zero(amplitudes.cols(), 3);

            for (Eigen::Index k = 0; k < amplitudes.cols(); ++k) {
                const Eigen::VectorXd t = amplitudes.col(k);
                const Eigen::Map<const RowMajorMatrix> T_mo(
                    t.data(), eff_no_occ, eff_no_virt);
                const Eigen::MatrixXd T =
                    std::sqrt(2.0) * C_occ * T_mo * C_virt.transpose();

                for (unsigned l = 0; l < 3; ++l)
                    dipoles(k, l) = T.cwiseProduct(d[l]).sum();
            }

            return dipoles;
        }
    }
}
