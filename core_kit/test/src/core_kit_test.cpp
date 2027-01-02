/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/mpi/environment.hpp>
#include <boost/test/unit_test.hpp>
#define BOOST_TEST_IGNORE_NON_ZERO_CHILD_CODE

using namespace boost::unit_test;

test_suite * test_HF_dFock_core();
test_suite * test_DFT_LDA_dFock_core();
test_suite * test_HF_CPHF();
test_suite * test_DFT_LDA_CPKS();
test_suite * test_ssf_suite();
test_suite * test_radial_grid_suite();
test_suite * test_radial_mapping_keyword_suite();
test_suite * test_integral_gradient_suite();
test_suite * test_xc_gradient_suite();
test_suite * test_vv10_suite();
test_suite * test_grid_suite();
test_suite * test_threaded_gradient_suite();
test_suite * test_integral_hessian_suite();
test_suite * test_HF_hessian_suite();
test_suite * test_range_separated_suite();
test_suite * test_atomic_fragment_suite();
test_suite * test_occupation_hold_suite();
test_suite * test_free_rotations_suite();
test_suite * test_integral_cache_suite();
test_suite * test_density_fitting_suite();
test_suite * test_symmetry_data_suite();
test_suite * test_periodic_table_suite();
test_suite * test_dispersion_suite();
test_suite * test_level_shift_suite();
test_suite *

init_unit_test_suite( int argc, char * argv[] ) {

    // the integral and Fock-matrix code uses Boost.MPI
    static boost::mpi::environment env( argc, argv );
    test_suite* ts_HF_dFock_core = test_HF_dFock_core();
    framework::master_test_suite().add( ts_HF_dFock_core );

    test_suite* ts_DFT_LDA_dFock_core = test_DFT_LDA_dFock_core();
    framework::master_test_suite().add( ts_DFT_LDA_dFock_core );
    
    test_suite* ts_test_HF_CPHF = test_HF_CPHF();
    framework::master_test_suite().add( ts_test_HF_CPHF );
    
    test_suite* ts_test_DFT_LDA_CPKS = test_DFT_LDA_CPKS();
    framework::master_test_suite().add( ts_test_DFT_LDA_CPKS );

    framework::master_test_suite().add( test_ssf_suite() );
    framework::master_test_suite().add( test_radial_grid_suite() );
    framework::master_test_suite().add( test_radial_mapping_keyword_suite() );

    framework::master_test_suite().add( test_integral_gradient_suite() );
    framework::master_test_suite().add( test_xc_gradient_suite() );
    framework::master_test_suite().add( test_vv10_suite() );
    framework::master_test_suite().add( test_grid_suite() );
    framework::master_test_suite().add( test_threaded_gradient_suite() );
    framework::master_test_suite().add( test_integral_hessian_suite() );
    framework::master_test_suite().add( test_HF_hessian_suite() );
    framework::master_test_suite().add( test_range_separated_suite() );
    framework::master_test_suite().add( test_atomic_fragment_suite() );
    framework::master_test_suite().add( test_occupation_hold_suite() );
    framework::master_test_suite().add( test_free_rotations_suite() );
    framework::master_test_suite().add( test_integral_cache_suite() );
    framework::master_test_suite().add( test_density_fitting_suite() );
    framework::master_test_suite().add( test_symmetry_data_suite() );
    framework::master_test_suite().add( test_periodic_table_suite() );
    framework::master_test_suite().add( test_dispersion_suite() );
    framework::master_test_suite().add( test_level_shift_suite() );
    return 0;
}
