/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/mpi/environment.hpp>
#include <boost/test/included/unit_test.hpp>

using namespace boost::unit_test;

test_suite* test_double_excitations_suite();
test_suite* test_excitation_irreps_suite();
test_suite* test_nto_suite();
test_suite* test_xc_kernel_suite();

test_suite* init_unit_test_suite(int argc, char* argv[])
{
    // the grid and integral code uses Boost.MPI
    static boost::mpi::environment env(argc, argv);

    framework::master_test_suite().add(test_double_excitations_suite());
    framework::master_test_suite().add(test_excitation_irreps_suite());
    framework::master_test_suite().add(test_nto_suite());
    framework::master_test_suite().add(test_xc_kernel_suite());

    return 0;
}
