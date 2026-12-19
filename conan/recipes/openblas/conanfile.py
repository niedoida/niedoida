# The ConanCenter recipe for OpenBLAS (conan-center-index, recipes/openblas/
# all/conanfile.py, as published with openblas/0.3.30), with the sources of
# OpenBLAS 0.3.34 in conandata.yml and two additions: source() applies
# OpenBLAS PR 6286 (_fix_msvc_complex_helpers below) and the upstream fixes
# in patches/ (listed in conandata.yml), all merged after 0.3.34.
#
# ConanCenter has OpenBLAS only up to 0.3.30.  Without a Fortran compiler
# (as on Windows here) OpenBLAS builds LAPACK from its C translation, where
# every file carries its own copies of a few complex helpers, with separate
# versions for _MSC_VER (cl, clang-cl).  Several MSVC versions are wrong:
# up to 0.3.30 zdotc_ multiplied real by real and imaginary by imaginary
# parts (fixed in 0.3.31), and up to 0.3.34 zpow_ui does the same, which
# breaks the shifts in ZLAHQR, so that ZGEEV fails on matrices with complex
# eigenvalues (zdotu_ and cdotu_ are wrong too).  That stopped niedoida's
# symmetry analysis on Windows.  PR 6286 (merged after 0.3.34) replaces the
# MSVC versions of all six helpers in every file by one correct version;
# msvc_complex_helpers.c holds that version, and source() puts it in place,
# which on the PR's base commit gives exactly the PR's tree.  niedoida uses
# this OpenBLAS on Windows only (see its conanfile.py).
#
# The patches fix what else breaks a Windows build made with clang-cl and
# called from MSVC-built code (as niedoida's is): the AVX-512 GEMM kernels
# that OpenBLAS uses with LLVM on Windows (on SkylakeX, Cooperlake and
# SapphireRapids, i.e. on any CPU with AVX-512, AMD's Zen 4 and 5 included)
# overran a stack buffer whenever K exceeded 341, giving wrong products
# and then crashes; the larger GEMM blocking for AMD's Zen 4/5 servers was
# applied to kernels with smaller buffers too; and DNRM2/DZNRM2 summed in
# the caller's x87 precision, which is 53 bits in MSVC-built programs, so
# that LAPACK's SVDs failed to converge.  patches/ has the upstream changes
# unaltered (the three for the blocking as one diff); the threading fixes
# merged with them are left out, since niedoida builds OpenBLAS without
# threads.
#
# Copyright (c) 2019 Conan.io
#
# Permission is hereby granted, free of charge, to any person obtaining a
# copy of this software and associated documentation files (the "Software"),
# to deal in the Software without restriction, including without limitation
# the rights to use, copy, modify, merge, publish, distribute, sublicense,
# and/or sell copies of the Software, and to permit persons to whom the
# Software is furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
# FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
# DEALINGS IN THE SOFTWARE.

from conan import ConanFile
from conan.errors import ConanException, ConanInvalidConfiguration
from conan.tools.apple import fix_apple_shared_install_name
from conan.tools.build import cross_building
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import apply_conandata_patches, copy, export_conandata_patches, get, rmdir
from conan.tools.microsoft import is_msvc_static_runtime, is_msvc
from conan.tools.scm import Version
import os
import re


required_conan_version = ">=2.1"

