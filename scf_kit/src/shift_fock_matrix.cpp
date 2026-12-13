/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/scf_utils.hpp"

#include <cassert>

namespace niedoida {
    namespace scf {
        void shift_fock_matrix(Eigen::MatrixXd& F,
                               const Eigen::MatrixXd& S,
                               const Eigen::MatrixXd& C,
                               double shift,
                               unsigned no_electrons)
        {
            const std::size_t n = F.rows();

            assert(F.cols() == n);
            assert(S.rows() == n);
            assert(S.cols() == n);

            const Eigen::MatrixXd A = S * C;

            Eigen::MatrixXd B = shift * Eigen::MatrixXd::Identity(n, n);

            for (std::size_t i = 0; i < no_electrons; ++i)
                B(i, i) = 0;

            F += A * B * A.transpose();
        }
    }
}
