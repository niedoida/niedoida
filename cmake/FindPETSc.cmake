# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

#[=======================================================================[.rst:
FindPETSc
---------

Finds PETSc and defines the imported target ``PETSc::PETSc``.

Search order:

1. ``PETSC_DIR`` (and optionally ``PETSC_ARCH``), from CMake variables or
   the environment, the way PETSc itself is usually pointed to.
2. pkg-config (``PETSc.pc``, or ``petsc.pc`` in older releases), which
   covers distribution packages, Homebrew and spack.

Result variables: ``PETSc_FOUND``, ``PETSc_VERSION``.
#]=======================================================================]

include (FindPackageHandleStandardArgs)

foreach (_v PETSC_DIR PETSC_ARCH)
    if (NOT ${_v} AND DEFINED ENV{${_v}})
        set (${_v} "$ENV{${_v}}")
    endif ()
endforeach ()

if (PETSC_DIR)
    set (_petsc_prefixes "${PETSC_DIR}")
    if (PETSC_ARCH)
        list (PREPEND _petsc_prefixes "${PETSC_DIR}/${PETSC_ARCH}")
    endif ()

    find_path (PETSc_INCLUDE_DIR petsc.h
        PATHS ${_petsc_prefixes} PATH_SUFFIXES include NO_DEFAULT_PATH)
    # A source-tree build keeps petscconf.h in $PETSC_DIR/$PETSC_ARCH/include
    # and the other headers in $PETSC_DIR/include.
    find_path (PETSc_CONF_INCLUDE_DIR petscconf.h
        PATHS ${_petsc_prefixes} PATH_SUFFIXES include NO_DEFAULT_PATH)
    find_library (PETSc_LIBRARY NAMES petsc libpetsc
        PATHS ${_petsc_prefixes} PATH_SUFFIXES lib NO_DEFAULT_PATH)

    if (PETSc_INCLUDE_DIR AND PETSc_LIBRARY)
        file (STRINGS "${PETSc_INCLUDE_DIR}/petscversion.h" _petsc_ver
            REGEX "^#define PETSC_VERSION_(MAJOR|MINOR|SUBMINOR)[ \t]+[0-9]+")
        foreach (_part MAJOR MINOR SUBMINOR)
            string (REGEX REPLACE ".*PETSC_VERSION_${_part}[ \t]+([0-9]+).*" "\\1"
                _petsc_${_part} "${_petsc_ver}")
        endforeach ()
        set (PETSc_VERSION "${_petsc_MAJOR}.${_petsc_MINOR}.${_petsc_SUBMINOR}")

        if (NOT TARGET PETSc::PETSc)
            add_library (PETSc::PETSc UNKNOWN IMPORTED)
            set_target_properties (PETSc::PETSc PROPERTIES
                IMPORTED_LOCATION "${PETSc_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${PETSc_INCLUDE_DIR};${PETSc_CONF_INCLUDE_DIR}")
            # A static PETSc needs its own dependencies (BLAS/LAPACK, MPI,
            # ...); PETSc records them in petscvariables.
            find_file (_petsc_variables petscvariables
                PATHS ${_petsc_prefixes} PATH_SUFFIXES lib/petsc/conf conf NO_DEFAULT_PATH)
            if (_petsc_variables AND PETSc_LIBRARY MATCHES "\\.(a|lib)$")
                file (STRINGS "${_petsc_variables}" _petsc_ext_libs REGEX "^PETSC_EXTERNAL_LIB_BASIC *=")
                string (REGEX REPLACE "^PETSC_EXTERNAL_LIB_BASIC *= *" "" _petsc_ext_libs "${_petsc_ext_libs}")
                separate_arguments (_petsc_ext_libs NATIVE_COMMAND "${_petsc_ext_libs}")
                set_property (TARGET PETSc::PETSc APPEND PROPERTY
                    INTERFACE_LINK_LIBRARIES ${_petsc_ext_libs})
            endif ()
            unset (_petsc_variables CACHE)
        endif ()
    endif ()

    find_package_handle_standard_args (PETSc
        REQUIRED_VARS PETSc_LIBRARY PETSc_INCLUDE_DIR
        VERSION_VAR PETSc_VERSION)
else ()
    find_package (PkgConfig QUIET)
    if (PkgConfig_FOUND)
        pkg_search_module (PC_PETSc QUIET IMPORTED_TARGET GLOBAL PETSc petsc)
    endif ()
    if (PC_PETSc_FOUND AND NOT TARGET PETSc::PETSc)
        add_library (PETSc::PETSc ALIAS PkgConfig::PC_PETSc)
    endif ()
    set (PETSc_VERSION "${PC_PETSc_VERSION}")
    find_package_handle_standard_args (PETSc
        REQUIRED_VARS PC_PETSc_LINK_LIBRARIES
        VERSION_VAR PETSc_VERSION
        REASON_FAILURE_MESSAGE
            "Install PETSc (e.g. 'apt install petsc-dev', 'brew install petsc') or set PETSC_DIR/PETSC_ARCH.")
endif ()

mark_as_advanced (PETSc_INCLUDE_DIR PETSc_CONF_INCLUDE_DIR PETSc_LIBRARY)
