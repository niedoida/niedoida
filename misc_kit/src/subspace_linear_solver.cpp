/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/subspace_linear_solver.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

#include <Eigen/LU>
#include <Eigen/QR>

namespace {
    // the diagonal elements the residuals are divided by are not smaller
    constexpr double min_diagonal = 1e-2;

    // A new direction is left out if it is this close to the others: what it
    // would add comes back in the next residuals.
    constexpr double min_independent_part = 1e-3;
}

namespace niedoida {
    namespace misc {
        SubspaceLinearSolver::SubspaceLinearSolver(
            const Eigen::VectorXd& diagonal,
            const Eigen::MatrixXd& B,
            double tolerance) :
            m_scale(diagonal.cwiseAbs().cwiseMax(min_diagonal).cwiseInverse()),
            m_B(B),
            m_norms((m_scale.asDiagonal() * B).colwise().norm()),
            m_tolerance(tolerance),
            m_V(B.rows(), 0),
            m_AV(B.rows(), 0),
            m_G(0, 0),
            m_c(Eigen::MatrixXd::Zero(0, B.cols()))
        {
            expand(B);
        }

        void SubspaceLinearSolver::add_products(const Eigen::MatrixXd& products)
        {
            assert(products.rows() == m_V.rows() &&
                   products.cols() == m_trial.cols());

            const Eigen::Index n = m_V.cols(), m = n + m_trial.cols();

            m_V.conservativeResize(Eigen::NoChange, m);
            m_V.rightCols(m - n) = m_trial;
            m_AV.conservativeResize(Eigen::NoChange, m);
            m_AV.rightCols(m - n) = products;

            // Both triangles are computed: the products of a symmetric A may
            // be symmetric only to the accuracy of the integrals, and the
            // residuals have to be orthogonal to V all the same.
            m_G.conservativeResize(m, m);
            m_G.rightCols(m - n).noalias() = m_V.transpose() * products;
            m_G.bottomLeftCorner(m - n, n).noalias() =
                m_trial.transpose() * m_AV.leftCols(n);

            // not Cholesky: A need not be positive definite either
            m_c = m_G.partialPivLu().solve(m_V.transpose() * m_B);

            expand(m_B - m_AV * m_c);
        }

        void SubspaceLinearSolver::expand(const Eigen::MatrixXd& R)
        {
            m_trial = m_scale.asDiagonal() * R;

            m_error = 0;
            Eigen::Index n = 0;
            for (Eigen::Index k = 0; k < m_trial.cols(); ++k) {
                const double norm = m_trial.col(k).norm();
                if (norm == 0)
                    continue;
                m_error = std::max(m_error, norm / m_norms(k));
                if (!(norm <= m_tolerance * m_norms(k)))
                    m_trial.col(n++) = m_trial.col(k) / norm;
            }
            m_trial.conservativeResize(Eigen::NoChange, n);

            m_converged = n == 0;
            if (m_converged)
                return;

            const auto project = [this] {
                if (m_V.cols() > 0)
                    m_trial -= m_V * (m_V.transpose() * m_trial).eval();
            };

            project();

            Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr(m_trial);
            // relative to the largest, which is always kept
            qr.setThreshold(min_independent_part);
            const Eigen::Index rank =
                std::min(qr.rank(), m_V.rows() - m_V.cols());
            m_trial = qr.householderQ() *
                      Eigen::MatrixXd::Identity(m_trial.rows(), rank);

            // what the division by small norms has left of V
            project();
            m_trial.colwise().normalize();
        }
    }
}
