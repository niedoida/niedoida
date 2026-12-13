/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/scf_utils.hpp"

namespace niedoida {
    namespace scf {
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, unsigned no_occ)
        {
            const unsigned n = C.rows();
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(n);

            std::fill_n(occ.begin(), no_occ, 1.0);

            return density_matrix(C, occ);
        }

        Eigen::MatrixXd hole_density_matrix(const Eigen::MatrixXd& C, unsigned no_occ)
        {
            const unsigned n = C.rows();
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(n);

            std::fill_n(occ.begin() + no_occ, n - no_occ, 1.0);

            return density_matrix(C, occ);
        }

        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, const Eigen::VectorXd& occ)
        {
            const unsigned n = C.rows();

            Eigen::MatrixXd D = C;

            for (unsigned i = 0; i < n; ++i)
                for (unsigned j = 0; j < C.cols(); ++j)
                    D(i, j) *= occ(j);

            return D * C.transpose();
        }
    }
}
