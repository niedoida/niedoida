/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_EXCITED_STATE_FOLLOWER_HPP
#define NIEDOIDA_EXCITED_STATE_FOLLOWER_HPP

#include <vector>

#include <Eigen/Dense>

#include "niedoida/closed_shell_td.hpp"
#include "niedoida/input_data.hpp"
#include "td_kit/excited_state_gradient.hpp"

namespace niedoida {
    // the excited state followed, at one geometry
    struct FollowedState {
        td::RestrictedTD::Multiplicity multiplicity;
        // the excitation energy, and what its gradient needs
        double energy;
        td::ExcitationEnergyTerms terms;
        // Matrices in the AO basis with the symmetry of the state, see
        // core::GradientSymmetry: the densities of the orbitals of its
        // doubly excited configurations, and transition densities, each group
        // those of one state.
        std::vector<Eigen::MatrixXd> densities;
        std::vector<std::vector<Eigen::MatrixXd>> transition_densities;
    };

    /**
     * Follows one excited state of a closed-shell molecule, and the doubly
     * excited configurations it is dressed with, from one geometry to the
     * next.
     *
     * At the first geometry the state is state_of_interest, or, with
     * dress_method iterative, the one on which the iterations converge, with
     * its configuration. At the next ones it is the state with the largest
     * overlap with the last one, and the configurations are those of the
     * orbitals with the largest overlaps with their last orbitals, whatever
     * their numbers.
     *
     * The energy and the amplitudes are always those of dress_method linear,
     * of which the state of the iterations is one: the threshold of the
     * iterations is too large for the gradient.
     */
    class ExcitedStateFollower {
    public:
        typedef ClosedShellTD::Configuration Configuration;

        explicit ExcitedStateFollower(const InputData::TDParams& params);

        const InputData::TDParams& params() const { return m_params; }

        // the frame of the coordinates has been rotated: the AO coefficients
        // C became D C, see core::ao_rotation
        void rotate(const Eigen::MatrixXd& D);

        // the state at the next geometry; overlap: that of the AOs
        FollowedState next(const ClosedShellTD& td,
                           const Eigen::MatrixXd& overlap);

        // the configurations at the last geometry; none without dressing
        const std::vector<Configuration>& configurations() const
        {
            return m_configurations;
        }

        // the number of the state at the last geometry, counted from 0; with
        // dress_method iterative it can be no_states
        unsigned state() const { return m_state; }

    private:
        bool is_first() const { return m_mo_coeffs.size() == 0; }

        // whether the state is dressed, and with the method iterative
        bool dressed() const;
        bool iterative() const;

        // the orbitals of the configurations among those of the next
        // geometry; signs: of the overlap of each one with the last one
        void follow_configurations(const ClosedShellTD& td,
                                   const Eigen::MatrixXd& mo_overlap,
                                   std::vector<double>& signs);

        const InputData::TDParams m_params;
        td::RestrictedTD::Multiplicity m_multiplicity;

        // the last geometry: the MOs, the X amplitudes of the state in the
        // AO basis (occupied x virtual), and those of the singlets of the
        // configurations
        Eigen::MatrixXd m_mo_coeffs;
        Eigen::MatrixXd m_x_ao;
        Eigen::VectorXd m_double_amplitudes;
        std::vector<Configuration> m_configurations;
        unsigned m_state = 0;
    };
}

#endif