# Maps Conan's settings.arch to the corresponding OpenBLAS TARGET:
conan_arch_to_openblas_target = {
    "x86": "SANDYBRIDGE",  # Sandy bridge was discontinued in September of 2013,
    "x86_64": "SANDYBRIDGE",  # supporting older CPUs is a performance trade-off
    "ppc32be": None,  # TODO: OpenBLAS has POWER4, POWER5, POWER6, POWER7,
    "ppc32": None,  #         POWER8, POWER9, POWER10, PPCG4, PPC970, PPC970MP,
    "ppc64le": None,  #       PPC440, PPC440FP2, CELL
    "ppc64": None,
    "armv4": None,  # Not supported by OpenBLAS
    "armv4i": None,  # Not supported by OpenBLAS
    "armv5el": "ARMV5",
    "armv5hf": "ARMV5",
    "armv6": "ARMV6",
    "armv7": "ARMV7",
    "armv7hf": "ARMV7",
    "armv7s": "ARMV7",
    "armv7k": "ARMV7",
    "armv8": "ARMV8",
    "armv8_32": "ARMV7",  # No 32-bit ARMv8 TARGET in OpenBLAS
    "armv8.3": "ARMV8",
    "arm64ec": "ARMV8",
    "sparc": None,  # TODO: OpenBLAS has SPARC, SPARCV7
    "sparcv9": None,
    "mips": None,  # TODO: OpenBLAS has P5600, MIPS1004K and MIPS24K
    "mips64": "MIPS64_GENERIC",
    "avr": None,  # Not supported by OpenBLAS
    "s390": None,  # Not supported by OpenBLAS
    "s390x": None,  # Not supported by OpenBLAS
    "asm.js": "GENERIC",  # TODO: ?
    "wasm": "GENERIC",  # TODO: ?
    "sh4le": None,  # Not supported by OpenBLAS
    "e2k-v2": "E2K",
    "e2k-v3": "E2K",
    "e2k-v4": "E2K",
    "e2k-v5": "E2K",
    "e2k-v6": "E2K",
    "e2k-v7": "E2K",
    "riscv64": "RISCV64_GENERIC",
    "riscv32": None,  # Not supported by OpenBLAS
    "xtensalx6": None,  # Not supported by OpenBLAS
    "xtensalx106": None,  # Not supported by OpenBLAS
    "xtensalx7": None,  # Not supported by OpenBLAS
}

# Taken from OpenBLAS TargetList.txt
available_openblas_targets = ["P2", "KATMAI", "COPPERMINE", "NORTHWOOD", "PRESCOTT", "BANIAS", "YONAH", "CORE2", "PENRYN", "DUNNINGTON", "NEHALEM", "SANDYBRIDGE", "HASWELL", "SKYLAKEX", "ATOM", "COOPERLAKE", "SAPPHIRERAPIDS", "ATHLON", "OPTERON", "OPTERON_SSE3", "BARCELONA", "SHANGHAI", "ISTANBUL", "BOBCAT", "BULLDOZER", "PILEDRIVER", "STEAMROLLER", "EXCAVATOR", "ZEN", "SSE_GENERIC", "VIAC3", "NANO", "POWER4", "POWER5", "POWER6", "POWER7", "POWER8", "POWER9", "POWER10", "PPCG4", "PPC970", "PPC970MP", "PPC440", "PPC440FP2", "CELL", "P5600", "MIPS1004K", "MIPS24K", "MIPS64_GENERIC", "SICORTEX", "LOONGSON3A", "LOONGSON3B", "I6400", "P6600", "I6500", "ITANIUM2", "SPARC", "SPARCV7", "CORTEXA15", "CORTEXA9", "ARMV7", "ARMV6", "ARMV5", "ARMV8", "CORTEXA53", "CORTEXA57", "CORTEXA72", "CORTEXA73", "CORTEXA76", "CORTEXA510", "CORTEXA710", "CORTEXX1", "CORTEXX2", "NEOVERSEN1", "NEOVERSEV1", "NEOVERSEN2", "CORTEXA55", "EMAG8180", "FALKOR", "THUNDERX", "THUNDERX2T99", "TSV110", "THUNDERX3T110", "VORTEX", "A64FX", "ARMV8SVE", "FT2000", "ZARCH_GENERIC", "Z13", "Z14", "RISCV64_GENERIC", "RISCV64_ZVL128B", "C910V", "x280", "RISCV64_ZVL256B", "LOONGSONGENERIC", "LOONGSON3R5", "LOONGSON2K1000", "E2K", "EV4", "EV5", "EV6", "CSKY", "CK860FV"]


