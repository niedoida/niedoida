# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "posthf_kit_test")

add_executable (posthf_kit_test
    src/posthf_kit_test_suite.cpp
    src/cc_distribution_test.cpp
    src/cc_tensor_test.cpp
    src/levels_test.cpp
    src/mp2_test.cpp
    # systems for levels_test
    ../../core_kit/test/src/core_test_utils.cpp
    ../../core_kit/test/src/test_systems.cpp)

add_test (NAME posthf_kit_test COMMAND posthf_kit_test)

# the exchange between processes; see tests/CMakeLists.txt for the variables
if (MPIEXEC_EXECUTABLE)
    add_test (NAME posthf_kit_mpi_test
        COMMAND ${MPIEXEC_EXECUTABLE} ${MPIEXEC_NUMPROC_FLAG} 3
            $<TARGET_FILE:posthf_kit_test> --run_test=cc_distribution)
    set (_env
        "OMPI_MCA_rmaps_base_oversubscribe=1"
        "PRTE_MCA_rmaps_default_mapping_policy=:oversubscribe")
    set_tests_properties (posthf_kit_mpi_test PROPERTIES ENVIRONMENT "${_env}")
endif ()

# the code tested is internal to posthf_kit
target_include_directories (posthf_kit_test PRIVATE ../src)
target_link_libraries (posthf_kit_test posthf_kit compat_kit symmetry_kit ${BOOST_TEST_LIBRARIES})
