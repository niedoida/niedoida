# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

add_executable (geometry_minimizer_test
    src/geometry_minimizer_test.cpp
    ../src/geometry_minimizer_dlfind.cpp)

add_test (NAME geometry_minimizer_test COMMAND geometry_minimizer_test)

target_include_directories (geometry_minimizer_test PRIVATE ../include)

target_link_libraries (geometry_minimizer_test
    misc_kit libdlfind::libdlfind ${BOOST_TEST_LIBRARIES})

if (WIN32)
    # DL-FIND is a shared library
    set_tests_properties (geometry_minimizer_test PROPERTIES
        ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:${NIEDOIDA_BUNDLE_DIR}/bin")
endif ()
