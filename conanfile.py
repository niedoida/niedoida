# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe that provides niedoida's third-party dependencies.

Provided by Conan:  Boost (including Boost.MPI), Eigen, OpenBLAS (BLAS,
LAPACK and LAPACKE for Eigen), HDF5, yaml-cpp, libdlfind (DL-FIND, the
geometry optimizer, from the local recipe in conan/recipes/libdlfind; building
it needs a Fortran compiler), and yacas (a build tool, from the local recipe
in conan/recipes/yacas).  With ``-o with_libint=True`` also
libint (from the local recipe in conan/recipes/libint), and the build is
configured with NIEDOIDA_USE_LIBINT=ON; likewise ``-o with_libxc=True`` adds
libxc (conan/recipes/libxc) and NIEDOIDA_USE_LIBXC=ON.

Taken from the system:  MPI.  ConanCenter's Boost recipe builds Boost.MPI
against whatever MPI it finds on the machine.  See README.rst for the
packages to install.

Typical use:

    conan create conan/recipes/yacas --version 26.12.0 -s compiler.cppstd=23
    conan create conan/recipes/libdlfind --version 0.0.3 -s compiler.cppstd=23
    conan create conan/recipes/libint --version 2.12.0 -s compiler.cppstd=23  # only for with_libint
    conan create conan/recipes/libxc --version 7.2.1                          # only for with_libxc
    conan install . --build=missing -s build_type=Release -s compiler.cppstd=23 [-o with_libint=True] [-o with_libxc=True]
    cmake --preset conan-release
    cmake --build --preset conan-release
"""

import os
import re

from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout
from conan.tools.files import copy, load


class NiedoidaConan(ConanFile):
    name = "niedoida"
    license = "MPL-2.0"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "http://www.niedoida.org"
    description = "General-purpose quantum-chemical and microelectrostatic package"
    package_type = "application"
    settings = "os", "arch", "compiler", "build_type"

    options = {
        # compute integrals with libint instead of the built-in OS1 engine
        "with_libint": [True, False],
        # evaluate xc functionals with libxc instead of the built-in code
        "with_libxc": [True, False],
    }

    default_options = {
        "with_libint": False,
        "with_libxc": False,
        # Boost.MPI is used throughout; it is built against the system MPI.
        "boost/*:without_mpi": False,
        "boost/*:without_python": True,
        "boost/*:without_graph_parallel": True,
        # Eigen dispatches dense kernels to OpenBLAS (BLAS + LAPACKE).
        "openblas/*:build_lapack": True,
        "openblas/*:use_thread": False,
        "openblas/*:dynamic_arch": True,
    }

    def set_version(self):
        # The version is written once, in the project() call of
        # CMakeLists.txt (YY.MM.S: year, month, serial number in the month).
        if self.version:
            return
        cmakelists = load(self, os.path.join(self.recipe_folder, "CMakeLists.txt"))
        m = re.search(r"project\s*\(\s*NIEDOIDA\s+VERSION\s+([0-9.]+)", cmakelists)
        self.version = m.group(1)

    def validate(self):
        # niedoida is C++23; building the dependencies with the same standard
        # keeps the ABI of header-heavy libraries (Boost, Eigen)
        # consistent.
        check_min_cppstd(self, 23)

    def layout(self):
        cmake_layout(self)

    def requirements(self):
        self.requires("boost/1.86.0")
        self.requires("eigen/3.4.0")
        # On Windows OpenBLAS's LAPACK is its C translation, whose complex
        # routines are wrong when built with an MSVC-compatible compiler, up
        # to 0.3.34 at least, and its AVX-512 GEMM kernels for LLVM overrun
        # a buffer; conan/recipes/openblas (`conan export` it first) is
        # 0.3.34 with the upstream fixes, ConanCenter stops at 0.3.30
        if self.settings.os == "Windows":
            self.requires("openblas/0.3.34")
        else:
            self.requires("openblas/0.3.30")
        self.requires("hdf5/1.14.6")
        self.requires("yaml-cpp/0.8.0")
        self.requires("libdlfind/0.0.3")
        if self.options.with_libint:
            self.requires("libint/2.12.0")
        if self.options.with_libxc:
            self.requires("libxc/7.2.1")

    def build_requirements(self):
        self.tool_requires("yacas/26.12.0")

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.cache_variables["NIEDOIDA_USE_LIBINT"] = bool(self.options.with_libint)
        tc.cache_variables["NIEDOIDA_USE_LIBXC"] = bool(self.options.with_libxc)
        tc.cache_variables["NIEDOIDA_BUNDLE_DIR"] = self._collect_bundle().replace("\\", "/")
        tc.generate()

    def _collect_bundle(self):
        """Collect what an installation of niedoida needs from the
        dependencies: their shared libraries (DL-FIND's, and libint's or
        libxc's if built shared), installed next to niedoida, and their
        license files.  CMakeLists.txt installs the bundle."""
        bundle = os.path.join(self.generators_folder, "bundle")
        for dep in self.dependencies.host.values():
            if not dep.package_folder:
                continue
            copy(self, "*", os.path.join(dep.package_folder, "licenses"),
                 os.path.join(bundle, "licenses", dep.ref.name))
            if dep.package_type != "shared-library" and not dep.options.get_safe("shared"):
                continue
            cpp_info = dep.cpp_info.aggregated_components()
            for d in cpp_info.libdirs:
                copy(self, "*.so*", d, os.path.join(bundle, "lib"), keep_path=False)
                copy(self, "*.dylib", d, os.path.join(bundle, "lib"), keep_path=False)
            for d in cpp_info.bindirs:
                copy(self, "*.dll", d, os.path.join(bundle, "bin"), keep_path=False)
        return bundle

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()
