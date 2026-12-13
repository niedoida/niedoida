/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include <cmath>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    Eigen::MatrixXd orthonormalize_basis(const Eigen::MatrixXd& S, double threshold)
    {
        const std::size_t n = S.rows();
        Eigen::VectorXd lambda;
        Eigen::MatrixXd beta;
        la::eig_sym(lambda, beta, S);

        std::size_t m = 0;
        while (lambda(m) < threshold && m < n - 1)
            m++;

        beta = beta.middleCols(m, (n - 1) - m + 1).eval();

        for (std::size_t i = 0; i < n - m; ++i)
            beta.col(i) /= std::sqrt(lambda(i + m));

        return beta;
    }
}
