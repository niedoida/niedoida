# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Conan recipe for libint, the optional integral library of niedoida.

libint is not on ConanCenter, so it is packaged here.  The package is built
from the pre-generated library ("export tarball") published with each libint
release; the default configuration of the release tarballs covers what
niedoida needs: one-electron integrals, four-centre ERIs and the two- and
three-centre ERIs of density fitting, up to l = 6 (i functions).

Generating a library with other limits takes libint's own compiler and is
out of scope here; such a library can still be used by putting its install
prefix on CMAKE_PREFIX_PATH instead of using this recipe.

The library is LGPL-3.0 (the code generator, which is not used here, is
GPL-3.0).  niedoida (MPL-2.0) links to it like to any other LGPL library.

Building takes a while (thousands of generated sources); with
``conan create`` it happens only once per configuration.
"""

import os
import tarfile

from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout
from conan.tools.files import copy, download, rmdir

required_conan_version = ">=2.0"


class LibintConan(ConanFile):
    name = "libint"
    description = ("High-performance library for computing Gaussian integrals "
                   "in quantum mechanics")
    license = "LGPL-3.0-only"
    url = "https://github.com/grzegorzmazur/niedoida"
    homepage = "https://github.com/evaleev/libint"
    topics = ("quantum-chemistry", "gaussian-integrals", "electronic-structure")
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

    # release tarballs with the pre-generated library
    _sources = {
        "2.12.0": {
            "url": "https://github.com/evaleev/libint/releases/download/v2.12.0/libint-2.12.0.tgz",
            "sha256": "cab70d20387b37113f7e0f90d341e693c3b42191dfc6273a1de8753b8d3375af",
        },
    }

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

    def layout(self):
        cmake_layout(self, src_folder="src")

    def requirements(self):
        # the C++ interface (libint2.hpp) uses Eigen in its public headers
        self.requires("eigen/3.4.0", transitive_headers=True)

    def validate(self):
        if self.settings.compiler.get_safe("cppstd"):
            check_min_cppstd(self, 11)

    def source(self):
        src = self._sources[str(self.version)]
        tarball = os.path.basename(src["url"])
        download(self, src["url"], tarball, sha256=src["sha256"])
        # The tarball has basis set files named like 6-31g*.g94, which
        # cannot be created on Windows, so they are left out there.  libint
        # also ships them under the names its BasisSet looks them up by
        # (6-31gs.g94 and so on), so nothing is lost.
        invalid = set('*?"<>|:') if os.name == "nt" else set()
        with tarfile.open(tarball) as tar:
            members = []
            for member in tar.getmembers():
                # strip the top directory (libint-<version>/)
                _, sep, name = member.name.partition("/")
                if not sep or not name or invalid & set(name):
                    continue
                member.name = name
                members.append(member)
            tar.extractall(members=members, filter="data")
        os.remove(tarball)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.cache_variables["LIBINT2_REQUIRE_CXX_API"] = True
        tc.cache_variables["LIBINT2_ENABLE_FORTRAN"] = False
        tc.cache_variables["LIBINT2_ENABLE_MPFR"] = False
        tc.cache_variables["LIBINT2_PYTHON"] = False
        tc.cache_variables["LIBINT2_BUILD_SHARED_AND_STATIC_LIBS"] = False
        # Boost.Preprocessor: use the copy bundled with libint (installed
        # under include/libint2/boost), so the package does not depend on
        # the Boost version the consumer uses
        tc.cache_variables["LIBINT2_USE_BUNDLED_BOOST"] = True
        # niedoida's function ordering: m = -l, ..., l
        tc.cache_variables["LIBINT2_SHGAUSS_ORDERING"] = "standard"
        tc.cache_variables["BUILD_TESTING"] = False
        tc.generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build(target="libint2")

    def package(self):
        for f in ("COPYING", "COPYING.LESSER", "LICENSE"):
            copy(self, f, self.source_folder,
                 os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install()
        # Conan generates the CMake package (Libint2::cxx etc.)
        rmdir(self, os.path.join(self.package_folder, "lib", "cmake"))
        rmdir(self, os.path.join(self.package_folder, "lib", "pkgconfig"))
        rmdir(self, os.path.join(self.package_folder, "share", "libint",
                                 str(self.version), "doc"))

    def package_info(self):
        # Same names as libint's own CMake package, so that niedoida's
        # find_package(Libint2 CONFIG) works either way.
        self.cpp_info.set_property("cmake_file_name", "Libint2")
        self.cpp_info.set_property("pkg_config_name", "libint2")

        int2 = self.cpp_info.components["int2"]
        int2.set_property("cmake_target_name", "Libint2::int2")
        int2.libs = ["int2"]
        int2.includedirs = ["include", os.path.join("include", "libint2")]
        if self.settings.os in ("Linux", "FreeBSD"):
            int2.system_libs = ["m"]
        if self.settings.os == "Windows":
            int2.defines = ["_USE_MATH_DEFINES"]

        cxx = self.cpp_info.components["cxx"]
        cxx.set_property("cmake_target_name", "Libint2::cxx")
        cxx.requires = ["int2", "eigen::eigen"]
        cxx.includedirs = []
        cxx.libdirs = []
        cxx.bindirs = []
        # libint2::BasisSet (not used by niedoida) finds the basis set
        # files shipped in share/libint/<version>/basis through the
        # LIBINT_DATA_PATH environment variable
        self.runenv_info.define_path(
            "LIBINT_DATA_PATH",
            os.path.join(self.package_folder, "share", "libint",
                         str(self.version)))
