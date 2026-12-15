# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Finds libdlfind, DL-FIND with a C interface
# (https://github.com/digital-chemistry-laboratory/libdlfind).  Its own
# installation has a library and a header but no CMake package; the Conan
# recipe in conan/recipes/libdlfind provides one, which find_package prefers.
# Point CMAKE_PREFIX_PATH or libdlfind_ROOT at a plain installation.
#
# Defines the imported target libdlfind::libdlfind.

find_path (libdlfind_INCLUDE_DIR libdlfind.h)
find_library (libdlfind_LIBRARY dlfind)

include (FindPackageHandleStandardArgs)
find_package_handle_standard_args (libdlfind
    REQUIRED_VARS libdlfind_LIBRARY libdlfind_INCLUDE_DIR)

if (libdlfind_FOUND AND NOT TARGET libdlfind::libdlfind)
    add_library (libdlfind::libdlfind UNKNOWN IMPORTED)
    set_target_properties (libdlfind::libdlfind PROPERTIES
        IMPORTED_LOCATION "${libdlfind_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${libdlfind_INCLUDE_DIR}")
endif ()

mark_as_advanced (libdlfind_INCLUDE_DIR libdlfind_LIBRARY)
