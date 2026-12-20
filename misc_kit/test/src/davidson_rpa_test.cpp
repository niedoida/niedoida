/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "misc_kit/blackbox.hpp"

#include <Eigen/Eigenvalues>

#include <cstdlib>

using namespace niedoida;

namespace {
    // diagonally dominant test matrices: d is a model of orbital energy
    // differences, the couplings are small symmetric random matrices
    struct Problem {
        Problem(Eigen::Index n, double coupling_a, double coupling_b)
        {
            std::srand(20261217);

            d.resize(n);
            for (Eigen::Index i = 0; i < n; ++i)
                d(i) = 0.3 + 0.05 * i;

            Eigen::MatrixXd R1 = Eigen::MatrixXd::Random(n, n);
            Eigen::MatrixXd R2 = Eigen::MatrixXd::Random(n, n);
            A = Eigen::MatrixXd(d.asDiagonal()) +
                coupling_a * (R1 + R1.transpose()) / 2;
            B = coupling_b * (R2 + R2.transpose()) / 2;
        }

        std::function<void(const Eigen::MatrixXd&, Eigen::MatrixXd&,
                           Eigen::MatrixXd&)> products() const
        {
            return [this](const Eigen::MatrixXd& V,
                          Eigen::MatrixXd& apb,
                          Eigen::MatrixXd& amb) {
                apb = (A + B) * V;
                amb = (A - B) * V;
            };
        }

        // the lowest unit vectors of d
        Eigen::MatrixXd start(Eigen::Index k) const
        {
            return Eigen::MatrixXd::Identity(d.size(), k);
        }

        // omega from the dense problem (A-B)^1/2 (A+B) (A-B)^1/2
        Eigen::VectorXd dense_omega() const
        {
            const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es_m(A - B);
            const Eigen::MatrixXd S = es_m.operatorSqrt();
            const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(
                S * (A + B) * S);
            return es.eigenvalues().cwiseSqrt();
        }

        Eigen::VectorXd d;
        Eigen::MatrixXd A;
        Eigen::MatrixXd B;
    };
}

BOOST_AUTO_TEST_SUITE(misc_kit_davidson_rpa_test_suite)

BOOST_AUTO_TEST_CASE(davidson_rpa_matches_dense_solution)
{
    const Problem p(60, 0.01, 0.01);
    const unsigned k_min = 5;
    const unsigned k_max = 8;

    Eigen::VectorXd omega;
    Eigen::MatrixXd X, Y;
    const unsigned no_converged =
        misc::davidson_rpa(p.products(), p.d, p.start(k_max), k_min, k_max,
                           omega, X, Y, 100, 1e-9);

    BOOST_CHECK_EQUAL(no_converged, k_min);

    const Eigen::VectorXd reference = p.dense_omega();
    for (unsigned j = 0; j < k_min; ++j) {
        BOOST_CHECK_SMALL(omega(j) - reference(j), 1e-10);

        // A X + B Y = w X, B X + A Y = -w Y
        const Eigen::VectorXd r1 =
            p.A * X.col(j) + p.B * Y.col(j) - omega(j) * X.col(j);
        const Eigen::VectorXd r2 =
            p.B * X.col(j) + p.A * Y.col(j) + omega(j) * Y.col(j);
        BOOST_CHECK_SMALL(r1.norm(), 1e-8);
        BOOST_CHECK_SMALL(r2.norm(), 1e-8);

        // (X + Y)^T (X - Y) = X^T X - Y^T Y = 1
        BOOST_CHECK_SMALL(X.col(j).squaredNorm() - Y.col(j).squaredNorm() - 1,
                          1e-10);
        BOOST_CHECK(Y.col(j).norm() > 0);
    }
}

BOOST_AUTO_TEST_CASE(davidson_rpa_small_subspace_collapses)
{
    // a larger problem with k_max = 2, so that the subspace (at most 12
    // vectors) is collapsed several times before convergence
    const Problem p(200, 0.02, 0.02);

    Eigen::VectorXd omega;
    Eigen::MatrixXd X, Y;
    const unsigned no_converged = misc::davidson_rpa(
        p.products(), p.d, p.start(2), 2, 2, omega, X, Y, 200, 1e-9);

    BOOST_CHECK_EQUAL(no_converged, 2u);

    const Eigen::VectorXd reference = p.dense_omega();
    BOOST_CHECK_SMALL(omega(0) - reference(0), 1e-10);
    BOOST_CHECK_SMALL(omega(1) - reference(1), 1e-10);
}

BOOST_AUTO_TEST_CASE(davidson_rpa_without_b_is_tda)
{
    const Problem p(40, 0.01, 0.0);

    Eigen::VectorXd omega;
    Eigen::MatrixXd X, Y;
    misc::davidson_rpa(
        p.products(), p.d, p.start(6), 4, 6, omega, X, Y, 100, 1e-9);

    const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(p.A);
    for (unsigned j = 0; j < 4; ++j) {
        BOOST_CHECK_SMALL(omega(j) - es.eigenvalues()(j), 1e-10);
        BOOST_CHECK_SMALL(Y.col(j).norm(), 1e-9);
        BOOST_CHECK_SMALL(X.col(j).norm() - 1, 1e-9);
    }
}

BOOST_AUTO_TEST_CASE(davidson_rpa_reports_instabilities)
{
    Problem p(30, 0.0, 0.0);
    Eigen::VectorXd omega;
    Eigen::MatrixXd X, Y;

    // A + B = -0.5 d is not positive definite
    p.B = -1.5 * Eigen::MatrixXd(p.d.asDiagonal());
    try {
        misc::davidson_rpa(
            p.products(), p.d, p.start(3), 3, 3, omega, X, Y, 20, 1e-8);
        BOOST_ERROR("no instability reported for A + B");
    } catch (const misc::RPAInstability& e) {
        BOOST_CHECK(e.a_plus_b());
    }

    // A - B = -0.5 d is not positive definite
    p.B = 1.5 * Eigen::MatrixXd(p.d.asDiagonal());
    try {
        misc::davidson_rpa(
            p.products(), p.d, p.start(3), 3, 3, omega, X, Y, 20, 1e-8);
        BOOST_ERROR("no instability reported for A - B");
    } catch (const misc::RPAInstability& e) {
        BOOST_CHECK(!e.a_plus_b());
    }
}

BOOST_AUTO_TEST_SUITE_END()
