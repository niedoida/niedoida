# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

set (CTEST_PROJECT_NAME "posthf_kit_test")

add_executable (posthf_kit_test
    src/posthf_kit_test_suite.cpp
    src/cc_tensor_test.cpp)

add_test (NAME posthf_kit_test COMMAND posthf_kit_test)

# the coupled-cluster tensors are internal to posthf_kit
target_include_directories (posthf_kit_test PRIVATE ../src)
target_link_libraries (posthf_kit_test posthf_kit ${BOOST_TEST_LIBRARIES})
