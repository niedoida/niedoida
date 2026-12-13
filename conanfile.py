# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe that provides niedoida's third-party dependencies.

Provided by Conan:  Boost (including Boost.MPI), Armadillo (with OpenBLAS
for BLAS/LAPACK and HDF5), HDF5, yaml-cpp, and yacas (a build tool, from
the local recipe in conan/recipes/yacas).

Taken from the system:  MPI and PETSc.  ConanCenter has no PETSc package,
and its Boost recipe builds Boost.MPI against whatever MPI it finds on the
machine, so both must come from the same system MPI installation.  See
README.rst for the packages to install.

Typical use:

    conan create conan/recipes/yacas --version 1.8.0 -s compiler.cppstd=23
    conan install . --build=missing -s build_type=Release -s compiler.cppstd=23
    cmake --preset conan-release
    cmake --build --preset conan-release
"""

from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout


class NiedoidaConan(ConanFile):
    name = "niedoida"
    version = "18.10"
    license = "MPL-2.0"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "http://www.niedoida.org"
    description = "General-purpose quantum-chemical and microelectrostatic package"
    package_type = "application"
    settings = "os", "arch", "compiler", "build_type"

    default_options = {
        # Boost.MPI is used throughout; it is built against the system MPI.
        "boost/*:without_mpi": False,
        "boost/*:without_python": True,
        "boost/*:without_graph_parallel": True,
        # Armadillo gets BLAS and LAPACK from OpenBLAS, as the old
        # external_packages build did.
        "armadillo/*:use_blas": "openblas",
        "armadillo/*:use_lapack": "openblas",
        "armadillo/*:use_hdf5": True,
        "openblas/*:build_lapack": True,
        "openblas/*:use_thread": False,
        "openblas/*:dynamic_arch": True,
    }

    def validate(self):
        # niedoida is C++23; building the dependencies with the same standard
        # keeps the ABI of header-heavy libraries (Boost, Armadillo)
        # consistent.
        check_min_cppstd(self, 23)

    def layout(self):
        cmake_layout(self)

    def requirements(self):
        self.requires("boost/1.86.0")
        self.requires("armadillo/12.6.4")
        self.requires("hdf5/1.14.6")
        self.requires("yaml-cpp/0.8.0")

    def build_requirements(self):
        self.tool_requires("yacas/1.8.0")

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()