class OpenblasConan(ConanFile):
    name = "openblas"
    description = "An optimized BLAS library based on GotoBLAS2 1.13 BSD version"
    license = "BSD-3-Clause"
    url = "https://github.com/conan-io/conan-center-index"
    homepage = "https://www.openblas.net"
    topics = ("blas", "lapack")
    package_type = "library"
    exports = ["msvc_complex_helpers.c"]
    settings = "os", "arch", "compiler", "build_type"
    options = {
        "shared": [True, False],
        "fPIC": [True, False],
        "build_lapack": [True, False],
        "build_relapack": [True, False],
        "use_thread": [True, False],
        "use_locking": [True, False],
        "dynamic_arch": [True, False],
        "target": [None] + available_openblas_targets
    }
    default_options = {
        "shared": False,
        "fPIC": True,
        "build_lapack": True,
        "build_relapack": False,
        "use_thread": True,
        "use_locking": True,
        "dynamic_arch": False,
        "target": None,
    }
    options_description = {
        "build_lapack": "Build LAPACK and LAPACKE",
        "build_relapack": "Build with ReLAPACK (recursive implementation of several LAPACK functions on top of standard LAPACK)",
        "use_thread": "Enable threads support",
        "use_locking": "Use locks even in single-threaded builds to make them callable from multiple threads",
        "dynamic_arch": "Include support for multiple CPU targets, with automatic selection at runtime (x86/x86_64, aarch64 or ppc only)",
        "target": "OpenBLAS TARGET variable (see TargetList.txt)",
    }
    short_paths = True

    @property
    def _fortran_compiler(self):
        comp_exe = self.conf.get("tools.build:compiler_executables")
        if comp_exe and "fortran" in comp_exe:
            return comp_exe["fortran"]
        return None

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

        self.settings.rm_safe("compiler.cppstd")
        self.settings.rm_safe("compiler.libcxx")

        # When cross-compiling, OpenBLAS requires explicitly setting TARGET
        if cross_building(self, skip_x64_x86=True) and not self.options.target:
            # Try inferring the target from settings.arch
            target = conan_arch_to_openblas_target.get(str(self.settings.arch))
            if target:
                self.output.warning(f'Setting OpenBLAS TARGET={target} based on settings.arch. This may result in suboptimal performance. Set the "{self.name}/*:target=XXX" option to silence this warning.')
                self.options.target = target

    def build_requirements(self):
        if Version(self.version) >= "0.3.29":
            self.tool_requires("cmake/[>=3.16 <4]")

    def validate(self):
        if self.options.build_relapack:
            if not self.options.build_lapack:
                raise ConanInvalidConfiguration(f'"{self.name}/*:build_relapack=True" option requires "{self.name}/*:build_lapack=True"')
            if self.settings.compiler not in ["gcc", "clang"]:
                # ld: unknown option: --allow-multiple-definition on apple-clang
                raise ConanInvalidConfiguration(f'"{self.name}/*:build_relapack=True" option is only supported for GCC and Clang')

    def validate_build(self):
        # If we're cross-compiling, and the user didn't provide the target, and
        # we couldn't infer the target from settings.arch, fail
        if cross_building(self, skip_x64_x86=True) and not self.options.target:
            raise ConanInvalidConfiguration(f'Could not determine OpenBLAS TARGET. Please set the "{self.name}/*:target=XXX" option.')

    def export_sources(self):
        export_conandata_patches(self)

    def source(self):
        get(self, **self.conan_data["sources"][self.version], strip_root=True)
        apply_conandata_patches(self)
        self._fix_msvc_complex_helpers()

    def _fix_msvc_complex_helpers(self):
        # OpenBLAS PR 6286, see the top of this file.  Only _MSC_VER branches
        # change, so builds with other compilers get the same code as before.
        # Text mode: a Windows checkout may have given the file CRLF endings.
        with open(os.path.join(self.recipe_folder, "msvc_complex_helpers.c")) as f:
            parts = re.split(r"^//// (\w+)\n", f.read(), flags=re.M)
        fixed = {parts[i]: parts[i + 1] for i in range(1, len(parts), 2)}

        def msvc_branch(helper):
            if helper.endswith("pow_ui"):
                result = "_Fcomplex" if helper[0] == "c" else "_Dcomplex"
                return re.compile(r"#ifdef _MSC_VER\nstatic " + result + " " + helper
                                  + r"\(.*?\n#else\n", re.S)
            t = "complex" if helper[0] == "c" else "doublecomplex"
            return re.compile(r"static inline void " + helper + r"\(" + t + r" \*z, integer \*n_, "
                              + t + r" \*x, integer \*incx_, " + t + r" \*y, integer \*incy_\) \{\n"
                              r"\tinteger n = \*n_, incx = \*incx_, incy = \*incy_, i;\n"
                              r"#ifdef _MSC_VER\n.*?\n#else\n", re.S)

        patterns = {helper: msvc_branch(helper) for helper in fixed}
        found = 0
        for sub in ("SRC", "INSTALL"):
            folder = os.path.join(self.source_folder, "lapack-netlib", sub)
            for name in sorted(os.listdir(folder)):
                if not name.endswith(".c"):
                    continue
                path = os.path.join(folder, name)
                with open(path, encoding="latin-1", newline="") as f:
                    text = f.read()
                new = text
                for helper, pattern in patterns.items():
                    new, n = pattern.subn(lambda m, h=helper: fixed[h], new)
                    found += n
                if new != text:
                    with open(path, "w", encoding="latin-1", newline="") as f:
                        f.write(new)
        if len(fixed) != 6 or found == 0:
            raise ConanException("OpenBLAS: the MSVC complex helpers of the C LAPACK were not found")
        self.output.info(f"replaced {found} MSVC complex helpers in the C LAPACK (OpenBLAS PR 6286)")

    def layout(self):
        cmake_layout(self, src_folder="src")

    def generate(self):
        tc = CMakeToolchain(self)
        tc.variables["BUILD_STATIC_LIBS"] = not self.options.shared
        tc.variables["BUILD_SHARED_LIBS"] = self.options.shared
        tc.variables["BUILD_TESTING"] = False

        tc.variables["NOFORTRAN"] = not self.options.build_lapack
        # This checks explicit user-specified fortran compiler
        if self.options.build_lapack and not self._fortran_compiler:
            tc.variables["C_LAPACK"] = True
            tc.variables["NOFORTRAN"] = True
            self.output.info("Building LAPACK without a Fortran compiler")

        tc.variables["BUILD_WITHOUT_LAPACK"] = not self.options.build_lapack
        tc.variables["BUILD_RELAPACK"] = self.options.build_relapack

        tc.variables["DYNAMIC_ARCH"] = self.options.dynamic_arch
        tc.variables["USE_THREAD"] = self.options.use_thread
        tc.variables["USE_LOCKING"] = self.options.use_locking

        tc.variables["MSVC_STATIC_CRT"] = is_msvc_static_runtime(self)

        # This is a workaround to add the libm dependency on linux,
        # which is required to successfully compile on older gcc versions.
        tc.variables["ANDROID"] = self.settings.os in ["Linux", "Android"]

        if self.options.target:
            tc.cache_variables["TARGET"] = self.options.target

        tc.cache_variables["CMAKE_POLICY_DEFAULT_CMP0077"] = "NEW"
        if Version(self.version) < "0.3.29": # pylint: disable=conan-condition-evals-to-constant
            tc.cache_variables["CMAKE_POLICY_VERSION_MINIMUM"] = "3.5" # CMake 4 support
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        copy(self, "LICENSE", self.source_folder, os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install()
        rmdir(self, os.path.join(self.package_folder, "lib", "cmake"))
        rmdir(self, os.path.join(self.package_folder, "lib", "pkgconfig"))
        rmdir(self, os.path.join(self.package_folder, "share"))
        fix_apple_shared_install_name(self)

    @property
    def _lib_name(self):
        if self.options.shared and self.settings.build_type == "Debug" and not is_msvc(self):
            return "openblas_d"
        return "openblas"

    def package_info(self):
        # CMake config file:
        # - OpenBLAS always has one and only one of these components: openmp, pthread or serial.
        # - Whatever if this component is requested or not, official CMake imported target is always OpenBLAS::OpenBLAS
        # - TODO: add openmp component when implemented in this recipe
        self.cpp_info.set_property("cmake_file_name", "OpenBLAS")
        self.cpp_info.set_property("cmake_target_name", "OpenBLAS::OpenBLAS")
        self.cpp_info.set_property("pkg_config_name", "openblas")
        # 'pthread' causes issues without namespace
        cmake_component_name = "pthread" if self.options.use_thread else "serial"  # TODO: how to model this in CMakeDeps?
        self.cpp_info.components["openblas_component"].set_property("cmake_target_name", f"OpenBLAS::{cmake_component_name}")
        self.cpp_info.components["openblas_component"].set_property("pkg_config_name", "openblas")
        self.cpp_info.components["openblas_component"].includedirs.append(os.path.join("include", "openblas"))
        self.cpp_info.components["openblas_component"].libs = [self._lib_name]
        if self.settings.os in ["Linux", "FreeBSD"]:
            self.cpp_info.components["openblas_component"].system_libs.append("m")
            if self.options.use_thread:
                self.cpp_info.components["openblas_component"].system_libs.append("pthread")
            if self.options.build_lapack and self._fortran_compiler:
                self.cpp_info.components["openblas_component"].system_libs.append("gfortran")

        self.buildenv_info.define_path("OpenBLAS_HOME", self.package_folder)
        self.runenv_info.define_path("OpenBLAS_HOME", self.package_folder)
