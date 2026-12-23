# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Checks the AO values and their first and second derivatives (used by GGA
# functionals and their nuclear gradients) against finite differences.
add_executable (gto_kit_value_engine_test src/gto_value_engine_test.cpp)

target_compile_definitions (gto_kit_value_engine_test PRIVATE
    NIEDOIDA_BASIS_SETS_DIR="${CMAKE_SOURCE_DIR}/data/basis_sets")

target_link_libraries (gto_kit_value_engine_test gto_kit compat_kit core_kit misc_kit)

add_test (NAME gto_kit_value_engine_test COMMAND gto_kit_value_engine_test --log_level=message)

# Checks the Boys function used by the OS1 integral engines.
add_executable (gto_kit_boys_test src/boys_test.cpp)

target_link_libraries (gto_kit_boys_test misc_kit)

add_test (NAME gto_kit_boys_test COMMAND gto_kit_boys_test --log_level=message)

# Checks the OS1 integrals of the operators of range-separated hybrids.
add_executable (gto_kit_attenuated_eri_test src/attenuated_eri_test.cpp)

target_compile_definitions (gto_kit_attenuated_eri_test PRIVATE
    NIEDOIDA_BASIS_SETS_DIR="${CMAKE_SOURCE_DIR}/data/basis_sets")

target_link_libraries (gto_kit_attenuated_eri_test gto_kit compat_kit core_kit misc_kit)

add_test (NAME gto_kit_attenuated_eri_test COMMAND gto_kit_attenuated_eri_test --log_level=message)

if (NIEDOIDA_USE_LIBINT)
    # Compares the libint engines with the built-in OS1 ones.
    add_executable (gto_kit_libint_test src/libint_vs_os1_test.cpp)

    target_compile_definitions (gto_kit_libint_test PRIVATE
        NIEDOIDA_BASIS_SETS_DIR="${CMAKE_SOURCE_DIR}/data/basis_sets")

    target_link_libraries (gto_kit_libint_test gto_kit compat_kit core_kit misc_kit)

    add_test (NAME gto_kit_libint_test COMMAND gto_kit_libint_test --log_level=message)
endif ()
