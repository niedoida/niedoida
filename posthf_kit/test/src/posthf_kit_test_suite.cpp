/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#define BOOST_TEST_MODULE posthf_kit_test
#include <boost/test/unit_test.hpp>

#include <boost/mpi/environment.hpp>

// the coupled-cluster code uses Boost.MPI
struct MPIEnvironment {
    boost::mpi::environment environment;
};
BOOST_TEST_GLOBAL_FIXTURE(MPIEnvironment);
