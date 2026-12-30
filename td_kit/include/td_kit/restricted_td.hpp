/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_RESTRICTED_TD
#define NIEDOIDA_TD_KIT_RESTRICTED_TD

#include "core_kit/system.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"

#include <cstddef>
#include <vector>

namespace niedoida {
    namespace td {
        class RestrictedTD {
        public:

            enum Multiplicity {
                SINGLET,
                TRIPLET
            };

            RestrictedTD(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& mo_coeffs,
                unsigned no_frozen,
                unsigned no_deleted);

            virtual ~RestrictedTD() {}


            Eigen::VectorXd energies(bool all = false) const;
            Eigen::MatrixXd coefficients(bool all = false) const;
            const unsigned& no_states_converged() const;
            Eigen::MatrixXd transition_dipoles(bool all = false) const;

        protected:
            unsigned m_no_frozen;
            unsigned m_no_deleted;
            unsigned m_no_occ;
            unsigned m_no_virt;
            unsigned m_n;
            // of the excitations, see excitation_irreps
            std::vector<std::size_t> m_irreps;
            Eigen::VectorXd m_energies;
            Eigen::MatrixXd m_coefficients;
            unsigned m_no_states_converged;
            Eigen::MatrixXd m_transition_dipoles;

            // Ground-to-excited transition dipoles, one row per column of
            // amplitudes: sqrt(2) sum_ia T_ia <i|r|a> with T = X (TDA) or
            // T = X + Y (RPA), for singlet states.
            Eigen::MatrixXd transition_dipoles(
                const core::System& system,
                const Eigen::MatrixXd& mo_coeffs,
                unsigned no_frozen,
                unsigned no_deleted,
                const Eigen::MatrixXd& amplitudes) const;
        };

        inline
        Eigen::VectorXd RestrictedTD::energies(bool all) const
        {
            if (all == true)
                return m_energies;

            return m_energies.head(m_no_states_converged);

        }


        inline
        Eigen::MatrixXd RestrictedTD::coefficients(bool all) const
        {
            if (all == true)
                return m_coefficients;

            return m_coefficients.leftCols(m_no_states_converged);
        }

        inline
        Eigen::MatrixXd RestrictedTD::transition_dipoles(bool all) const
        {
            if (all == true)
                return m_transition_dipoles;

            return m_transition_dipoles.topRows(m_no_states_converged);
        }
    }
}

#endif
