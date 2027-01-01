# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Registers the Python regression tests in tests/niedoida with CTest.
#
# Each test module (smoke-*.py, test-*.py, testNN.py) becomes one CTest test
# that runs the niedoida binary built here on the module's input and checks
# the results, parsed with cclib.  The tests run in a copy of tests/niedoida
# in the build tree, so the source tree is not littered with output files.
#
# Labels:  smoke, full (test-*), legacy (testNN), and the group (basis or
# methods) where the file name has one.  Select with e.g.
#
#     ctest --preset conan-release -L smoke
#     ctest --preset conan-release -L full -R methods
#
# The smoke-gradient-*, smoke-memory-*, smoke-methods-ccsd* and
# smoke-symmetry-ccsd* tests run a second time, as regression.mpi.* with the
# label mpi, in two MPI processes of two threads each.
#
# Requirements:  Python 3 and a cclib that can parse niedoida output (the
# `niedoida` branch of https://github.com/grzegorzmazur/cclib).
#
# The tests of the Avogadro plugin in tools/avogadro-niedoida, which run
# niedoida on inputs the plugin makes and read the logs with it, are the test
# avogadro_plugin with the label smoke.  They need only Python, 3.11 or newer.

option (NIEDOIDA_ENABLE_REGRESSION_TESTS
    "Register the regression tests in tests/niedoida with CTest" ON)

set (NIEDOIDA_REGRESSION_SUITE "smoke" CACHE STRING
    "Regression tests to register: smoke (a few minutes) or all (hours)")
set_property (CACHE NIEDOIDA_REGRESSION_SUITE PROPERTY STRINGS smoke all)

set (NIEDOIDA_REGRESSION_TIMEOUT 3600 CACHE STRING
    "Time limit in seconds for a single regression test")

if (NOT NIEDOIDA_ENABLE_REGRESSION_TESTS)
    return ()
endif ()

if (NOT NIEDOIDA_REGRESSION_SUITE MATCHES "^(smoke|all)$")
    message (FATAL_ERROR
        "NIEDOIDA_REGRESSION_SUITE must be smoke or all, not '${NIEDOIDA_REGRESSION_SUITE}'")
endif ()

find_package (Python3 COMPONENTS Interpreter)
if (NOT Python3_Interpreter_FOUND)
    message (WARNING "Python 3 not found: the regression tests are not registered")
    return ()
endif ()

if (Python3_VERSION VERSION_LESS 3.11)
    message (WARNING
        "Python ${Python3_VERSION} is older than 3.11: the tests of the Avogadro plugin are not registered")
