# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

set (HDRS
    include/xc_kit/xc_functional_data.hpp
    include/xc_kit/xc_functional.hpp
    include/xc_kit/xc_functionals.hpp
    include/xc_kit/xc_kit.hpp
    include/xc_kit/xc_library.hpp)

set (fnames
    slater_x_functional
    becke88_x_functional
    pw91_x_functional
    mpw91_x_functional
    pbe_x_functional
    revpbe_x_functional
    vwn_c_functional
    vwn3_c_functional
    pw92_c_functional
    lyp_c_functional
    pbe_c_functional
    pw91_c_functional)

if (NIEDOIDA_USE_LIBXC)
    # libxc evaluates the functionals; the generated code is not built.
    set (SRCS src/libxc_functionals.cpp)
elseif (NIEDOIDA_GENERATE_XC_FUNCTIONALS)
    list (TRANSFORM fnames PREPEND ${CMAKE_CURRENT_BINARY_DIR}/ OUTPUT_VARIABLE SRCS)
    list (TRANSFORM SRCS APPEND .cpp OUTPUT_VARIABLE SRCS)

    execute_process (COMMAND ${YACAS} -d OUTPUT_VARIABLE YACAS_SCRIPTS_PATH OUTPUT_STRIP_TRAILING_WHITESPACE)

    if (WIN32)
        set (YACAS_SCRIPTS_PATH "${CMAKE_CURRENT_SOURCE_DIR}\;${YACAS_SCRIPTS_PATH}")
    else ()
        set (YACAS_SCRIPTS_PATH "${CMAKE_CURRENT_SOURCE_DIR}:${YACAS_SCRIPTS_PATH}")
    endif ()
    
    # the generator scripts the functionals load
    set (XC_GENERATOR xc.ys xc_generate.ys xc_dag.ys deriv.ys cpp_form.ys
        c++_lda_skeleton.ey c++_gga_skeleton.ey)
    list (TRANSFORM XC_GENERATOR PREPEND ${CMAKE_CURRENT_SOURCE_DIR}/)

    foreach (_fn ${fnames})
        add_custom_command (OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${_fn}.cpp
            COMMAND ${YACAS} --rootdir ${YACAS_SCRIPTS_PATH} -pc --patchload ${CMAKE_CURRENT_SOURCE_DIR}/src/${_fn}.ey > ${CMAKE_CURRENT_BINARY_DIR}/${_fn}.cpp
            MAIN_DEPENDENCY ${CMAKE_CURRENT_SOURCE_DIR}/src/${_fn}.ey
            DEPENDS ${XC_GENERATOR})
    endforeach ()
else ()
    list (TRANSFORM fnames PREPEND src/ OUTPUT_VARIABLE SRCS)
    list (TRANSFORM SRCS APPEND .cpp OUTPUT_VARIABLE SRCS)
endif ()

if (NOT NIEDOIDA_USE_LIBXC)
    list (APPEND SRCS src/xc_library.cpp)
endif ()

add_library(xc_kit ${SRCS} ${HDRS})

target_include_directories (xc_kit PUBLIC include)

if (NIEDOIDA_USE_LIBXC)
    # libxc stays private: only libxc_functionals.cpp includes its headers.
    target_link_libraries (xc_kit PRIVATE ${NIEDOIDA_LIBXC_TARGET})
endif ()

if (${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "AppleClang")
    # The whole code base is built with -ffast-math, but the functionals
    # need IEEE semantics: their spin interpolation keeps terms like
    # (1 - zeta)^(-1/3) finite at full polarization only with a tiny offset
    # (XC'Tiny in xc.ys), and with -ffast-math zeta, computed through a
    # reciprocal, can round to slightly above 1, so the base goes negative.
    # That gave NaN wherever rho_a or rho_b is 0, e.g. in the hydrogen atoms
    # of the promolecule guess: in the first derivatives of PBE and PW91
    # correlation and the second derivatives of VWN and PW92.
    target_compile_options(xc_kit PRIVATE -Wno-unused-variable -fno-fast-math)
elseif (MSVC)
    # the same with MSVC, which builds the code base with /fp:fast
    target_compile_options(xc_kit PRIVATE /fp:precise)
endif ()

enable_testing ()
add_subdirectory (test)
