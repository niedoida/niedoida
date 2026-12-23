/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/diagonalize_fock_matrix.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace scf {
        LinIndDiagonalizeFockMatrix::LinIndDiagonalizeFockMatrix(
            const Eigen::MatrixXd& B, const std::vector<std::size_t>& blocks) :
            _B(B)
        {
            if (blocks.size() > 1) {
                const std::size_t n =
                    std::accumulate(blocks.begin(), blocks.end(), std::size_t(0));
                if (n != std::size_t(B.cols()))
                    throw std::invalid_argument(
                        "LinIndDiagonalizeFockMatrix: the blocks do not add up "
                        "to the columns of the basis");
                _blocks = blocks;
            }
        }

        void LinIndDiagonalizeFockMatrix::
        operator()(const Eigen::MatrixXd& F, Eigen::MatrixXd& C, Eigen::VectorXd& epsilons) const
        {
            assert(F.cols() == F.rows());

            if (_blocks.empty()) {
                Eigen::MatrixXd beta;
                la::eig_sym(epsilons, beta, _B.transpose() * F * _B);
                C = _B * beta;
                _mo_blocks.assign(C.cols(), 0);
                return;
            }

            const std::size_t n = _B.cols();
            Eigen::VectorXd e(n);
            Eigen::MatrixXd D(_B.rows(), n);
            std::vector<std::size_t> block_of(n);
            std::size_t o = 0;
            for (std::size_t b = 0; b < _blocks.size(); ++b) {
                const std::size_t m = _blocks[b];
                if (m == 0)
                    continue;
                const auto B_b = _B.middleCols(o, m);
                Eigen::VectorXd e_b;
                Eigen::MatrixXd beta;
                la::eig_sym(e_b, beta, B_b.transpose() * F * B_b);
                e.segment(o, m) = e_b;
                D.middleCols(o, m) = B_b * beta;
                std::fill(block_of.begin() + o, block_of.begin() + o + m, b);
                o += m;
            }

            std::vector<std::size_t> order(n);
            std::iota(order.begin(), order.end(), std::size_t(0));
            std::stable_sort(order.begin(), order.end(),
                             [&e](std::size_t i, std::size_t j) { return e(i) < e(j); });

            epsilons.resize(n);
            C.resize(_B.rows(), n);
            _mo_blocks.resize(n);
            for (std::size_t k = 0; k < n; ++k) {
                epsilons(k) = e(order[k]);
                C.col(k) = D.col(order[k]);
                _mo_blocks[k] = block_of[order[k]];
            }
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
