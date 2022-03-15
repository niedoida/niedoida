# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "xc_kit_test")

include_directories (${Boost_INCLUDE_DIRS} ${CMAKE_SOURCE_DIR}/include/xc_kit)

add_executable (
    xc_kit_test
    src/check_b3lyp_xc_functional.cpp
    src/check_b3_x_functional.cpp
    src/check_becke88_x_functional.cpp
    src/check_lyp_c_functional.cpp
    src/check_pbe_c_functional.cpp
    src/check_pbe_x_functional.cpp
    src/check_pw91_c_functional.cpp
    src/check_pw91_xc_functional.cpp
    src/check_pw91_x_functional.cpp
    src/check_pw92_c_functional.cpp
    src/check_slater_x_functional.cpp
    src/check_vwn_c_functional.cpp
    src/check_vwn_rpa_c_functional.cpp
    src/check_accuracy.cpp
    src/xc_kit_test_suite.cpp
)

add_test (NAME xc_kit_test COMMAND xc_kit_test)

target_link_libraries (
    xc_kit_test
	xc_kit
    ${Boost_FILESYSTEM_LIBRARY}
    ${Boost_SYSTEM_LIBRARY}
    ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY}
)



