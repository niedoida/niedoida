/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the natural transition orbitals: the pairs of a hole and an
// electron, with their weights, have to add up to the transition density.

#include <algorithm>
#include <cmath>

#include <boost/test/unit_test.hpp>

#include <Eigen/Dense>

#include "td_kit/nto.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    void check(const Eigen::MatrixXd& T)
    {
        const td::NTO nto(T);
        const Eigen::VectorXd& w = nto.coeffs();
        const Eigen::MatrixXd& h = nto.h_orbs();
        const Eigen::MatrixXd& e = nto.e_orbs();

        const Eigen::Index n = std::min(T.rows(), T.cols());
        BOOST_REQUIRE_EQUAL(w.size(), n);
        BOOST_REQUIRE_EQUAL(h.rows(), T.rows());
        BOOST_REQUIRE_EQUAL(h.cols(), n);
        BOOST_REQUIRE_EQUAL(e.rows(), T.cols());
        BOOST_REQUIRE_EQUAL(e.cols(), n);

        // the largest weights first
        for (Eigen::Index i = 0; i < n; ++i)
            BOOST_CHECK_GE(w(i), i + 1 < n ? w(i + 1) : 0);
        BOOST_CHECK_SMALL(w.sum() - T.squaredNorm(), 1e-13);

        const Eigen::MatrixXd one = Eigen::MatrixXd::Identity(n, n);
        BOOST_CHECK_SMALL((h.transpose() * h - one).norm(), 1e-13);
        BOOST_CHECK_SMALL((e.transpose() * e - one).norm(), 1e-13);

        const Eigen::MatrixXd sum =
            h * w.cwiseSqrt().asDiagonal() * e.transpose();
        BOOST_CHECK_SMALL((sum - T).norm(), 1e-13);
    }

    // orthonormal columns
    Eigen::MatrixXd orthonormal(Eigen::Index rows, Eigen::Index cols)
    {
        const Eigen::MatrixXd a = Eigen::MatrixXd::NullaryExpr(
            rows, cols, [](Eigen::Index i, Eigen::Index j) {
                return std::sin(double(1 + 3 * i + 7 * j + i * j));
            });
        return Eigen::HouseholderQR<Eigen::MatrixXd>(a).householderQ() *
               Eigen::MatrixXd::Identity(rows, cols);
    }

    // a transition density with the given weights
    Eigen::MatrixXd transition_density(Eigen::Index no_occ,
                                       Eigen::Index no_virt,
                                       const Eigen::VectorXd& weights)
    {
        return orthonormal(no_occ, weights.size()) *
               weights.cwiseSqrt().asDiagonal() *
               orthonormal(no_virt, weights.size()).transpose();
    }

    void test_different_weights()
    {
        check(transition_density(4, 7, Eigen::Vector4d(0.6, 0.25, 0.1, 0.05)));
        // fewer virtual orbitals than occupied ones
        check(transition_density(7, 4, Eigen::Vector4d(0.6, 0.25, 0.1, 0.05)));
        // one pair, the other weights vanish
        check(transition_density(5, 9, Eigen::VectorXd::Ones(1)));
    }

    // excitations between degenerate orbitals, such as e1g -> e2u of benzene
    void test_equal_weights()
    {
        const double s = std::sqrt(0.5);
        check(Eigen::MatrixXd{{0, s}, {s, 0}});
        check(Eigen::MatrixXd{{0, s}, {-s, 0}});
        check(Eigen::MatrixXd{{s, 0}, {0, -s}});
        check(Eigen::MatrixXd{{0, 0, s}, {0, s, 0}});

        check(transition_density(4, 7, Eigen::Vector4d(0.4, 0.4, 0.1, 0.1)));
        check(transition_density(7, 4, Eigen::Vector4d(0.4, 0.4, 0.1, 0.1)));
        check(transition_density(6, 9, Eigen::VectorXd::Constant(3, 1.0 / 3)));
    }
}

test_suite* test_nto_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("natural transition orbitals test suite");

    suite->add(BOOST_TEST_CASE(test_different_weights));
    suite->add(BOOST_TEST_CASE(test_equal_weights));

    return suite;
}
