# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)
project (LIBGTO_D1_KIT VERSION 0.1 LANGUAGES CXX)

set (HDRS
    include/gto_d1_kit/eri_gradient.hpp
    include/gto_d1_kit/gto_d1.hpp
    include/gto_d1_kit/gto_d1_kit.hpp
    include/gto_d1_kit/hermite.hpp
    src/eri_gradient_general.hpp
    src/eri_gradient_kernels.hpp
    src/one_electron_general.hpp
    src/shell_pair_expansion.hpp)

# the kernels for the derivatives of the electron-repulsion integrals,
# ERI_GRADIENT_SRCS, made by generator/generate_eri_gradient.py
include (src/eri_gradient/sources.cmake)

if (NIEDOIDA_GENERATE_GTO_D1)
    # the same files, generated into the build directory; the test
    # gto_d1_kit_generated_sources checks that the committed ones are the
    # generator's output
    find_package (Python3 REQUIRED COMPONENTS Interpreter)
    set (_generator
        ${CMAKE_CURRENT_SOURCE_DIR}/generator/generate_eri_gradient.py
        ${CMAKE_CURRENT_SOURCE_DIR}/generator/eri_gradient.ys)
    list (TRANSFORM ERI_GRADIENT_SRCS REPLACE "^src/" "${CMAKE_CURRENT_BINARY_DIR}/"
          OUTPUT_VARIABLE _generated)
    add_custom_command (OUTPUT ${_generated}
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/generator/generate_eri_gradient.py
                --yacas ${YACAS} --out ${CMAKE_CURRENT_BINARY_DIR}/eri_gradient
        DEPENDS ${_generator}
        COMMENT "Generating the kernels of gto_d1_kit for the derivatives of the electron-repulsion integrals")
    set (ERI_GRADIENT_SRCS ${_generated})
    add_test (NAME gto_d1_kit_generated_sources
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/generator/generate_eri_gradient.py
                --yacas ${YACAS} --check)
endif ()

set (SRCS
    src/d_ne_ds_B0.ey.cpp
    src/d_ne_dp_A0.ey.cpp
    src/d_ne_dp_B0.ey.cpp
    src/d_ne_sp_C0.ey.cpp
    src/d_ne_pp_C0.ey.cpp
    src/d_ne_ps_B0.ey.cpp
    src/d_ne_ps_A0.ey.cpp
    src/d_kinetic0.ey.cpp
    src/d_kinetic1.ey.cpp
    src/d_kinetic2.ey.cpp
    src/d_kinetic3.ey.cpp
    src/d_kinetic4.ey.cpp
    src/d_kinetic5.ey.cpp
    src/d_kinetic6.ey.cpp
    src/d_kinetic7.ey.cpp
    src/d_kinetic8.ey.cpp
    src/d_kinetic9.ey.cpp
    src/d_kinetic10.ey.cpp
    src/d_kinetic11.ey.cpp
    src/d_kinetic12.ey.cpp
    src/d_kinetic13.ey.cpp
    src/d_kinetic14.ey.cpp
    src/d_kinetic15.ey.cpp
    src/d_ne_ss_A0.ey.cpp
    src/d_ne_dd_B0.ey.cpp
    src/d_ne_dd_A0.ey.cpp
    src/d_ne_pp_A0.ey.cpp
    src/d_ne_ps_C0.ey.cpp
    src/d_ne_ds_C0.ey.cpp
    src/d_ne_sd_C0.ey.cpp
    src/d_ne_dd_C0.ey.cpp
    src/d_ne_ss_B0.ey.cpp
    src/d_ne_pd_B0.ey.cpp
    src/d_ne_ss_C0.ey.cpp
    src/d_ne_pd_C0.ey.cpp
    src/d_ne_sp_A0.ey.cpp
    src/d_ne_sd_B0.ey.cpp
    src/d_ne_dp_C0.ey.cpp
    src/d_ne_sp_B0.ey.cpp
    src/d_ne_pp_B0.ey.cpp
    src/d_ne_pd_A0.ey.cpp
    src/d_ne_ds_A0.ey.cpp
    src/d_overlap0.ey.cpp
    src/d_overlap1.ey.cpp
    src/d_overlap2.ey.cpp
    src/d_overlap3.ey.cpp
    src/d_overlap4.ey.cpp
    src/d_overlap5.ey.cpp
    src/d_overlap6.ey.cpp
    src/d_overlap7.ey.cpp
    src/d_overlap8.ey.cpp
    src/d_overlap9.ey.cpp
    src/d_overlap10.ey.cpp
    src/d_overlap11.ey.cpp
    src/d_overlap12.ey.cpp
    src/d_overlap13.ey.cpp
    src/d_overlap14.ey.cpp
    src/d_overlap15.ey.cpp
    src/d_ne_sd_A0.ey.cpp
    src/eri_gradient.cpp
    src/eri_gradient_general.cpp
    src/gto_d1.cpp
    src/gto_d1_driver.cpp
    src/hermite.cpp
    src/one_electron_general.cpp
    src/shell_pair_expansion.cpp)

add_library (gto_d1_kit ${SRCS} ${ERI_GRADIENT_SRCS} ${HDRS})

target_include_directories (gto_d1_kit PUBLIC include PRIVATE src)
enable_testing ()
add_subdirectory (test)