else ()
    add_test (NAME avogadro_plugin
        COMMAND "${Python3_EXECUTABLE}" -B -m unittest discover -v -s tests
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/tools/avogadro-niedoida")
    set_tests_properties (avogadro_plugin PROPERTIES
        ENVIRONMENT "NIEDOIDA=$<TARGET_FILE:niedoida>"
        LABELS smoke
        TIMEOUT "${NIEDOIDA_REGRESSION_TIMEOUT}"
        RUN_SERIAL TRUE)
endif ()

execute_process (
    COMMAND "${Python3_EXECUTABLE}" -c "from cclib.parser import Niedoida"
    RESULT_VARIABLE _niedoida_cclib_result
    OUTPUT_QUIET ERROR_QUIET)
if (NOT _niedoida_cclib_result EQUAL 0)
    message (WARNING
        "${Python3_EXECUTABLE} cannot import cclib with the niedoida parser: "
        "the regression tests are not registered.  Install it with\n"
        "  pip install git+https://github.com/grzegorzmazur/cclib.git@niedoida\n"
        "or configure with -DNIEDOIDA_ENABLE_REGRESSION_TESTS=OFF.")
    return ()
endif ()

set (_src_dir "${CMAKE_CURRENT_SOURCE_DIR}/niedoida")
set (_run_dir "${CMAKE_CURRENT_BINARY_DIR}/niedoida")

# niedoida.cfg resolves basis set paths relative to its own location, and the
# copy in the build tree is elsewhere, so point it at the source tree's data.
file (READ "${_src_dir}/niedoida.cfg" _cfg)
string (REPLACE "../../data/" "${PROJECT_SOURCE_DIR}/data/" _cfg "${_cfg}")
file (WRITE "${_run_dir}/niedoida.cfg" "${_cfg}")
set_property (DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${_src_dir}/niedoida.cfg")

# configure_file re-copies a file, and reruns CMake, when the source changes;
# CONFIGURE_DEPENDS picks up added or removed tests.
file (GLOB _support CONFIGURE_DEPENDS
    "${_src_dir}/niedoida_test_case.py" "${_src_dir}/run_tests.py")
foreach (_file IN LISTS _support)
    get_filename_component (_name "${_file}" NAME)
    configure_file ("${_file}" "${_run_dir}/${_name}" COPYONLY)
    configure_file ("${_file}" "${_run_dir}/mpi/${_name}" COPYONLY)
endforeach ()
file (WRITE "${_run_dir}/mpi/niedoida.cfg" "${_cfg}")

if (NIEDOIDA_REGRESSION_SUITE STREQUAL "smoke")
    file (GLOB _tests CONFIGURE_DEPENDS "${_src_dir}/smoke-*.py")
else ()
    file (GLOB _tests CONFIGURE_DEPENDS
        "${_src_dir}/smoke-*.py" "${_src_dir}/test-*.py" "${_src_dir}/test[0-9]*.py")
endif ()

foreach (_test IN LISTS _tests)
    get_filename_component (_module "${_test}" NAME_WE)

    configure_file ("${_test}" "${_run_dir}/${_module}.py" COPYONLY)
    configure_file ("${_src_dir}/${_module}.inp" "${_run_dir}/${_module}.inp" COPYONLY)

    if (_module MATCHES "^smoke-")
        set (_labels smoke)
    elseif (_module MATCHES "^test-")
        set (_labels full)
    else ()
        set (_labels legacy)
    endif ()
    if (_module MATCHES "^(smoke|test)-(basis|methods)-")
        list (APPEND _labels "${CMAKE_MATCH_2}")
    endif ()

    add_test (NAME "regression.${_module}"
        COMMAND "${Python3_EXECUTABLE}" -m unittest -v "${_module}"
        WORKING_DIRECTORY "${_run_dir}")

    # niedoida uses every core by default, so running two at once only makes
    # both slower; RUN_SERIAL keeps the unit tests free to run in parallel.
    set_tests_properties ("regression.${_module}" PROPERTIES
        ENVIRONMENT "NIEDOIDA=$<TARGET_FILE:niedoida>"
        LABELS "${_labels}"
        TIMEOUT "${NIEDOIDA_REGRESSION_TIMEOUT}"
        RUN_SERIAL TRUE)
endforeach ()

# The gradients, the optimization, coupled cluster, and what happens when one
# process fails, in two processes.  Each has to have more than one thread: the
# threads' sums differ from one process to the other by rounding, which the
# processes must not let grow.
set (_mpi_tests ${_tests})
list (FILTER _mpi_tests INCLUDE REGEX "/smoke-(gradient-|memory-|methods-ccsd|symmetry-(ccsd|u?mp2|rimp2))[^/]*$")
if (NOT MPIEXEC_EXECUTABLE)
    message (WARNING "mpiexec not found: the MPI regression tests are not registered")
    set (_mpi_tests)
endif ()

foreach (_test IN LISTS _mpi_tests)
    get_filename_component (_module "${_test}" NAME_WE)

    configure_file ("${_test}" "${_run_dir}/mpi/${_module}.py" COPYONLY)
    configure_file ("${_src_dir}/${_module}.inp" "${_run_dir}/mpi/${_module}.inp" COPYONLY)

    add_test (NAME "regression.mpi.${_module}"
        COMMAND "${Python3_EXECUTABLE}" -m unittest -v "${_module}"
        WORKING_DIRECTORY "${_run_dir}/mpi")

    # Open MPI (4 reads the OMPI_ variables, 5 the PRTE_ ones) refuses to run
    # more processes than the machine, or the batch job, has slots, and binds
    # all the threads of each process to one core.
    set (_env
        "NIEDOIDA=$<TARGET_FILE:niedoida>"
        "NIEDOIDA_LAUNCHER='${MPIEXEC_EXECUTABLE}' ${MPIEXEC_NUMPROC_FLAG} 2"
        "NUMBER_OF_PROCESSORS=2"
        "OMPI_MCA_rmaps_base_oversubscribe=1"
        "OMPI_MCA_hwloc_base_binding_policy=none"
        "PRTE_MCA_rmaps_default_mapping_policy=:oversubscribe"
        "PRTE_MCA_hwloc_default_binding_policy=none")
    set_tests_properties ("regression.mpi.${_module}" PROPERTIES
        ENVIRONMENT "${_env}"
        LABELS "smoke;mpi"
        TIMEOUT "${NIEDOIDA_REGRESSION_TIMEOUT}"
        RUN_SERIAL TRUE)
endforeach ()

list (LENGTH _tests _count)
message (STATUS
    "Registered ${_count} regression tests (NIEDOIDA_REGRESSION_SUITE=${NIEDOIDA_REGRESSION_SUITE})")
