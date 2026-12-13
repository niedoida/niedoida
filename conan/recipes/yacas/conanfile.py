# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe for yacas, used by niedoida as a build tool.

niedoida's build runs ``yacas`` to generate C++ sources for the xc
functionals and the GTO value engine.  yacas is not on ConanCenter, so it
is packaged here.  Only the text console is built; the GUI and the Jupyter
kernel are switched off.
"""

import os

from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy, rmdir
from conan.tools.scm import Git

required_conan_version = ">=2.0"


class YacasConan(ConanFile):
    name = "yacas"
    description = "Yet Another Computer Algebra System"
    license = "LGPL-2.1-or-later"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "https://www.yacas.org"
    topics = ("computer-algebra", "cas", "code-generation")
    package_type = "application"
    settings = "os", "arch", "compiler", "build_type"

    def layout(self):
        cmake_layout(self, src_folder="src")

    def validate(self):
        if self.settings.compiler.get_safe("cppstd"):
            check_min_cppstd(self, 17)

    def source(self):
        git = Git(self)
        git.clone(
            url="https://github.com/grzegorzmazur/yacas.git",
            target=".",
            args=["--branch", f"v{self.version}", "--depth", "1"],
        )

    def generate(self):
        tc = CMakeToolchain(self)
        tc.cache_variables["ENABLE_CYACAS_CONSOLE"] = True
        tc.cache_variables["ENABLE_CYACAS_GUI"] = False
        tc.cache_variables["ENABLE_CYACAS_KERNEL"] = False
        tc.cache_variables["ENABLE_CYACAS_XEUS"] = False
        tc.cache_variables["ENABLE_CYACAS_UNIT_TESTS"] = False
        tc.cache_variables["ENABLE_CYACAS_BENCHMARKS"] = False
        tc.cache_variables["ENABLE_JYACAS"] = False
        tc.cache_variables["ENABLE_DOCS"] = False
        tc.cache_variables["BUILD_TESTING"] = False
        tc.cache_variables["BUILD_SHARED_LIBS"] = False
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build(target="yacas")

    def package(self):
        copy(self, "COPYING", self.source_folder,
             os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install(component="app")
        rmdir(self, os.path.join(self.package_folder, "share", "man"))
        rmdir(self, os.path.join(self.package_folder, "share", "yacas", "tests"))

    def package_info(self):
        # yacas is a tool: nothing to link against.  It locates its scripts
        # relative to its own executable (<prefix>/share/yacas/scripts), so
        # the package can be relocated freely.
        self.cpp_info.includedirs = []
        self.cpp_info.libdirs = []
        self.cpp_info.bindirs = ["bin"]
