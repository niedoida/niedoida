# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Built only with NIEDOIDA_USE_LIBINT: compares the libint engines with
# the built-in OS1 ones.
add_executable (gto_kit_libint_test src/libint_vs_os1_test.cpp)

target_compile_definitions (gto_kit_libint_test PRIVATE
    NIEDOIDA_BASIS_SETS_DIR="${CMAKE_SOURCE_DIR}/data/basis_sets")

target_link_libraries (gto_kit_libint_test gto_kit compat_kit core_kit misc_kit)

add_test (NAME gto_kit_libint_test COMMAND gto_kit_libint_test --log_level=message)
