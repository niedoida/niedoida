# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "misc_kit_test")

add_executable (misc_kit_test
    src/misc_kit_test_suite.cpp
    src/davidson_rpa_test.cpp
    src/is_finite_test.cpp
    src/subspace_linear_solver_test.cpp
    src/threadpool_test.cpp)

add_test (NAME misc_kit_test COMMAND misc_kit_test)

target_link_libraries (misc_kit_test misc_kit ${BOOST_TEST_LIBRARIES})
