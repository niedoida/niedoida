/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_DRESSED_CIS_HPP
#define NIEDOIDA_TD_KIT_DRESSED_CIS_HPP

#include "td_kit/tdks_dressed_tda.hpp"

namespace niedoida {
    namespace td {
        /**
         * One iteration of dressed CIS: TDKS_DressedTDA with the exact
         * exchange and without an XC kernel.
         */
        class RDressedCIS: public TDKS_DressedTDA {
        public:
            RDressedCIS(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd C,
                const Eigen::VectorXd eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_iterations,
                double diagonalization_threshold,
                double integral_threshold,
                const Dress& dress,
                Eigen::MatrixXd v_0);
        };
    }
}

#endif
