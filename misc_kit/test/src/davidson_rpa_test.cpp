/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "misc_kit/blackbox.hpp"

#include <Eigen/Eigenvalues>

#include <cstdlib>
#include <utility>
#include <vector>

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

namespace {
    // A problem of three blocks whose rows are interleaved. The unit vectors
    // of the lowest elements of the diagonal are all in the blocks 0 and 1.
    // The elements of the block 2 are higher by shift, but strong couplings
    // push its lowest root far below them.
    struct BlockProblem: public Problem {
        BlockProblem(double shift, double coupling, double coupling_b) :
            Problem(90, 0.01, coupling_b)
        {
            const Eigen::Index n = d.size();
            for (Eigen::Index i = 0; i < n; ++i)
                blocks.push_back(std::size_t(i % 3));
            for (Eigen::Index i = 0; i < n; ++i) {
                if (blocks[std::size_t(i)] == 2)
                    A(i, i) = d(i) = d(i) + shift;
                for (Eigen::Index j = 0; j < n; ++j)
                    if (blocks[std::size_t(i)] != blocks[std::size_t(j)])
                        A(i, j) = B(i, j) = 0;
                    else if (blocks[std::size_t(i)] == 2 && i != j)
                        A(i, j) -= coupling / (1 + 0.1 * double(std::abs(i - j)));
            }
        }

        // the k lowest unit vectors of the blocks 0 and 1
        Eigen::MatrixXd start_without_block_2(Eigen::Index k) const
        {
            Eigen::MatrixXd v = Eigen::MatrixXd::Zero(d.size(), k);
            for (Eigen::Index i = 0, j = 0; j < k; ++i)
                if (blocks[std::size_t(i)] != 2)
                    v(i, j++) = 1;
            return v;
        }

        // every column has rows of one block only, exactly
        void check_pure(const Eigen::MatrixXd& X) const
        {
            for (Eigen::Index j = 0; j < X.cols(); ++j) {
                Eigen::Index max;
                X.col(j).cwiseAbs().maxCoeff(&max);
                for (Eigen::Index i = 0; i < X.rows(); ++i)
                    if (blocks[std::size_t(i)] != blocks[std::size_t(max)])
                        BOOST_CHECK_EQUAL(X(i, j), 0);
            }
        }

        std::vector<std::size_t> blocks;
    };

    // the lowest root is in the block 2, or the fifth one
    std::vector<std::pair<BlockProblem, unsigned>> block_problems(double coupling_b)
    {
        return {{BlockProblem(0.5, 0.2, coupling_b), 0},
                {BlockProblem(1.5, 0.3, coupling_b), 4}};
    }

    // the k_min lowest roots, from a start without vectors of the block 2;
    // root is the place of the lowest one of the block 2
    void check_davidson_liu(const BlockProblem& p, unsigned root, unsigned k_min)
    {
        BOOST_TEST_CONTEXT("root " << root << ", " << k_min << " roots")
        {
            const auto ax = [&p = p](const Eigen::MatrixXd& V) {
                return Eigen::MatrixXd(p.A * V);
            };
            const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(p.A);
            const unsigned k_max = k_min + 1;
            const Eigen::MatrixXd v_0 = p.start_without_block_2(k_max);
            Eigen::VectorXd lambda;
            Eigen::MatrixXd X;

            // the root cannot be found without the blocks: the products of
            // vectors outside the block 2 stay outside of it
            misc::davidson_liu_diagonalize(
                ax, p.d, v_0, k_min, k_max, lambda, X, 200, 1e-9);
            if (root < k_min)
                BOOST_CHECK(lambda(root) > es.eigenvalues()(root) + 0.001);

            const unsigned no_converged = misc::davidson_liu_diagonalize(
                ax, p.d, v_0, k_min, k_max, lambda, X, 200, 1e-9, p.blocks);
            BOOST_CHECK_EQUAL(no_converged, k_min);
            for (unsigned j = 0; j < k_min; ++j) {
                BOOST_CHECK_SMALL(lambda(j) - es.eigenvalues()(j), 1e-10);
                BOOST_CHECK_SMALL(
                    (p.A * X.col(j) - lambda(j) * X.col(j)).norm(), 1e-8);
            }
            p.check_pure(X.leftCols(k_min));
        }
    }

