/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TDKS_DRESSED_TDA_HPP
#define NIEDOIDA_TD_KIT_TDKS_DRESSED_TDA_HPP

#include <memory>

#include "core_kit/system.hpp"
#include "td_kit/xc_kernel_generator.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/dress.hpp"

namespace niedoida {
    namespace td {
        /**
         * One iteration of dressed TDA: the singlet states of the A matrix
         * with the term of dress (which has to be active) added.
         *
         * The coefficients are the eigenvectors, normalized to 1. The
         * transition dipole of the dressed state is multiplied by the square
         * root of the weight of the single excitations in it, as the doubly
         * excited configuration has no transition dipole with the ground
         * state.
         */
        class TDKS_DressedTDA: public RestrictedTD {
        public:
            TDKS_DressedTDA(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd C,
                const Eigen::VectorXd eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                std::shared_ptr<XCMultiKernelGenerator> generator,
                const Dress& dress,
                Eigen::MatrixXd v_0,
                // the operator of the exact exchange, or its fraction
                const core::TwoElectronOperator& hf_exchange = 0.0);
        };
    }
}

#endif
