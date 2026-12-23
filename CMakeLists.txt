# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.23)

project (NIEDOIDA VERSION 26.12.0 DESCRIPTION "General-purpose quantum-chemical and microelectrostatic package" HOMEPAGE_URL http://niedoida.org LANGUAGES CXX)

option (NIEDOIDA_ENABLE_USER_DOCS "generate user documentation" OFF)
option (NIEDOIDA_ENABLE_DEV_DOCS "generate developer documentation" OFF)
option (NIEDOIDA_GENERATE_XC_FUNCTIONALS "re-generate xc functionals" OFF)
option (NIEDOIDA_GENERATE_GTO_D1 "re-generate the kernels of gto_d1_kit for the derivatives of the electron-repulsion integrals" OFF)
option (NIEDOIDA_USE_LIBINT "compute one- and two-electron integrals with libint instead of the built-in OS1 engine" OFF)
option (NIEDOIDA_USE_LIBXC "evaluate xc functionals with libxc instead of the built-in generated code" OFF)

list (APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Installation layout.  An installed tree can be moved anywhere: niedoida
# finds its data relative to its executable (share/niedoida), and the shared
# libraries of the dependencies that are installed with it (see the end of
# this file) in lib/niedoida, through a relative run path.  On Windows they
# go next to niedoida.exe.
set (NIEDOIDA_INSTALL_PRIVATE_LIBDIR lib/niedoida)
if (APPLE)
    set (CMAKE_INSTALL_RPATH "@loader_path/../${NIEDOIDA_INSTALL_PRIVATE_LIBDIR}")
elseif (UNIX)
    set (CMAKE_INSTALL_RPATH "$ORIGIN/../${NIEDOIDA_INSTALL_PRIVATE_LIBDIR}")
endif ()

# windows.h, which some of the dependencies' headers include, defines min
# and max as macros, which break std::min and std::max
if (WIN32)
    add_compile_definitions (NOMINMAX)
endif ()

if (${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "AppleClang")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic -Wall -Wno-unknown-pragmas -pthread -ffast-math")
    add_definitions (-DNIEDOIDA_RESTRICT=__restrict__)
    if (${CMAKE_CXX_COMPILER_ID} STREQUAL "AppleClang")
        add_definitions (-DBOOST_STACKTRACE_GNU_SOURCE_NOT_REQUIRED)
    endif ()
elseif (${MSVC})
    # /Zc:__cplusplus: without it __cplusplus is 199711L, and libint's
    # headers refuse to compile ("requires C++11 support")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /bigobj /fp:fast /Zc:__cplusplus /wd4068 /wd4244 /wd4267 /EHs")
    add_definitions (-DNIEDOIDA_RESTRICT=__restrict -D_USE_MATH_DEFINES -D_SCL_SECURE_NO_WARNINGS -DBOOST_ALL_NO_LIB)
endif ()

# Third-party dependencies.
#
# Boost, Eigen, OpenBLAS, HDF5, yaml-cpp, libdlfind and yacas are provided
# by Conan (see conanfile.py); MPI comes from the system.  Everything
# is located with find_package, so any other way of providing the packages
# (system packages, spack, a hand-made prefix on CMAKE_PREFIX_PATH) works
# too, as long as the same imported targets are defined.

find_package (MPI REQUIRED COMPONENTS CXX)
find_package (Eigen3 3.4 REQUIRED NO_MODULE)
find_package (OpenBLAS REQUIRED)
find_package (HDF5 REQUIRED COMPONENTS C)
find_package (yaml-cpp REQUIRED)
# DL-FIND (through libdlfind), the minimizer of the geometry optimization;
# only niedoida/src/geometry_minimizer_dlfind.cpp uses it
find_package (libdlfind REQUIRED)
find_package (Boost 1.74 REQUIRED CONFIG COMPONENTS
    filesystem mpi program_options regex serialization thread timer unit_test_framework)

if (NOT TARGET OpenBLAS::OpenBLAS)
    # Distribution packages ship an OpenBLASConfig.cmake that only sets
    # variables; Conan's defines the target.
    add_library (OpenBLAS::OpenBLAS INTERFACE IMPORTED)
    target_include_directories (OpenBLAS::OpenBLAS INTERFACE ${OpenBLAS_INCLUDE_DIRS})
    target_link_libraries (OpenBLAS::OpenBLAS INTERFACE ${OpenBLAS_LIBRARIES})
endif ()

# Eigen hands large products and decompositions to BLAS/LAPACK through
# LAPACKE.  Conan's OpenBLAS contains LAPACKE; distributions ship it as a
# separate library.
find_library (LAPACKE_LIBRARY lapacke)
mark_as_advanced (LAPACKE_LIBRARY)
add_library (niedoida_linear_algebra INTERFACE)
target_link_libraries (niedoida_linear_algebra INTERFACE Eigen3::Eigen OpenBLAS::OpenBLAS)
if (LAPACKE_LIBRARY)
    target_link_libraries (niedoida_linear_algebra INTERFACE ${LAPACKE_LIBRARY})
endif ()
target_compile_definitions (niedoida_linear_algebra INTERFACE EIGEN_USE_BLAS EIGEN_USE_LAPACKE)
# lapacke.h declares the complex routines with float _Complex, which MSVC
# does not have in C++; std::complex has the same layout
if (MSVC)
    target_compile_definitions (niedoida_linear_algebra INTERFACE
        "lapack_complex_float=std::complex<float>"
        "lapack_complex_double=std::complex<double>")
endif ()

# libint (optional, NIEDOIDA_USE_LIBINT).  CMake-built libint installs a
# CMake package (Libint2::cxx; the Conan recipe in conan/recipes/libint
# provides the same); installations built with autotools only ship a
# pkg-config file.  libint must be built with ERI, 3-centre and 2-centre
# ERI support, which its default configuration has.
if (NIEDOIDA_USE_LIBINT)
    find_package (Libint2 2.7 CONFIG QUIET)
    if (TARGET Libint2::cxx)
        set (NIEDOIDA_LIBINT_TARGET Libint2::cxx)
        message (STATUS "Found Libint2: ${Libint2_DIR} (found version \"${Libint2_VERSION}\")")
    else ()
        find_package (PkgConfig REQUIRED)
        pkg_check_modules (LIBINT2 REQUIRED IMPORTED_TARGET libint2>=2.7)
        set (NIEDOIDA_LIBINT_TARGET PkgConfig::LIBINT2)
    endif ()
endif ()

# libxc (optional, NIEDOIDA_USE_LIBXC).  CMake-built libxc installs a CMake
# package (Libxc::xc; the Conan recipe in conan/recipes/libxc provides the
# same); distribution packages and autotools builds only ship a pkg-config
# file.  TDDFT gradients use third derivatives, which libxc only provides
# when built with them (MAXORDER >= 3 for libxc 7, DISABLE_KXC=OFF for
# older versions, whose default is off; distribution packages usually lack
# them).  A missing order is reported when it is first needed.
if (NIEDOIDA_USE_LIBXC)
    # No version in the request: libxc's package only accepts requests
    # for its own major version.  C selects the C library in packages that
    # also contain the Fortran interfaces.
    find_package (Libxc CONFIG QUIET COMPONENTS C)
    if (TARGET Libxc::xc)
        if (Libxc_VERSION VERSION_LESS 5.1)
            message (FATAL_ERROR "libxc ${Libxc_VERSION} found in ${Libxc_DIR}; niedoida needs libxc 5.1 or newer")
        endif ()
        set (NIEDOIDA_LIBXC_TARGET Libxc::xc)
        message (STATUS "Found Libxc: ${Libxc_DIR} (found version \"${Libxc_VERSION}\")")
    else ()
        find_package (PkgConfig REQUIRED)
        pkg_check_modules (LIBXC REQUIRED IMPORTED_TARGET libxc>=5.1)
        set (NIEDOIDA_LIBXC_TARGET PkgConfig::LIBXC)
    endif ()
endif ()

if (NOT TARGET yaml-cpp::yaml-cpp)
    # yaml-cpp < 0.8 exports a non-namespaced target.
    add_library (yaml-cpp::yaml-cpp ALIAS yaml-cpp)
endif ()

if (TARGET HDF5::HDF5)
    set (NIEDOIDA_HDF5_TARGET HDF5::HDF5)
else ()
    set (NIEDOIDA_HDF5_TARGET hdf5::hdf5)
endif ()

# Library groups used by the subdirectories.
set (LA_LIBRARIES niedoida_linear_algebra ${NIEDOIDA_HDF5_TARGET})
set (MPI_LIBRARIES MPI::MPI_CXX)
set (YAML_CPP_LIBRARY yaml-cpp::yaml-cpp)
set (Boost_LIBRARIES
    Boost::headers Boost::filesystem Boost::mpi Boost::program_options
    Boost::regex Boost::serialization Boost::thread Boost::timer)
set (BOOST_TEST_LIBRARIES Boost::unit_test_framework Boost::filesystem)

# The code base uses the third-party headers everywhere without per-target
# declarations (the old build put a single include directory on the global
# path), so every target gets the usage requirements of all dependencies.
add_library (niedoida_dependencies INTERFACE)
target_link_libraries (niedoida_dependencies INTERFACE
    ${Boost_LIBRARIES} ${MPI_LIBRARIES} ${LA_LIBRARIES} ${YAML_CPP_LIBRARY})
link_libraries (niedoida_dependencies)

# yacas generates C++ sources at build time.  With Conan it comes from the
# yacas tool_requires, whose bin directory the Conan toolchain puts on
# CMAKE_PROGRAM_PATH.
find_program (YACAS yacas REQUIRED)

enable_testing()

add_subdirectory (docs)
add_subdirectory (io_kit)
add_subdirectory (misc_kit)
add_subdirectory (compat_kit)
add_subdirectory (gto_kit)
add_subdirectory (gto_d1_kit)
#add_subdirectory (gto_d2_kit)
add_subdirectory (symmetry_kit)
add_subdirectory (core_kit)
add_subdirectory (property_kit)
add_subdirectory (semi_empirical_kit)
add_subdirectory (scf_kit)
add_subdirectory (xc_kit)
add_subdirectory (grid_kit)
add_subdirectory (td_kit)
add_subdirectory (posthf_kit)
add_subdirectory (cphf_kit)
add_subdirectory (el_stat_prop_kit)
add_subdirectory (niedoida)
add_subdirectory (tests)

install (DIRECTORY data/ DESTINATION share/niedoida)
install (DIRECTORY tests/niedoida DESTINATION share/niedoida/tests FILES_MATCHING PATTERN "*.inp" PATTERN "*.py")
install (FILES COPYING.MPL2 COPYING.getLebedevSphere README.rst CHANGELOG.rst DESTINATION share/doc/niedoida)

# The shared libraries and the license files of the dependencies, collected
# by conanfile.py (CMakeToolchain sets NIEDOIDA_BUNDLE_DIR).  Without Conan
# the dependencies are the system's and nothing is bundled.
if (NIEDOIDA_BUNDLE_DIR)
    if (EXISTS "${NIEDOIDA_BUNDLE_DIR}/lib")
        install (DIRECTORY "${NIEDOIDA_BUNDLE_DIR}/lib/"
                 DESTINATION ${NIEDOIDA_INSTALL_PRIVATE_LIBDIR}
                 USE_SOURCE_PERMISSIONS)
    endif ()
    if (EXISTS "${NIEDOIDA_BUNDLE_DIR}/bin")
        install (DIRECTORY "${NIEDOIDA_BUNDLE_DIR}/bin/"
                 DESTINATION bin
                 USE_SOURCE_PERMISSIONS)
    endif ()
    if (EXISTS "${NIEDOIDA_BUNDLE_DIR}/licenses")
        install (DIRECTORY "${NIEDOIDA_BUNDLE_DIR}/licenses/"
                 DESTINATION share/doc/niedoida/third-party)
    endif ()
endif ()

include (NiedoidaPackaging)