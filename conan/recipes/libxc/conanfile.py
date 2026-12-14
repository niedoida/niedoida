# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe for libxc, the optional xc functional library of niedoida.

libxc is not on ConanCenter, so it is packaged here, built with CMake from
the release archive on GitLab.  Only the C library is built (no Fortran or
Python interfaces), with derivatives up to third order: niedoida uses
second derivatives for TDDFT and CPHF and third derivatives for TDDFT
gradients.  libxc's code for each derivative order is large, so leaving
out the fourth order saves much of the build time.

libxc is MPL-2.0, like niedoida.
"""

import os

from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy, get, rmdir

required_conan_version = ">=2.0"


class LibxcConan(ConanFile):
    name = "libxc"
    description = ("Library of exchange-correlation and kinetic energy "
                   "functionals for density-functional theory")
    license = "MPL-2.0"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "https://libxc.gitlab.io"
    topics = ("quantum-chemistry", "dft", "electronic-structure")
    package_type = "library"
    settings = "os", "arch", "compiler", "build_type"
    options = {
        "shared": [True, False],
        "fPIC": [True, False],
    }
    default_options = {
        "shared": False,
        "fPIC": True,
    }

    _sources = {
        "7.2.1": {
            "url": "https://gitlab.com/libxc/libxc/-/archive/7.2.1/libxc-7.2.1.tar.bz2",
            "sha256": "fc85672f1bc617152075732e64590fc5120526d726a4aa9b6b8489a341783455",
        },
    }

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")
        # a C library
        self.settings.rm_safe("compiler.cppstd")
        self.settings.rm_safe("compiler.libcxx")

    def layout(self):
        cmake_layout(self, src_folder="src")

    def source(self):
        src = self._sources[str(self.version)]
        get(self, src["url"], sha256=src["sha256"], strip_root=True)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.cache_variables["ENABLE_FORTRAN"] = False
        tc.cache_variables["ENABLE_PYTHON"] = False
        tc.cache_variables["ENABLE_CUDA"] = False
        # no -march=native in a package
        tc.cache_variables["ENABLE_XHOST"] = False
        tc.cache_variables["BUILD_TESTING"] = False
        # derivatives up to third order: MAXORDER from libxc 7 on, the
        # DISABLE_* switches before (each version ignores the other's)
        tc.cache_variables["MAXORDER"] = 3
        tc.cache_variables["DISABLE_VXC"] = False
        tc.cache_variables["DISABLE_FXC"] = False
        tc.cache_variables["DISABLE_KXC"] = False
        tc.cache_variables["DISABLE_LXC"] = True
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        copy(self, "COPYING", self.source_folder,
             os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install()
        # Conan generates the CMake package (Libxc::xc); share holds
        # nothing else
        for d in ("share",
                  os.path.join("lib", "cmake"),
                  os.path.join("lib", "pkgconfig")):
            rmdir(self, os.path.join(self.package_folder, d))
        # the xc-info and xc-threshold utilities are not needed
        rmdir(self, os.path.join(self.package_folder, "bin"))

    def package_info(self):
        # Same names as libxc's own CMake package, so that niedoida's
        # find_package(Libxc CONFIG COMPONENTS C) works either way.
        self.cpp_info.set_property("cmake_file_name", "Libxc")
        self.cpp_info.set_property("pkg_config_name", "libxc")

        xc = self.cpp_info.components["C"]
        xc.set_property("cmake_target_name", "Libxc::xc")
        xc.libs = ["xc"]
        if self.settings.os in ("Linux", "FreeBSD"):
            xc.system_libs = ["m"]
