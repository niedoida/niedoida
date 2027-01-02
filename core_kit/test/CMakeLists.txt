# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "core_kit_test")


include_directories (
    ${TEST_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/include/core_kit
    ${CMAKE_SOURCE_DIR}/include/compat_kit
    ${CMAKE_SOURCE_DIR}/include/gto_kit)

add_executable (core_kit_test src/core_kit_test.cpp
    src/HF_dFock_core.cpp
    src/DFT_LDA_dFock_core.cpp
    src/core_test_utils.cpp
    src/ssf_test.cpp
    src/radial_grid_test.cpp
    src/radial_mapping_keyword_test.cpp
    # radial_mapping_keyword_test reads an input
    ${PROJECT_SOURCE_DIR}/niedoida/src/parse_input.cpp
    ${PROJECT_SOURCE_DIR}/niedoida/src/create_grid_factory.cpp
    src/test_systems.cpp
    src/test_Fock_Matrices.cpp
    src/HF_cphf_test.cpp
    src/DFT_LDA_cpks_test.cpp
    src/integral_gradient_test.cpp
    src/xc_gradient_test.cpp
    src/vv10_test.cpp
    src/threaded_gradient_test.cpp
    src/grid_test.cpp
    src/integral_hessian_test.cpp
    src/HF_hessian_test.cpp
    src/range_separated_test.cpp
    src/grid_test.cpp
    src/atomic_fragment_test.cpp
    src/occupation_hold_test.cpp
    src/free_rotations_test.cpp
    src/integral_cache_test.cpp
    src/density_fitting_test.cpp
    src/symmetry_data_test.cpp
    src/periodic_table_test.cpp
    src/dispersion_test.cpp
    src/level_shift_test.cpp)


target_compile_definitions (core_kit_test PRIVATE
    NIEDOIDA_BASIS_SETS_DIR="${CMAKE_SOURCE_DIR}/data/basis_sets")

add_test (NAME core_kit_test COMMAND core_kit_test)

target_include_directories (core_kit_test PRIVATE
    ${PROJECT_SOURCE_DIR}/niedoida/include
    ${PROJECT_SOURCE_DIR}/yaml_inputter/include)

if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set (NIEDOIDA_EXTRA_LIBS ${CMAKE_DL_LIBS} rt)
endif ()

target_link_libraries (core_kit_test
    core_kit
    compat_kit
    gto_kit
    io_kit
    misc_kit
    symmetry_kit
    scf_kit
    gto_d1_kit
    gto_d2_kit
    cphf_kit
    grid_kit
    semi_empirical_kit
    el_stat_prop_kit
    td_kit
    xc_kit
    posthf_kit
    ${Boost_LIBRARIES}
    ${BOOST_TEST_LIBRARIES}
    ${MPI_LIBRARIES}
    ${LA_LIBRARIES}
    ${YAML_CPP_LIBRARY}
    ${NIEDOIDA_EXTRA_LIBS})
