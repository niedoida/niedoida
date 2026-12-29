# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

set (HDRS
    include/niedoida/closed_shell_td.hpp
    include/niedoida/config.hpp
    include/niedoida/excited_state_follower.hpp
    include/niedoida/failure_handler.hpp
    include/niedoida/geometry_minimizer.hpp
    include/niedoida/input_data_fill_functions.hpp
    include/niedoida/input_data.hpp
    include/niedoida/input_data_specification.yaml
    include/niedoida/input_data_yaml_conversions.hpp
    include/niedoida/niedoida.hpp
    include/niedoida/parse_input.hpp
    include/niedoida/theory.hpp)

set (SRCS
    src/parse_input.cpp
    src/check_input.cpp
    src/closed_shell_td.cpp
    src/config.cpp
    src/create_convergence_accelerator_factory.cpp
    src/create_fm_gen_factory.cpp
    src/create_grid_factory.cpp
    src/create_initial_guess_factory.cpp
    src/create_occupations_factory.cpp
    src/create_one_e_ie_factory.cpp
    src/create_poisson_two_e_ie_factory.cpp
    src/create_quasi_two_e_ie_factory.cpp
    src/create_scf_factory.cpp
    src/create_system.cpp
    src/create_two_e_ie_factory.cpp
    src/create_xc_ie_factory.cpp
    src/do_scf.cpp
    src/do_el_stat_prop.cpp
    src/do_td.cpp
    src/do_posthf.cpp
    src/do_coupled_cluster.cpp
    src/misc.cpp
    src/niedoida.cpp
    src/orthonormalize_basis.cpp
    src/print_basis_set.cpp
    src/print_job_info.cpp
    src/print_bond_order_analysis.cpp
    src/print_population_analysis.cpp
    src/single_point.cpp
    src/update_symmetry_info.cpp
    src/update_coords.cpp
    src/evaluate_gradient.cpp
    src/excited_state_follower.cpp
    src/failure_handler.cpp
    src/deep_copy.cpp
    src/geometry_optimization.cpp
    src/geometry_minimizer_dlfind.cpp
    src/monitor.cpp)

add_executable (niedoida ${SRCS} ${HDRS})

target_include_directories (niedoida PRIVATE include ../yaml_inputter/include)

if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set (NIEDOIDA_EXTRA_LIBS ${CMAKE_DL_LIBS} rt)
endif ()

if (WIN32)
    set (NIEDOIDA_EXTRA_LIBS shlwapi)
endif ()

target_link_libraries (niedoida
    io_kit
    misc_kit
    core_kit
    property_kit
    compat_kit
    symmetry_kit
    grid_kit
    gto_kit
    semi_empirical_kit
    scf_kit
    el_stat_prop_kit
    td_kit
    xc_kit
    posthf_kit
    ${Boost_LIBRARIES}
    libdlfind::libdlfind
    ${MPI_LIBRARIES}
    ${LA_LIBRARIES}
    ${YAML_CPP_LIBRARY}
    ${NIEDOIDA_EXTRA_LIBS})

target_compile_definitions(niedoida PRIVATE -DNIEDOIDA_VERSION="${PROJECT_VERSION}")

install (TARGETS niedoida RUNTIME DESTINATION bin)

if (WIN32)
    # The DLLs niedoida needs, other than Windows's own: those of the
    # dependencies that Conan built shared (collected in NIEDOIDA_BUNDLE_DIR,
    # see conanfile.py), and the ones these need in turn, such as the
    # Fortran runtime of DL-FIND (libifcoremd.dll etc. from Intel Fortran),
    # found on PATH at install time: GET_RUNTIME_DEPENDENCIES itself looks
    # only next to the binary, in system32, in the Windows directory and in
    # DIRECTORIES.  Anything found in the Windows directory is left out;
    # MS-MPI's msmpi.dll lives in system32 and comes with the MS-MPI
    # runtime.
    install (CODE "set (_niedoida_bundle_bin \"${NIEDOIDA_BUNDLE_DIR}/bin\")")
    install (CODE [[
        file (TO_CMAKE_PATH "$ENV{PATH}" _niedoida_path)
        file (GET_RUNTIME_DEPENDENCIES
            EXECUTABLES
                "$<TARGET_FILE:niedoida>"
            DIRECTORIES
                "${_niedoida_bundle_bin}" ${_niedoida_path}
            PRE_EXCLUDE_REGEXES
                "^api-ms-" "^ext-ms-"
            # Windows's own DLLs: neither installed nor followed
            POST_EXCLUDE_REGEXES
                "[\\/][Ww][Ii][Nn][Dd][Oo][Ww][Ss][\\/]"
            RESOLVED_DEPENDENCIES_VAR _r_deps
            UNRESOLVED_DEPENDENCIES_VAR _u_deps
        )
        if (_u_deps)
            message (WARNING "niedoida: DLLs not found (not installed): ${_u_deps}")
        endif ()
        foreach (_file ${_r_deps})
            string (TOLOWER ${_file} _file_lower)
            if (NOT ${_file_lower} MATCHES "[\\/]windows[\\/]")
                file (INSTALL
                    DESTINATION "${CMAKE_INSTALL_PREFIX}/bin"
                    TYPE SHARED_LIBRARY
                    FOLLOW_SYMLINK_CHAIN
                    FILES "${_file}"
                )
            endif ()
        endforeach ()
    ]] )
    # The Visual C++ runtime (msvcp140.dll, vcruntime140.dll, ...), which
    # the loop above leaves out as the build machine has it in system32:
    # installed next to niedoida.exe (application-local deployment, which
    # its license allows), the package runs without the Visual C++
    # Redistributable.
    set (CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION bin)
    include (InstallRequiredSystemLibraries)
endif ()

add_subdirectory (test)
