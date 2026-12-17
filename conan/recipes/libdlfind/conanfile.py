# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe for libdlfind, DL-FIND with a C interface, the minimiser of
niedoida's geometry optimisation.

libdlfind is not on ConanCenter, so it is packaged here, from the release tag
on GitHub.  It is written in Fortran: building it needs a Fortran compiler
(gfortran; on Windows, Intel's ifx), and using it needs that compiler's
runtime library.  It takes BLAS and LAPACK from OpenBLAS, like Eigen.

DL-FIND and libdlfind are LGPL-3.0-or-later; libdlfind builds a shared
library only.
"""

import os
import re

from conan import ConanFile
from conan.errors import ConanException
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy, rm
from conan.tools.scm import Git

required_conan_version = ">=2.0"


class LibdlfindConan(ConanFile):
    name = "libdlfind"
    description = "DL-FIND geometry optimisation library with a C interface"
    license = "LGPL-3.0-or-later"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "https://github.com/digital-chemistry-laboratory/libdlfind"
    topics = ("geometry-optimization", "computational-chemistry")
    package_type = "shared-library"
    settings = "os", "arch", "compiler", "build_type"
    # The same OpenBLAS version and options as niedoida's conanfile.py, so
    # that `conan create` builds against the OpenBLAS binary niedoida uses
    # (and niedoida can use the libdlfind binary it makes) instead of
    # building a second, differently configured OpenBLAS
    default_options = {
        "openblas/*:build_lapack": True,
        "openblas/*:use_thread": False,
        "openblas/*:dynamic_arch": True,
    }

    # commit of each release tag, checked after the clone
    _commits = {
        "0.0.3": "f1005b40e936ba3624cbba0304fc35d772cd5a81",
    }

    def layout(self):
        cmake_layout(self, src_folder="src")

    def requirements(self):
        # the same OpenBLAS as niedoida's conanfile.py
        if self.settings.os == "Windows":
            self.requires("openblas/0.3.34")
        else:
            self.requires("openblas/0.3.30")

    def package_id(self):
        # Fortran: the C++ standard and library do not matter
        self.info.settings.rm_safe("compiler.cppstd")
        self.info.settings.rm_safe("compiler.libcxx")

    def source(self):
        git = Git(self)
        git.clone(
            url="https://github.com/digital-chemistry-laboratory/libdlfind.git",
            target=".",
            args=["--branch", f"v{self.version}", "--depth", "1"],
        )
        commit = git.get_commit()
        expected = self._commits.get(str(self.version))
        if expected and commit != expected:
            raise ConanException(
                f"libdlfind v{self.version} is commit {commit}, expected {expected}")

    def generate(self):
        tc = CMakeToolchain(self)
        # FindBLAS and FindLAPACK search the dependencies' library folders,
        # which the toolchain adds to CMAKE_LIBRARY_PATH
        tc.cache_variables["BLA_VENDOR"] = "OpenBLAS"
        if self.settings.os == "Windows":
            # Intel Fortran on Windows names external procedures in upper
            # case without a trailing underscore (SGEMM), while OpenBLAS's
            # BLAS and LAPACK are sgemm_ and so on, as everywhere else.  The
            # names of libdlfind's C interface (BIND(C)) are not affected.
            # The run-time library is given here as well: CMake's checks in
            # FindLAPACK linked with the static C run-time library, in which
            # OpenBLAS (built for the DLL one) did not find cabsf, conjf and
            # cimagf, so LAPACK was not found.
            libs = "/libs:dll" if self.settings.compiler.runtime == "dynamic" else "/libs:static"
            tc.variables["CMAKE_Fortran_FLAGS_INIT"] = \
                f"/names:lowercase /assume:underscore {libs} /threads"
            # a DLL exports nothing unless told to; libdlfind's CMakeLists
            # does it only for its Python package
            tc.cache_variables["CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS"] = True
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        # libdlfind's CMakeLists returns quietly, building nothing, when
        # find_dependency() does not find BLAS or LAPACK; the reason is in
        # CMake's log of its checks
        if not any(f.startswith(("dlfind.", "libdlfind."))
                   for f in os.listdir(self.build_folder)):
            log = os.path.join(self.build_folder, "CMakeFiles", "CMakeConfigureLog.yaml")
            if os.path.exists(log):
                with open(log, errors="replace") as f:
                    errors = [line.rstrip() for line in f
                              if re.search(r"error|unresolved|undefined", line, re.I)]
                self.output.error("\n".join(errors[-80:]))
            raise ConanException(
                "libdlfind built no library: CMake did not find BLAS or LAPACK")

    def package(self):
        copy(self, "COPYING*", self.source_folder,
             os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install()
        lib = os.path.join(self.package_folder, "lib")
        if self.settings.os == "Windows":
            # the DLL belongs next to the executables, where Conan (and
            # niedoida's packaging) look for it; libdlfind installs it to lib
            copy(self, "*.dll", lib, os.path.join(self.package_folder, "bin"))
            rm(self, "*.dll", lib)

    def package_info(self):
        self.cpp_info.set_property("cmake_file_name", "libdlfind")
        self.cpp_info.set_property("cmake_target_name", "libdlfind::libdlfind")
        self.cpp_info.libs = ["dlfind"]
