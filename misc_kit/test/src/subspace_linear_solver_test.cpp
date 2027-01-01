/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// misc::SubspaceLinearSolver: the solutions of dense problems

#include <boost/test/unit_test.hpp>

#include <Eigen/Core>
#include <Eigen/LU>

#include "misc_kit/subspace_linear_solver.hpp"

using niedoida::misc::SubspaceLinearSolver;

namespace {
    // a symmetric matrix with a dominant diagonal, like an orbital Hessian
    Eigen::MatrixXd test_matrix(Eigen::Index n, double coupling)
    {
        std::srand(1);
        const Eigen::MatrixXd R = Eigen::MatrixXd::Random(n, n);
        Eigen::MatrixXd A = coupling * (R + R.transpose());
        for (Eigen::Index i = 0; i < n; ++i)
            A(i, i) += 0.5 + 0.1 * double(i);
        return A;
    }

    // the number of products it took
    Eigen::Index solve(const Eigen::MatrixXd& A, SubspaceLinearSolver& solver)
    {
        Eigen::Index no_products = 0;
        while (solver.trial_vectors().cols() > 0) {
            no_products += solver.trial_vectors().cols();
            BOOST_REQUIRE(no_products <= A.cols());
            solver.add_products(A * solver.trial_vectors());
        }
        return no_products;
    }
}

BOOST_AUTO_TEST_SUITE(misc_kit_subspace_linear_solver_test_suite)

BOOST_AUTO_TEST_CASE(solutions)
{
    const Eigen::Index n = 200, k = 12;
    const Eigen::MatrixXd A = test_matrix(n, 0.02);
    const Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, k);
    const Eigen::MatrixXd X = A.partialPivLu().solve(B);

    SubspaceLinearSolver solver(A.diagonal(), B, 1e-6);
    const Eigen::Index together = solve(A, solver);

    BOOST_TEST(solver.converged());
    BOOST_TEST(solver.error() <= 1e-6);
    BOOST_TEST((solver.solution() - X).norm() < 1e-5 * X.norm());

    // that of B^T X is quadratic in the error of X
    BOOST_TEST((B.transpose() * (solver.solution() - X)).norm() <
               1e-10 * (B.transpose() * X).norm());

    // the columns help each other
    Eigen::Index one_by_one = 0;
    for (Eigen::Index i = 0; i < k; ++i) {
        SubspaceLinearSolver one(A.diagonal(), B.col(i), 1e-6);
        one_by_one += solve(A, one);
        BOOST_TEST(one.converged());
    }
    BOOST_TEST(together < one_by_one);
}

BOOST_AUTO_TEST_CASE(dependent_and_zero_columns)
{
    const Eigen::Index n = 60;
    const Eigen::MatrixXd A = test_matrix(n, 0.02);
    Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, 5);
    B.col(1).setZero();
    B.col(3) = 2 * B.col(0) - 1e-3 * B.col(2);
    B.col(4) *= 1e-9;

    SubspaceLinearSolver solver(A.diagonal(), B, 1e-7);
    BOOST_TEST(solver.trial_vectors().cols() == 3);
    solve(A, solver);

    BOOST_TEST(solver.converged());
    const Eigen::MatrixXd X = A.partialPivLu().solve(B);
    for (Eigen::Index i = 0; i < B.cols(); ++i)
        BOOST_TEST((solver.solution().col(i) - X.col(i)).norm() <=
                   1e-6 * X.col(i).norm());

    SubspaceLinearSolver zero(A.diagonal(), Eigen::MatrixXd::Zero(n, 2), 1e-7);
    BOOST_TEST(zero.trial_vectors().cols() == 0);
    BOOST_TEST(zero.converged());
    BOOST_TEST(zero.solution().norm() == 0);
    BOOST_TEST(zero.solution().cols() == 2);
}

// not positive definite: the Hessian of an unstable SCF solution
BOOST_AUTO_TEST_CASE(indefinite_matrix)
{
    const Eigen::Index n = 60;
    Eigen::MatrixXd A = test_matrix(n, 0.02);
    A(0, 0) = -0.3;
    const Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, 3);
    const Eigen::MatrixXd X = A.partialPivLu().solve(B);

    SubspaceLinearSolver solver(A.diagonal(), B, 1e-7);
    solve(A, solver);

    BOOST_TEST(solver.converged());
    BOOST_TEST((solver.solution() - X).norm() < 1e-6 * X.norm());
}

// products that are not quite symmetric: integrals below a threshold are left
// out
BOOST_AUTO_TEST_CASE(asymmetric_products)
{
    const Eigen::Index n = 60;
    const Eigen::MatrixXd A =
        test_matrix(n, 0.02) + 1e-3 * Eigen::MatrixXd::Random(n, n);
    const Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, 9);
    const Eigen::MatrixXd X = A.partialPivLu().solve(B);

    SubspaceLinearSolver solver(A.diagonal(), B, 1e-9);
    solve(A, solver);

    BOOST_TEST(solver.converged());
    BOOST_TEST((solver.solution() - X).norm() < 1e-8 * X.norm());
}

// a diagonal that is far from that of the matrix, and the whole space
BOOST_AUTO_TEST_CASE(bad_diagonal)
{
    const Eigen::Index n = 30;
    const Eigen::MatrixXd A = test_matrix(n, 0.1);
    const Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, 4);
    const Eigen::MatrixXd X = A.partialPivLu().solve(B);

    SubspaceLinearSolver solver(Eigen::VectorXd::Zero(n), B, 1e-9);
    solve(A, solver);

    BOOST_TEST(solver.converged());
    BOOST_TEST((solver.solution() - X).norm() < 1e-7 * X.norm());
}

BOOST_AUTO_TEST_SUITE_END()
