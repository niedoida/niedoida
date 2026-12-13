/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/diagonalize_fock_matrix.hpp"

#include <cassert>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace scf {
        void LinIndDiagonalizeFockMatrix::
        operator()(const Eigen::MatrixXd& F, Eigen::MatrixXd& C, Eigen::VectorXd& epsilons) const
        {
            assert(F.cols() == F.rows());

            Eigen::MatrixXd beta;
            la::eig_sym(epsilons, beta, _B.transpose() * F * _B);
            C = _B * beta;
        }

        StdDiagonalizeFockMatrix::StdDiagonalizeFockMatrix(const Eigen::MatrixXd& S)
        {
            Eigen::VectorXd lambda;
            Eigen::MatrixXd beta;

            la::eig_sym(lambda, beta, S);

            for (double& l : lambda)
                l = 1 / std::sqrt(l);

            _S_12 = beta * lambda.asDiagonal() * beta.transpose();
        }

        void StdDiagonalizeFockMatrix::
        operator()(const Eigen::MatrixXd& F, Eigen::MatrixXd& C, Eigen::VectorXd& epsilons) const
        {
            assert(F.cols() == F.rows());
            assert(_S_12.rows() == F.rows());
            assert(_S_12.cols() == F.rows());

            const Eigen::MatrixXd F_ = _S_12 * F * _S_12;

            Eigen::MatrixXd beta;
            la::eig_sym(epsilons, beta, F_);

            C = _S_12 * beta;
        }
    }
}
