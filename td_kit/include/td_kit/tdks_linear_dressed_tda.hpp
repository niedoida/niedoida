/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TDKS_LINEAR_DRESSED_TDA_HPP
#define NIEDOIDA_TD_KIT_TDKS_LINEAR_DRESSED_TDA_HPP

#include <memory>

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/system.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/xc_kernel_generator.hpp"

namespace niedoida {
    namespace td {
        /**
         * Dressed TDA, or dressed CIS without an XC kernel, as a linear
         * problem: the singlet states of the A matrix bordered with doubly
         * excited configurations, see DoublesBorder. (Taylor and Maitra,
         * arXiv:2611.33377, derive it from the frequency-dependent
         * matrix, which TDKS_DressedTDA iterates.)
         *
         * A single diagonalization gives all the states, each consistent
         * with its own frequency, and one state more for each configuration.
         *
         * The coefficients are the amplitudes of the single excitations;
         * their squares add up to the weight of the single excitations in
         * the state. The doubly excited configurations have no transition
         * dipoles with the ground state.
         */
        class TDKS_LinearDressedTDA : public RestrictedTD {
        public:
            /**
             * @param generator null for CIS
             * @param v_0 orthonormal starting vectors of single excitations,
             *        at least no_states, e.g. the undressed states; if it is
             *        empty, the no_roots lowest single excitations
             */
            TDKS_LinearDressedTDA(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& mo_coeffs,
                const Eigen::VectorXd& eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    ie_factory,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_roots,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                std::shared_ptr<XCMultiKernelGenerator> generator,
                const DoublesBorder& border,
                const Eigen::MatrixXd& v_0,
                const core::TwoElectronOperator& hf_exchange);

            const std::vector<DoubleExcitation>& doubles() const
            {
                return m_doubles;
            }

            // the amplitudes of the doubly excited configurations (rows) in
            // the converged states (columns)
            Eigen::MatrixXd double_amplitudes() const
            {
                return m_double_amplitudes.leftCols(m_no_states_converged);
            }

        private:
            std::vector<DoubleExcitation> m_doubles;
            Eigen::MatrixXd m_double_amplitudes;
        };
    }
}

#endif
