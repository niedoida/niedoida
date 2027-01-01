# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "xc_kit_test")

include_directories (${CMAKE_SOURCE_DIR}/include/xc_kit)

# The whole code base is built with -ffast-math, but these tests have to
# notice a NaN: with -ffast-math its difference from a reference value can
# count as small, and Clang takes every number to be finite, so that the tests
# passed with a functional that gave NaN.
if (MSVC)
    set (_ieee_arithmetic /fp:precise)
else ()
    set (_ieee_arithmetic -fno-fast-math)
endif ()

add_executable (
    xc_kit_test
    src/check_b3lyp_xc_functional.cpp
    src/check_b3_x_functional.cpp
    src/check_becke88_x_functional.cpp
    src/check_full_polarization.cpp
    src/check_gamma_ab_derivatives.cpp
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
    src/check_reference.cpp
    src/functional_test_utils.hpp
    src/reference_points.hpp
    src/xc_kit_test_suite.cpp
)

if (NOT NIEDOIDA_USE_LIBXC)
    # derivatives of the built-in functionals against finite differences,
    # also in the tail of a density (xc_kit_libxc_test checks libxc's)
    target_sources (xc_kit_test PRIVATE src/check_derivatives.cpp)

    # the functions their code calls
    target_sources (xc_kit_test PRIVATE src/check_special_functions.cpp)
    target_include_directories (xc_kit_test PRIVATE ../src)
endif ()

target_compile_options (xc_kit_test PRIVATE ${_ieee_arithmetic})

add_test (NAME xc_kit_test COMMAND xc_kit_test)

target_link_libraries (
    xc_kit_test
	xc_kit
    ${BOOST_TEST_LIBRARIES}
)




if (NIEDOIDA_USE_LIBXC)
    # Checks the libxc-backed functionals: derivatives against finite
    # differences.
    add_executable (xc_kit_libxc_test src/libxc_test.cpp)
    target_compile_options (xc_kit_libxc_test PRIVATE ${_ieee_arithmetic})
    target_link_libraries (xc_kit_libxc_test xc_kit ${BOOST_TEST_LIBRARIES})
    add_test (NAME xc_kit_libxc_test COMMAND xc_kit_libxc_test --log_level=message)

    # prints src/reference_data.inc
    add_executable (xc_kit_generate_reference EXCLUDE_FROM_ALL src/generate_reference.cpp)
    target_link_libraries (xc_kit_generate_reference xc_kit ${NIEDOIDA_LIBXC_TARGET})
endif ()
