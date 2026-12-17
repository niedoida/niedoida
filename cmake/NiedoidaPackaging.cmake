# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Binary packages, made with `cpack` from a configured and built tree
# (`cpack --preset conan-release`, or `cpack` in the build directory).
#
# Every platform gets an archive of the installation tree, which can be
# unpacked anywhere: .tar.gz on Linux and macOS, .zip on Windows.  Linux
# also gets a Debian package (installed under /usr), whose dependencies on
# the system's libraries (MPI, the Fortran runtime) dpkg-shlibdeps works out.
#
# A build with libint and/or libxc is a package of its own, named
# niedoida-libint, niedoida-libxc or niedoida-libint-libxc; all of them
# install the same files, so the Debian packages conflict with one another.

set (_niedoida_variant "")
if (NIEDOIDA_USE_LIBINT)
    string (APPEND _niedoida_variant "-libint")
endif ()
if (NIEDOIDA_USE_LIBXC)
    string (APPEND _niedoida_variant "-libxc")
endif ()

if (WIN32)
    set (_niedoida_os windows)
elseif (APPLE)
    set (_niedoida_os macos)
else ()
    string (TOLOWER "${CMAKE_SYSTEM_NAME}" _niedoida_os)
endif ()
string (TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _niedoida_arch)
if (_niedoida_arch STREQUAL "amd64")
    set (_niedoida_arch x86_64)
elseif (_niedoida_arch STREQUAL "aarch64")
    set (_niedoida_arch arm64)
endif ()

set (CPACK_PACKAGE_NAME "niedoida${_niedoida_variant}")
set (CPACK_PACKAGE_VENDOR "Jagiellonian University")
set (CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set (CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set (CPACK_PACKAGE_HOMEPAGE_URL "${PROJECT_HOMEPAGE_URL}")
set (CPACK_PACKAGE_CONTACT "Grzegorz Mazur <teoretyk@gmail.com>")
set (CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/COPYING.MPL2")
set (CPACK_PACKAGE_FILE_NAME
    "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-${_niedoida_os}-${_niedoida_arch}")
set (CPACK_PACKAGE_CHECKSUM SHA256)
set (CPACK_VERBATIM_VARIABLES ON)

if (WIN32)
    set (CPACK_GENERATOR ZIP)
elseif (APPLE)
    set (CPACK_GENERATOR TGZ)
    set (CPACK_STRIP_FILES ON)
else ()
    set (CPACK_GENERATOR TGZ DEB)
    set (CPACK_STRIP_FILES ON)
endif ()

# Debian package
set (CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set (CPACK_DEBIAN_PACKAGE_RELEASE 1)
set (CPACK_DEBIAN_PACKAGE_SECTION science)
set (CPACK_PACKAGE_DESCRIPTION
    "Niedoida computes the electronic structure of molecules with Hartree-Fock,\ndensity functional theory, MP2 and linear-response (CIS, TDA, TDDFT)\nmethods, and the electrostatic properties used in microelectrostatic\nmodels.")
set (CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
# mpirun, to run niedoida on more than one node
set (CPACK_DEBIAN_PACKAGE_DEPENDS "openmpi-bin")
set (_niedoida_other_variants "")
foreach (_v "" "-libint" "-libxc" "-libint-libxc")
    if (NOT _v STREQUAL _niedoida_variant)
        list (APPEND _niedoida_other_variants "niedoida${_v}")
    endif ()
endforeach ()
list (JOIN _niedoida_other_variants ", " _niedoida_other_variants)
set (CPACK_DEBIAN_PACKAGE_CONFLICTS "${_niedoida_other_variants}")
set (CPACK_DEBIAN_PACKAGE_REPLACES "${_niedoida_other_variants}")
if (_niedoida_variant)
    set (CPACK_DEBIAN_PACKAGE_PROVIDES "niedoida")
endif ()

include (CPack)
