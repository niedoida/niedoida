# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "td_kit_test")

# the test systems are core_kit_test's
set (CORE_KIT_TEST_SRC ${CMAKE_SOURCE_DIR}/core_kit/test/src)

add_executable (td_kit_test
    src/td_kit_test.cpp
    src/double_excitations_test.cpp
    src/excitation_irreps_test.cpp
    src/nto_test.cpp
    src/xc_kernel_test.cpp
    ${CORE_KIT_TEST_SRC}/core_test_utils.cpp
    ${CORE_KIT_TEST_SRC}/test_systems.cpp)

target_include_directories (td_kit_test PRIVATE ${CORE_KIT_TEST_SRC})

add_test (NAME td_kit_test COMMAND td_kit_test)

if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set (NIEDOIDA_EXTRA_LIBS ${CMAKE_DL_LIBS} rt)
endif ()

target_link_libraries (td_kit_test
    td_kit
    core_kit
    compat_kit
    gto_kit
    io_kit
    misc_kit
    symmetry_kit
    scf_kit
    gto_d1_kit
    cphf_kit
    grid_kit
    xc_kit
    ${Boost_LIBRARIES}
    ${BOOST_TEST_LIBRARIES}
    ${MPI_LIBRARIES}
    ${LA_LIBRARIES}
    ${YAML_CPP_LIBRARY}
    ${NIEDOIDA_EXTRA_LIBS})
