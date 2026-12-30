/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the starting vectors of the excited states with and without
// symmetry.

#include <boost/test/unit_test.hpp>

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

#include "td_kit/excitation_irreps.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // the excitations the starting vectors are the unit vectors of, in the
    // order of the vectors
    std::vector<int> excitations(const Eigen::MatrixXd& v)
    {
        std::vector<int> e;
        for (Eigen::Index k = 0; k < v.cols(); ++k) {
            Eigen::Index i;
            BOOST_CHECK_EQUAL(v.col(k).maxCoeff(&i), 1);
            BOOST_CHECK_EQUAL(v.col(k).cwiseAbs().sum(), 1);
            e.push_back(int(i));
        }
        return e;
    }

    void test_starting_vectors()
    {
        const Eigen::VectorXd d{{0.9, 0.3, 0.5, 0.4, 0.5, 0.7, 0.8, 0.6}};

        using V = std::vector<int>;
        // the lowest ones, equal ones in the order of the excitations
        BOOST_CHECK(excitations(td::starting_vectors(d, 1, {})) == (V{1}));
        BOOST_CHECK(excitations(td::starting_vectors(d, 4, {})) == (V{1, 3, 2, 4}));
        BOOST_CHECK(excitations(td::starting_vectors(d, 8, {})) ==
                    (V{1, 3, 2, 4, 7, 5, 6, 0}));

        // and at least two of each irrep, or all it has (one of the irrep 3)
        const std::vector<std::size_t> irreps = {2, 0, 0, 0, 0, 2, 3, 2};
        BOOST_CHECK(excitations(td::starting_vectors(d, 1, irreps)) ==
                    (V{1, 3, 7, 5, 6}));
        BOOST_CHECK(excitations(td::starting_vectors(d, 4, irreps)) ==
                    (V{1, 3, 2, 4, 7, 5, 6}));
        BOOST_CHECK(excitations(td::starting_vectors(d, 8, irreps)) ==
                    (V{1, 3, 2, 4, 7, 5, 6, 0}));
    }
}

test_suite* test_excitation_irreps_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("excitation irreps test suite");

    suite->add(BOOST_TEST_CASE(&test_starting_vectors));

    return suite;
}
