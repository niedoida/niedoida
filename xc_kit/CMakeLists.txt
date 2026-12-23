# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

set (HDRS
    include/xc_kit/xc_derivatives.def
    include/xc_kit/xc_functional_data.hpp
    include/xc_kit/xc_functional.hpp
    include/xc_kit/xc_functionals.def
    include/xc_kit/xc_functionals.hpp
    include/xc_kit/xc_kit.hpp
    include/xc_kit/xc_library.hpp
    include/xc_kit/xc_methods.hpp
    src/xc_functional_math.hpp
    src/xc_special_functions.hpp)

set (SRCS
    src/xc_functional.cpp
    src/xc_functionals.cpp
    src/xc_methods.cpp)

# The functionals: each line XC_FUNCTIONAL(family, name, "formula", libxc id)
# of xc_functionals.def is one source file, <name>_functional.cpp, which yacas
# generates from the formula.  So is each line XC_SHORT_RANGE_FUNCTIONAL, which
# ends with omega.
set (XC_FUNCTIONALS_DEF ${CMAKE_CURRENT_SOURCE_DIR}/include/xc_kit/xc_functionals.def)
set_property (DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${XC_FUNCTIONALS_DEF})
file (STRINGS ${XC_FUNCTIONALS_DEF} XC_FUNCTIONALS REGEX "^XC_(SHORT_RANGE_)?FUNCTIONAL\\(")

if (NIEDOIDA_USE_LIBXC)
    # libxc evaluates the functionals; the generated code is not built.
    list (APPEND SRCS src/libxc_functionals.cpp)
else ()
    list (APPEND SRCS src/xc_library.cpp src/xc_special_functions.cpp)

    if (NIEDOIDA_GENERATE_XC_FUNCTIONALS)
        execute_process (COMMAND ${YACAS} -d OUTPUT_VARIABLE YACAS_SCRIPTS_PATH OUTPUT_STRIP_TRAILING_WHITESPACE)

        if (WIN32)
            set (YACAS_SCRIPTS_PATH "${CMAKE_CURRENT_SOURCE_DIR}\;${YACAS_SCRIPTS_PATH}")
        else ()
            set (YACAS_SCRIPTS_PATH "${CMAKE_CURRENT_SOURCE_DIR}:${YACAS_SCRIPTS_PATH}")
        endif ()

        # the scripts that generate them
        file (GLOB XC_GENERATOR CONFIGURE_DEPENDS
            ${CMAKE_CURRENT_SOURCE_DIR}/*.ys
            ${CMAKE_CURRENT_SOURCE_DIR}/*.ey
            ${CMAKE_CURRENT_SOURCE_DIR}/functionals/*.ys)
    endif ()

    foreach (_functional ${XC_FUNCTIONALS})
        if (NOT _functional MATCHES "^XC_(SHORT_RANGE_)?FUNCTIONAL\\((LDA|GGA|MGGA), ([a-z0-9_]+), \"([^\"]+)\", [A-Z0-9_]+(, ([0-9.]+))?\\)$")
            message (FATAL_ERROR "xc_functionals.def: cannot read ${_functional}")
        endif ()

        set (XC_FAMILY ${CMAKE_MATCH_2})
        set (XC_NAME ${CMAKE_MATCH_3})
        set (XC_FORMULA ${CMAKE_MATCH_4})
        set (XC_OMEGA ${CMAKE_MATCH_6})
        set (_source ${XC_NAME}_functional.cpp)

        if (NIEDOIDA_GENERATE_XC_FUNCTIONALS)
            set (_script ${CMAKE_CURRENT_BINARY_DIR}/${XC_NAME}_functional.ey)
            configure_file (xc_functional.ey.in ${_script} @ONLY)
            add_custom_command (OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${_source}
                COMMAND ${YACAS} --rootdir ${YACAS_SCRIPTS_PATH} -pc --patchload ${_script} > ${CMAKE_CURRENT_BINARY_DIR}/${_source}
                MAIN_DEPENDENCY ${_script}
                DEPENDS ${XC_GENERATOR})
            list (APPEND SRCS ${CMAKE_CURRENT_BINARY_DIR}/${_source})
            list (APPEND XC_GENERATED ${CMAKE_CURRENT_BINARY_DIR}/${_source})
        else ()
            list (APPEND SRCS src/${_source})
        endif ()
    endforeach ()

    if (NIEDOIDA_GENERATE_XC_FUNCTIONALS)
        # copies the generated code over that kept in src
        add_custom_target (xc_kit_update_sources
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${XC_GENERATED} ${CMAKE_CURRENT_SOURCE_DIR}/src
            DEPENDS ${XC_GENERATED})
    endif ()
endif ()

add_library(xc_kit ${SRCS} ${HDRS})

target_include_directories (xc_kit PUBLIC include PRIVATE src)

if (NIEDOIDA_USE_LIBXC)
    # libxc stays private: only libxc_functionals.cpp includes its headers.
    target_link_libraries (xc_kit PRIVATE ${NIEDOIDA_LIBXC_TARGET})
endif ()

if (${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "AppleClang")
    # The whole code base is built with -ffast-math, but the functionals
    # need IEEE semantics: their spin interpolation keeps terms like
    # (1 - zeta)^(-1/3) finite at full polarization only with a tiny offset
    # (XC'Tiny in functionals/common.ys), and with -ffast-math zeta, computed through a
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