    void check_davidson_rpa(const BlockProblem& p, unsigned root, unsigned k_min)
    {
        BOOST_TEST_CONTEXT("root " << root << ", " << k_min << " roots")
        {
            const Eigen::VectorXd reference = p.dense_omega();
            const unsigned k_max = k_min + 1;
            const Eigen::MatrixXd v_0 = p.start_without_block_2(k_max);
            Eigen::VectorXd omega;
            Eigen::MatrixXd X, Y;

            misc::davidson_rpa(
                p.products(), p.d, v_0, k_min, k_max, omega, X, Y, 200, 1e-9);
            if (root < k_min)
                BOOST_CHECK(omega(root) > reference(root) + 0.001);

            const unsigned no_converged =
                misc::davidson_rpa(p.products(), p.d, v_0, k_min, k_max, omega,
                                   X, Y, 200, 1e-9, p.blocks);
            BOOST_CHECK_EQUAL(no_converged, k_min);
            for (unsigned j = 0; j < k_min; ++j) {
                BOOST_CHECK_SMALL(omega(j) - reference(j), 1e-10);
                const Eigen::VectorXd r =
                    p.A * X.col(j) + p.B * Y.col(j) - omega(j) * X.col(j);
                BOOST_CHECK_SMALL(r.norm(), 1e-8);
            }
            p.check_pure(X.leftCols(k_min));
            p.check_pure(Y.leftCols(k_min));
        }
    }
}

BOOST_AUTO_TEST_CASE(davidson_liu_matches_dense_solution)
{
    const Problem p(60, 0.01, 0.0);
    Eigen::VectorXd lambda;
    Eigen::MatrixXd X;
    const unsigned no_converged = misc::davidson_liu_diagonalize(
        [&](const Eigen::MatrixXd& V) { return Eigen::MatrixXd(p.A * V); },
        p.d, p.start(8), 5, 8, lambda, X, 100, 1e-9);

    BOOST_CHECK_EQUAL(no_converged, 5u);
    const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(p.A);
    for (unsigned j = 0; j < 5; ++j) {
        BOOST_CHECK_SMALL(lambda(j) - es.eigenvalues()(j), 1e-10);
        BOOST_CHECK_SMALL((p.A * X.col(j) - lambda(j) * X.col(j)).norm(), 1e-8);
        BOOST_CHECK_SMALL(X.col(j).norm() - 1, 1e-10);
    }
}

BOOST_AUTO_TEST_CASE(davidson_liu_finds_roots_of_a_block_not_in_the_start)
{
    for (const auto& [p, root] : block_problems(0.0))
        for (const unsigned k_min : {1u, 2u, 3u, 5u, 9u})
            check_davidson_liu(p, root, k_min);
}

BOOST_AUTO_TEST_CASE(davidson_rpa_finds_roots_of_a_block_not_in_the_start)
{
    for (const auto& [p, root] : block_problems(0.01))
        for (const unsigned k_min : {1u, 2u, 3u, 5u, 9u})
            check_davidson_rpa(p, root, k_min);
}
BOOST_AUTO_TEST_CASE(davidson_orders_degenerate_roots_by_block)
{
    // the same matrix twice, as for the components of degenerate states
    const Problem p(40, 0.01, 0.01);
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(80, 80), B = A;
    Eigen::VectorXd d(80);
    std::vector<std::size_t> blocks;
    for (Eigen::Index i = 0; i < 80; ++i) {
        blocks.push_back(std::size_t(1 - i % 2));
        d(i) = p.d(i / 2);
        for (Eigen::Index j = i % 2; j < 80; j += 2) {
            A(i, j) = p.A(i / 2, j / 2);
            B(i, j) = p.B(i / 2, j / 2);
        }
    }
    const Eigen::MatrixXd v_0 = Eigen::MatrixXd::Identity(80, 8);

    // 5 roots end within a degenerate pair
    for (const unsigned k_min : {4u, 5u}) {
        Eigen::VectorXd lambda, omega;
        Eigen::MatrixXd V, X, Y;
        BOOST_CHECK_EQUAL(
            misc::davidson_liu_diagonalize(
                [&](const Eigen::MatrixXd& W) { return Eigen::MatrixXd(A * W); },
                d, v_0, k_min, 8, lambda, V, 100, 1e-9, blocks),
            k_min);
        BOOST_CHECK_EQUAL(
            misc::davidson_rpa(
                [&](const Eigen::MatrixXd& W, Eigen::MatrixXd& apb, Eigen::MatrixXd& amb) {
                    apb = (A + B) * W;
                    amb = (A - B) * W;
                },
                d, v_0, k_min, 8, omega, X, Y, 100, 1e-9, blocks),
            k_min);

        for (const Eigen::MatrixXd& v : {V, X})
            for (Eigen::Index k = 0; k < 4; ++k) {
                Eigen::Index max;
                v.col(k).cwiseAbs().maxCoeff(&max);
                BOOST_CHECK_EQUAL(blocks[std::size_t(max)], std::size_t(k % 2));
            }
        for (Eigen::Index k = 0; k < 4; k += 2) {
            BOOST_CHECK_SMALL(lambda(k + 1) - lambda(k), 1e-10);
            BOOST_CHECK_SMALL(omega(k + 1) - omega(k), 1e-10);
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
