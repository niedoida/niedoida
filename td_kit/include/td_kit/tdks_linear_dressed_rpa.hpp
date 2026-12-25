/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TDKS_LINEAR_DRESSED_RPA_HPP
#define NIEDOIDA_TD_KIT_TDKS_LINEAR_DRESSED_RPA_HPP

#include <memory>

#include "td_kit/double_excitations.hpp"
#include "td_kit/tdks_rpa.hpp"

namespace niedoida {
    namespace td {
        /**
         * The singlet states of full linear response, TDDFT or TDHF without
         * an XC kernel, with doubly excited configurations in the A matrix,
         * as in second RPA:
         *
         *     A -> ( A    H )    B -> ( B  0 )
         *          ( H^T  E ),        ( 0  0 ),
         *
         * so that DoublesBorder borders both A + B and A - B. (Taylor and
         * Maitra, arXiv:2611.33377, border A + B only.) B = 0 gives
         * TDKS_LinearDressedTDA. The configurations add nothing to the sum
         * of the oscillator strengths, unless there is subtraction, which
         * changes A - B.
         *
         * The energies are real if both bordered matrices are positive
         * definite. For a stable reference that needs
         * h^T (A +- B)^-1 h < E, for one configuration, or subtraction.
         *
         * The amplitudes are normalized to X^T X - Y^T Y = 1, with those of
         * the configurations included in the products.
         */
        class TDKS_LinearDressedRPA : public TDKS_RPA, public LinearDressing {
        public:
            /**
             * @param generator null for TDHF
             * @param v_0 starting vectors of single excitations, at least
             *        no_roots independent ones, e.g. X + Y and X - Y of the
             *        undressed states; if it is empty, the no_roots lowest
             *        single excitations
             */
            TDKS_LinearDressedRPA(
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
        };
    }
}

#endif
