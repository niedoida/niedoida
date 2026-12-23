/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_UNRESTRICTED_TD_HPP
#define NIEDOIDA_TD_KIT_UNRESTRICTED_TD_HPP

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/system.hpp"
#include "td_kit/xc_kernel_generator.hpp"

#include <Eigen/Dense>

#include <array>
#include <memory>

namespace niedoida {
    namespace td {
        /*
         * Linear response of an unrestricted (UHF or UKS) reference:
         * UCIS or UTDA (rpa false), UTDHF or UTDDFT (rpa true).  The states
         * are not spin-adapted; all of them come from one eigenproblem.
         *
         * A response vector is (X_alpha, X_beta).  The block of spin s has
         * an entry i * no_virt(s) + a for each active occupied orbital i
         * (from no_frozen up) and active virtual orbital a (up to no_deleted
         * below the top) of that spin, counted from the first active one.
         * X is normalized as X^T X - Y^T Y = 1 (Y = 0 for TDA).
         */
        class UnrestrictedTD {
        public:
            UnrestrictedTD(
                std::shared_ptr<const core::System> system,
                const std::array<Eigen::MatrixXd, 2>& mo_coeffs,
                const std::array<Eigen::VectorXd, 2>& eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    ie_factory,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_roots,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                // null for Hartree-Fock (UCIS, UTDHF)
                std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
                // the operator of the exact exchange, or its fraction
                const core::TwoElectronOperator& hf_exchange,
                bool rpa);

            bool rpa() const { return m_rpa; }

            // the active orbitals of spin s: occupied first_occ() to
            // first_virt(s) - 1, virtual first_virt(s) on (MO indices)
            unsigned first_occ() const { return m_no_frozen; }
            unsigned first_virt(core::Spin s) const { return m_no_occ_total[s]; }
            unsigned no_occ(core::Spin s) const { return m_no_occ[s]; }
            unsigned no_virt(core::Spin s) const { return m_no_virt[s]; }

            // the dimension of the response vector
            Eigen::Index size() const;

            // converged states only
            const Eigen::VectorXd& energies() const { return m_energies; }
            const Eigen::MatrixXd& x() const { return m_x; }
            // zero columns for TDA
            const Eigen::MatrixXd& y() const { return m_y; }

            // the (no_occ(s) x no_virt(s)) block of spin s of column n of
            // t (x() or y())
            Eigen::MatrixXd block(const Eigen::MatrixXd& t,
                                  Eigen::Index n,
                                  core::Spin s) const;

            // <0|r|n> (no_states x 3), from X (TDA) or X + Y (RPA)
            const Eigen::MatrixXd& transition_dipoles() const
            {
                return m_transition_dipoles;
            }

            // <S^2> of the reference and of each state; for RPA, of the
            // configuration interaction vector X / |X|
            double ground_state_s2() const { return m_ground_state_s2; }
            const Eigen::VectorXd& s2() const { return m_s2; }

        private:
            bool m_rpa;
            unsigned m_no_frozen;
            std::array<unsigned, 2> m_no_occ_total;
            std::array<unsigned, 2> m_no_occ;
            std::array<unsigned, 2> m_no_virt;

            Eigen::VectorXd m_energies;
            Eigen::MatrixXd m_x;
            Eigen::MatrixXd m_y;
            Eigen::MatrixXd m_transition_dipoles;
            double m_ground_state_s2;
            Eigen::VectorXd m_s2;
        };
    }
}

#endif
