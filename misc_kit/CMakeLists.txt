# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

set (HDRS
	include/misc_kit/linear_algebra.hpp
	include/misc_kit/blackbox.hpp
	include/misc_kit/blas_buffers.hpp
	include/misc_kit/dispatcher.hpp
	include/misc_kit/is_finite.hpp
	include/misc_kit/subspace_linear_solver.hpp
	include/misc_kit/misc_utils.hpp
	include/misc_kit/phys_consts.hpp
	include/misc_kit/quadratures.hpp
	include/misc_kit/special_functions.hpp
	include/misc_kit/threadpool.hpp)

set (SRCS
	src/linear_algebra.cpp
	src/blas_buffers.cpp
	src/davidson_diagonalize.cpp
	src/davidson_rpa.cpp
	src/boys.cpp
	src/gauss_chebyshev_0_quadrature.cpp
	src/gauss_legendre_quadrature.cpp
	src/is_finite.cpp
	src/subspace_linear_solver.cpp
	src/lambert_w.cpp
	src/simple_quadrature.cpp
	src/static_dispatcher.cpp
	src/threadpool.cpp
	src/trivial_dispatcher.cpp)

if (WIN32)
	set (SRCS ${SRCS} src/dispatcher.cpp)
else ()
	set (SRCS ${SRCS} src/dispatcher.cpp src/dynamic_dispatcher.cpp src/dynamic_cache_dispatcher.cpp)
endif ()

add_library (misc_kit ${SRCS} ${HDRS})

target_include_directories (misc_kit PUBLIC include)
target_link_libraries (misc_kit io_kit)

# with -ffast-math the compiler may assume that every number is finite
if (MSVC)
	set_source_files_properties (src/is_finite.cpp PROPERTIES
		COMPILE_OPTIONS /fp:precise)
else ()
	set_source_files_properties (src/is_finite.cpp PROPERTIES
		COMPILE_OPTIONS -fno-fast-math)
endif ()

# blas_buffers.cpp calls two functions of OpenBLAS that are not in its headers;
# shared libraries may not export them.  Conan's targets have their libraries
# only in the configuration they were made for.
include (CheckCXXSourceCompiles)
if (CMAKE_BUILD_TYPE)
	set (CMAKE_TRY_COMPILE_CONFIGURATION ${CMAKE_BUILD_TYPE})
else ()
	set (CMAKE_TRY_COMPILE_CONFIGURATION Release)
endif ()
set (CMAKE_REQUIRED_LIBRARIES OpenBLAS::OpenBLAS)
check_cxx_source_compiles ("
extern \"C\" { void* blas_memory_alloc (int); void blas_memory_free (void*); }
int main () { blas_memory_free (blas_memory_alloc (0)); }
" NIEDOIDA_OPENBLAS_BUFFERS)
unset (CMAKE_REQUIRED_LIBRARIES)
unset (CMAKE_TRY_COMPILE_CONFIGURATION)
if (NIEDOIDA_OPENBLAS_BUFFERS)
	set_source_files_properties (src/blas_buffers.cpp PROPERTIES
		COMPILE_DEFINITIONS NIEDOIDA_HAS_OPENBLAS_BUFFERS)
else ()
	message (WARNING
		"This OpenBLAS does not let niedoida allocate its buffers: "
		"a calculation that runs out of address space may hang.")
endif ()
enable_testing ()
add_subdirectory (test)
