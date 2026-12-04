# SPDX-FileCopyrightText: 2026 CERN
#
# SPDX-License-Identifier: Apache-2.0

message(STATUS "Adding SYCL tests")

set(CMAKE_CXX_COMPILER "icpx")
add_executable(coopsync_tbb_sycl_test wait_for_test.cpp)
target_compile_options(coopsync_tbb_sycl_test PRIVATE -fsycl)
target_link_options(coopsync_tbb_sycl_test PRIVATE -fsycl)

target_link_libraries(
  coopsync_tbb_sycl_test
  PRIVATE GTest::gtest_main coopsync_tbb
)

gtest_discover_tests(coopsync_tbb_sycl_test)
