/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_PROPERTY_KIT_NALEWAJSKI_ANALYSIS_HPP
#define NIEDOIDA_PROPERTY_KIT_NALEWAJSKI_ANALYSIS_HPP

#include "bond_order_analysis.hpp"

#include <vector>

#include <Eigen/Dense>

namespace niedoida {
    namespace property {
        /**
         * @ingroup core_kit
         *
         * @brief Nalewajski-Mrozek bond order analysis implementation
         *
         * The one-centre (ionic and covalent) contributions are taken
         * relative to the free atoms, averaged over the occupations of their
         * degenerate valence orbitals and over all orientations of these
         * orbitals within the degenerate subspace, so that they do not
         * depend on the arbitrary orientation in which the atomic SCF
         * returns them.
         */
        class NalewajskiAnalysis: public BondOrderAnalysis {
        public:
            NalewajskiAnalysis(
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta ,
                const Eigen::MatrixXd& S,
                const std::vector<std::size_t>& first_orbital_in_fragment,
                const std::vector<std::size_t>& no_orbitals_in_fragment,
                const std::vector<std::size_t>& no_core_states_in_fragment,
                const std::vector<std::size_t>& no_deg_states_in_fragment,
                const std::vector<std::size_t>& no_deg_electrons_in_fragment,
                const Eigen::MatrixXd& fo_coefficients);

            const Eigen::MatrixXd& bond_orders() const {
                return m_bond_orders;
            }

            const Eigen::VectorXd& atomic_covalent_contributions() const {
                return v_c_a;
            }

            const Eigen::VectorXd& atomic_ionic_contributions() const {
                return v_i_a;
            }

            const Eigen::MatrixXd& interatomic_contributions() const {
                return v_ab;
            }

        private:
            Eigen::MatrixXd m_bond_orders;
            Eigen::VectorXd v_c_a;
            Eigen::VectorXd v_i_a;
            Eigen::MatrixXd v_ab;
        }; // class NalewajskiAnalysis
    }
}

#endif
