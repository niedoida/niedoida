/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/orthonormal_basis.hpp"

#include "core_kit/symmetry_data.hpp"
#include "misc_kit/linear_algebra.hpp"

#include <cmath>

namespace la = niedoida::la;

namespace niedoida {
    namespace core {
        OrthonormalBasis orthonormal_basis(const Eigen::MatrixXd& S,
                                           double threshold,
                                           const SymmetryData* symmetry)
        {
            OrthonormalBasis basis;

            if (!symmetry) {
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
                basis.vectors = beta;
                return basis;
            }

            std::vector<Eigen::MatrixXd> blocks;
            std::size_t no_columns = 0;
            for (std::size_t g = 0; g < symmetry->no_irreps(); ++g) {
                const Eigen::SparseMatrix<double>& U = symmetry->so_basis(g);
                Eigen::MatrixXd B(S.rows(), 0);
                if (U.cols() != 0) {
                    const Eigen::MatrixXd SU = S * U;
                    const Eigen::MatrixXd S_g = U.transpose() * SU;
                    Eigen::VectorXd lambda;
                    Eigen::MatrixXd beta;
                    la::eig_sym(lambda, beta, S_g);
                    Eigen::Index m = 0;
                    while (m < lambda.size() && lambda(m) < threshold)
                        m++;
                    Eigen::MatrixXd X = beta.rightCols(lambda.size() - m);
                    for (Eigen::Index i = 0; i < X.cols(); ++i)
                        X.col(i) /= std::sqrt(lambda(m + i));
                    B = U * X;
                }
                no_columns += B.cols();
                basis.block_sizes.push_back(B.cols());
                basis.block_labels.push_back(symmetry->irrep_label(g));
                blocks.push_back(std::move(B));
            }

            basis.vectors.resize(S.rows(), no_columns);
            std::size_t c = 0;
            for (const Eigen::MatrixXd& B : blocks) {
                basis.vectors.middleCols(c, B.cols()) = B;
                c += B.cols();
            }
            return basis;
        }
    }
}
