/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/dressed_cis.hpp"

namespace niedoida {
    namespace td {
        RDressedCIS::RDressedCIS(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd mo_coeffs,
            const Eigen::VectorXd eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_iterations,
            double diagonalization_threshold,
            double integral_threshold,
            const Dress& dress,
            Eigen::MatrixXd v_0) :
            TDKS_DressedTDA(system,
                            mo_coeffs,
                            eps,
                            ie_factory,
                            no_frozen,
                            no_deleted,
                            no_states,
                            no_iterations,
                            diagonalization_threshold,
                            integral_threshold,
                            nullptr,
                            dress,
                            v_0,
                            1.0)
        {
        }
    }
}
