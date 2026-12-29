/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_SUBSPACE_LINEAR_SOLVER_HPP
#define NIEDOIDA_MISC_KIT_SUBSPACE_LINEAR_SOLVER_HPP

#include <Eigen/Core>

namespace niedoida {
    namespace misc {
        /**
         * @brief Solves the linear equations A X = B with a symmetric matrix
         * A, given only by its products with vectors, for all the columns of
         * B at a time.
         *
         * The solutions are sought in a common subspace. Each iteration adds
         * to it the residuals of the columns that are not converged, divided
         * by the diagonal, and makes the residuals orthogonal to it. For a
         * positive definite A these are the best solutions in the subspace,
         * and the error of B^T X is quadratic in that of X. The products may
         * be symmetric only approximately, as those with integrals below a
         * threshold left out.
         *
         * The caller computes the products, so that several solvers can
         * share a calculation of them:
         *
         *     while (solver.trial_vectors().cols() > 0)
         *         solver.add_products(A * solver.trial_vectors());
         */
        class SubspaceLinearSolver {
        public:
            /// diagonal is that of A, or something like it. A column is
            /// converged once its residual divided by the diagonal is below
            /// tolerance times the column divided by the diagonal.
            SubspaceLinearSolver(const Eigen::VectorXd& diagonal,
                                 const Eigen::MatrixXd& B,
                                 double tolerance);

            /// orthonormal vectors that A has to be multiplied by; none once
            /// all the columns are converged, or nothing can be added to the
            /// subspace
            const Eigen::MatrixXd& trial_vectors() const { return m_trial; }

            /// the products of A with the trial vectors
            void add_products(const Eigen::MatrixXd& products);

            bool converged() const { return m_converged; }

            /// the largest relative residual of a column
            double error() const { return m_error; }

            Eigen::MatrixXd solution() const { return m_V * m_c; }

        private:
            // makes trial vectors of the columns of R that are not converged
            void expand(const Eigen::MatrixXd& R);

            Eigen::VectorXd m_scale; // the inverse of the diagonal
            Eigen::MatrixXd m_B;
            Eigen::VectorXd m_norms; // of the scaled columns of B
            double m_tolerance;

            Eigen::MatrixXd m_V;  // an orthonormal basis of the subspace
            Eigen::MatrixXd m_AV; // A V
            Eigen::MatrixXd m_G;  // V^T A V
            Eigen::MatrixXd m_c;  // the solutions in the basis V
            Eigen::MatrixXd m_trial;
            double m_error;
            bool m_converged;
        };
    }
}

#endif
