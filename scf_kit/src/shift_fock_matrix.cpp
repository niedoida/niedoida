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
            assert(F.cols() == F.rows());
            assert(S.rows() == F.rows());
            assert(S.cols() == F.rows());
            // there are fewer orbitals than basis functions when these are
            // linearly dependent
            assert(C.rows() == F.rows());
            assert(C.cols() >= Eigen::Index(no_electrons));

            const Eigen::MatrixXd A = S * C.rightCols(C.cols() - no_electrons);

            F += shift * A * A.transpose();
        }
    }
}
