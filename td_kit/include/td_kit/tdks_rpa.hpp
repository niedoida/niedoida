/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TDKS_RPA_HPP
#define NIEDOIDA_TD_KIT_TDKS_RPA_HPP

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/system.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/xc_kernel_generator.hpp"

#include <memory>

namespace niedoida {
    namespace td {
        /**
         * Full linear response (Casida's equations, the random phase
         * approximation) for a closed-shell restricted reference: TDDFT
         * with an XC kernel and a fraction c_x of exact exchange, TDHF
         * (RTDHF) without a kernel and with c_x = 1.
         *
         * coefficients() are the X amplitudes and y_coefficients() the Y
         * amplitudes, normalized to X^T X - Y^T Y = 1; the transition
         * dipoles of singlet states are sqrt(2) sum_ia (X + Y)_ia <i|r|a>.
         */
        class TDKS_RPA: public RestrictedTD {
        public:
            TDKS_RPA(
                Multiplicity multiplicity,
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd C,
                const Eigen::VectorXd eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_roots,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                std::shared_ptr<XCMultiKernelGenerator> generator,
                // the operator of the exact exchange, or its fraction
                const core::TwoElectronOperator& hf_exchange);

            Eigen::MatrixXd y_coefficients(bool all = false) const;

        protected:
            /**
             * @param border doubly excited configurations which border
             *        A + B and A - B, see TDKS_LinearDressedRPA; null for
             *        none
             * @param v_0 starting vectors of single excitations; if it is
             *        empty, the no_roots lowest single excitations
             */
            TDKS_RPA(
                Multiplicity multiplicity,
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& C,
                const Eigen::VectorXd& eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_roots,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                std::shared_ptr<XCMultiKernelGenerator> generator,
                const core::TwoElectronOperator& hf_exchange,
                const DoublesBorder* border,
                const Eigen::MatrixXd& v_0);

            // the amplitudes of the configurations of the border, X and Y
            Eigen::MatrixXd m_double_x_coefficients;
            Eigen::MatrixXd m_double_y_coefficients;

        private:
            Eigen::MatrixXd m_y_coefficients;
        };

        /**
         * Time-dependent Hartree-Fock (RPA) for a closed-shell RHF
         * reference.
         */
        class RTDHF: public TDKS_RPA {
        public:
            RTDHF(
                Multiplicity multiplicity,
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd C,
                const Eigen::VectorXd eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_roots,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold);
        };

        inline Eigen::MatrixXd TDKS_RPA::y_coefficients(bool all) const
        {
            if (all)
                return m_y_coefficients;

            return m_y_coefficients.leftCols(m_no_states_converged);
        }
    }
}

#endif
