/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/tdks_linear_dressed_rpa.hpp"

namespace niedoida {
    namespace td {
        TDKS_LinearDressedRPA::TDKS_LinearDressedRPA(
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
            const core::TwoElectronOperator& hf_exchange) :
            TDKS_RPA(SINGLET,
                     system,
                     mo_coeffs,
                     eps,
                     ie_factory,
                     no_frozen,
                     no_deleted,
                     no_states,
                     no_roots,
                     no_iterations,
                     diagonalization_threshold,
                     integral_threshold,
                     generator,
                     hf_exchange,
                     &border,
                     v_0),
            LinearDressing(border.doubles())
        {
            set_double_amplitudes(
                m_double_x_coefficients.leftCols(m_no_states_converged),
                m_double_y_coefficients.leftCols(m_no_states_converged));
        }
    }
}
