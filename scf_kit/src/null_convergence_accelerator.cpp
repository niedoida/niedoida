/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/convergence_accelerators.hpp"

namespace niedoida {
    namespace scf {
        std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
        NullConvergenceAccelerator::apply(const Eigen::MatrixXd&,
                                          const Eigen::MatrixXd& h,
                                          const Eigen::MatrixXd& g_alpha,
                                          const Eigen::MatrixXd&,
                                          const Eigen::MatrixXd& g_beta,
                                          const Eigen::MatrixXd&,
                                          double)
        {
            return std::make_pair(h + g_alpha, h + g_beta);
        }
    }
}
