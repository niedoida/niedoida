# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "symmetry_kit_test")

add_executable (symmetry_kit_test
    src/symmetry_kit_test_suite.cpp
    src/symmetry_info_test.cpp)

add_test (NAME symmetry_kit_test COMMAND symmetry_kit_test)

target_link_libraries (symmetry_kit_test symmetry_kit misc_kit io_kit ${BOOST_TEST_LIBRARIES})
