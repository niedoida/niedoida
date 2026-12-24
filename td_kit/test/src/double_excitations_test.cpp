/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the matrix of single excitations bordered with doubly excited
// configurations (DoublesBorder), on small random matrices:
//
//  - its products, diagonal and starting vectors, solved with
//    davidson_liu_diagonalize as TDKS_LinearDressedTDA does, against
//    diagonalization of the dense matrix;
//  - its states against those of the frequency-dependent matrix which the
//    iterative dressing uses (Dress_matrix): the same energies, and the same
//    weights of the single excitations.

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <cstdlib>
#include <functional>
#include <vector>

#include <Eigen/Dense>

#include "misc_kit/blackbox.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/dress.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // a model of A: orbital energy differences and small random couplings
    Eigen::MatrixXd create_a(Eigen::Index n)
    {
        const Eigen::MatrixXd r = Eigen::MatrixXd::Random(n, n);
        Eigen::MatrixXd a = 0.01 * (r + r.transpose());
        for (Eigen::Index i = 0; i < n; ++i)
            a(i, i) += 0.3 + 0.05 * double(i);

        return a;
    }

    std::vector<td::DoubleExcitation>
    create_doubles(Eigen::Index n, const std::vector<double>& energies)
    {
        std::vector<td::DoubleExcitation> doubles;
        for (std::size_t k = 0; k < energies.size(); ++k)
            doubles.push_back(
                {{k, 0}, energies[k], 0.03 * Eigen::VectorXd::Random(n)});

        return doubles;
    }

    Eigen::MatrixXd dense(const Eigen::MatrixXd& a,
                          const std::vector<td::DoubleExcitation>& doubles)
    {
        const Eigen::Index n = a.rows();
        const Eigen::Index m = Eigen::Index(doubles.size());

        Eigen::MatrixXd r = Eigen::MatrixXd::Zero(n + m, n + m);
        r.topLeftCorner(n, n) = a;
        for (Eigen::Index k = 0; k < m; ++k) {
            const td::DoubleExcitation& d = doubles[std::size_t(k)];
            r.col(n + k).head(n) = d.couplings;
            r.row(n + k).head(n) = d.couplings.transpose();
            r(n + k, n + k) = d.energy;
        }

        return r;
    }

    void test_diagonalization()
    {
        std::srand(20261224);

        const Eigen::Index n = 40;
        const unsigned no_states = 6;
        const unsigned no_roots = 8;

        const Eigen::MatrixXd a = create_a(n);
        // among the lowest states, and above them
        const auto doubles = create_doubles(n, {0.42, 1.1});
        const td::DoublesBorder border(doubles);

        const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> products =
            [&](const Eigen::MatrixXd& b) {
                return border.product(a * border.singles_part(b), b);
            };

        const Eigen::MatrixXd start =
            border.starting_vectors(Eigen::MatrixXd::Identity(n, no_roots));

        BOOST_CHECK_EQUAL(start.rows(), n + 2);
        BOOST_CHECK_EQUAL(start.cols(), no_roots + 2);

        Eigen::VectorXd omega;
        Eigen::MatrixXd vectors;
        const unsigned no_converged =
            misc::davidson_liu_diagonalize(products,
                                           border.diagonal(a.diagonal()),
                                           start,
                                           no_states,
                                           no_roots + 2,
                                           omega,
                                           vectors,
                                           100,
                                           1e-9);

        BOOST_REQUIRE_EQUAL(no_converged, no_states);

        const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(
            dense(a, doubles));
        for (unsigned k = 0; k < no_states; ++k) {
            BOOST_CHECK_SMALL(omega(k) - es.eigenvalues()(k), 1e-12);

            const Eigen::MatrixXd v = vectors.col(k);
            const Eigen::VectorXd ref = es.eigenvectors().col(k);
            const double sign = ref.dot(v.col(0)) > 0 ? 1 : -1;
            BOOST_CHECK_SMALL(
                (sign * border.singles_part(v) - ref.head(n)).norm(), 1e-7);
            BOOST_CHECK_SMALL(
                (sign * border.doubles_part(v) - ref.tail(2)).norm(), 1e-7);
        }
    }

    void test_frequency_dependent_matrix()
    {
        std::srand(20261224);

        const Eigen::Index n = 20;
        const Eigen::MatrixXd a = create_a(n);
        const auto doubles = create_doubles(n, {0.42});

        const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(
            dense(a, doubles));

        for (Eigen::Index k = 0; k < n + 1; ++k) {
            const double omega = es.eigenvalues()(k);
            const Eigen::VectorXd x = es.eigenvectors().col(k).head(n);

            const td::Dress_matrix dress(doubles[0].couplings,
                                         omega - doubles[0].energy);

            BOOST_CHECK_SMALL((a * x + dress(x) - omega * x).norm(), 1e-10);
            BOOST_CHECK_CLOSE(
                dress.singles_weight(x.normalized()), x.squaredNorm(), 1e-6);
        }
    }

    void test_main_state()
    {
        // weights 0.16, 0.36 and 0.01; less than half
        const auto found = td::main_state(Eigen::Vector3d(0.4, -0.6, 0.1));
        BOOST_REQUIRE(found);
        BOOST_CHECK_EQUAL(found->first, 1);
        BOOST_CHECK_CLOSE(found->second, 0.36, 1e-10);

        BOOST_CHECK(!td::main_state(Eigen::Vector2d(0.5, 0.45)));
        BOOST_CHECK(!td::main_state(Eigen::VectorXd()));
    }
}

test_suite* test_double_excitations_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("double excitations test suite");

    suite->add(BOOST_TEST_CASE(&test_diagonalization));
    suite->add(BOOST_TEST_CASE(&test_frequency_dependent_matrix));
    suite->add(BOOST_TEST_CASE(&test_main_state));

    return suite;
}
