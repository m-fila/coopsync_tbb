# SPDX-FileCopyrightText: 2026 CERN
#
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)
project(
  "CoopSync_TBB"
  VERSION 0.1.0
  LANGUAGES CXX
  DESCRIPTION "Cooperative synchronization primitives for TBB resumable tasks"
)

# Common options

option(COOPSYNC_TBB_USE_SYSTEM_LIBS "Use system libraries be default" FALSE)
option(COOPSYNC_TBB_BUILD_TESTING "Build the tests of CoopSync_TBB" TRUE)
option(COOPSYNC_TBB_BUILD_DOCS "Build the documentation of CoopSync_TBB" OFF)
option(COOPSYNC_TBB_BUILD_MODULES "Build CoopSync_TBB as a C++20 module" OFF)
option(COOPSYNC_TBB_INSTALL "Install CoopSync_TBB" ON)

include(cmake/Sanitizers.cmake) # COOPSYNC_TBB_SANITIZER option

# Common config

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 11)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_CXX_STANDARD LESS 11)
  message(FATAL_ERROR "CoopsSync_TBB requires C++11 or higher.")
endif()

if(COOPSYNC_TBB_BUILD_MODULES AND CMAKE_CXX_STANDARD LESS 20)
  message(
    FATAL_ERROR
    "CoopsSync_TBB requires C++20 or higher to build as a module."
  )
endif()

include(GNUInstallDirs)

configure_file(
  include/coopsync_tbb/version.hpp.in
  "${CMAKE_CURRENT_BINARY_DIR}/include/coopsync_tbb/version.hpp"
  @ONLY
)

# Set up TBB.

option(COOPSYNC_TBB_SETUP_TBB "Set up the TBB target(s) explicitly" TRUE)
if(COOPSYNC_TBB_USE_SYSTEM_LIBS)
  set(COOPSYNC_TBB_USE_SYSTEM_TBB_DEFAULT ON)
else()
  set(COOPSYNC_TBB_USE_SYSTEM_TBB_DEFAULT OFF)
endif()
option(
  COOPSYNC_TBB_USE_SYSTEM_TBB
  "Pick up an existing installation of TBB from the build environment"
  ${COOPSYNC_TBB_USE_SYSTEM_TBB_DEFAULT}
)
unset(COOPSYNC_TBB_USE_SYSTEM_TBB_DEFAULT)
if(COOPSYNC_TBB_SETUP_TBB)
  if(COOPSYNC_TBB_USE_SYSTEM_TBB)
    find_package(TBB REQUIRED 2021.8)
  else()
    add_subdirectory(extern/tbb)
  endif()
endif()

# Set up GoogleTest.

include(CTest)
if(BUILD_TESTING AND COOPSYNC_TBB_BUILD_TESTING)
  set(COOPSYNC_TBB_DEFAULT_SETUP_GOOGLETEST TRUE)
endif()
option(
  COOPSYNC_TBB_SETUP_GOOGLETEST
  "Set up the GoogleTest target(s) explicitly"
  ${COOPSYNC_TBB_DEFAULT_SETUP_GOOGLETEST}
)
if(COOPSYNC_TBB_USE_SYSTEM_LIBS)
  set(COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST_DEFAULT ON)
else()
  set(COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST_DEFAULT OFF)
endif()
option(
  COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST
  "Pick up an existing installation of GoogleTest from the build environment"
  ${COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST_DEFAULT}
)
unset(COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST_DEFAULT)
if(COOPSYNC_TBB_SETUP_GOOGLETEST)
  if(COOPSYNC_TBB_USE_SYSTEM_GOOGLETEST)
    find_package(GTest REQUIRED)
  else()
    add_subdirectory(extern/googletest)
  endif()
endif()

# Library

add_library(coopsync_tbb SHARED)

include(GenerateExportHeader)
generate_export_header(
  coopsync_tbb
  EXPORT_FILE_NAME
    "${CMAKE_CURRENT_BINARY_DIR}/include/coopsync_tbb/detail/export.hpp"
)
coopsync_tbb_apply_sanitizer(coopsync_tbb)

target_sources(
  coopsync_tbb
  PUBLIC
    FILE_SET HEADERS
      BASE_DIRS include/ "${CMAKE_CURRENT_BINARY_DIR}/include"
      FILES
        # public API
        include/coopsync_tbb/coopsync_tbb.hpp
        "${CMAKE_CURRENT_BINARY_DIR}/include/coopsync_tbb/version.hpp"
        include/coopsync_tbb/feature_test.hpp
        # details
        "${CMAKE_CURRENT_BINARY_DIR}/include/coopsync_tbb/detail/export.hpp"
        include/coopsync_tbb/detail/intrusive_list.hpp
        include/coopsync_tbb/detail/macros.hpp
        include/coopsync_tbb/detail/wait_queue.hpp
        # primitives
        include/coopsync_tbb/atomic_condition.hpp
        include/coopsync_tbb/atomic_ref_condition.hpp
        include/coopsync_tbb/atomic_flag.hpp
        include/coopsync_tbb/barrier.hpp
        include/coopsync_tbb/condition_variable.hpp
        include/coopsync_tbb/future.hpp
        include/coopsync_tbb/latch.hpp
        include/coopsync_tbb/mutex.hpp
        include/coopsync_tbb/shared_mutex.hpp
        include/coopsync_tbb/semaphore.hpp
        # integrations
        include/coopsync_tbb/cuda/wait_for.hpp
        include/coopsync_tbb/hip/wait_for.hpp
        include/coopsync_tbb/sycl/wait_for.hpp
        include/coopsync_tbb/alpaka/wait_for.hpp
        include/coopsync_tbb/onnx/wait_for.hpp
  PRIVATE # public API
    src/coopsync_tbb.cpp
    src/version.cpp
    src/feature_test.cpp
    # details
    src/intrusive_list.cpp
    src/macros.cpp
    src/wait_queue.cpp
    # primitives
    src/atomic_condition.cpp
    src/atomic_ref_condition.cpp
    src/atomic_flag.cpp
    src/barrier.cpp
    src/condition_variable.cpp
    src/future.cpp
    src/latch.cpp
    src/mutex.cpp
    src/semaphore.cpp
    src/shared_mutex.cpp
)

set_target_properties(
  coopsync_tbb
  PROPERTIES CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN TRUE
)

if(COOPSYNC_TBB_BUILD_MODULES)
  target_sources(
    coopsync_tbb
    PUBLIC
      FILE_SET CXX_MODULES
        BASE_DIRS include/
        FILES include/coopsync_tbb/src/coopsync_tbb.cppm
  )
  target_compile_features(coopsync_tbb PUBLIC cxx_std_20)
endif()

add_library(CoopSync_TBB::coopsync_tbb ALIAS coopsync_tbb)
target_link_libraries(coopsync_tbb PUBLIC TBB::tbb)

# Tests

if(BUILD_TESTING AND COOPSYNC_TBB_BUILD_TESTING)
  enable_testing()
  add_subdirectory(tests)
endif()

# Docs

if(COOPSYNC_TBB_BUILD_DOCS)
  add_subdirectory(docs)
endif()

# Install
if(COOPSYNC_TBB_INSTALL)
  install(
    TARGETS coopsync_tbb
    EXPORT CoopSync_TBBTargets
    FILE_SET HEADERS
    FILE_SET CXX_MODULES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  )

  install(
    EXPORT CoopSync_TBBTargets
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/CoopSync_TBB"
    NAMESPACE CoopSync_TBB::
  )

  include(CMakePackageConfigHelpers)

  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/CoopSync_TBBConfigVersion.cmake"
    COMPATIBILITY ExactVersion
  )

  install(
    FILES
      cmake/CoopSync_TBBConfig.cmake
      "${CMAKE_CURRENT_BINARY_DIR}/CoopSync_TBBConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/CoopSync_TBB"
  )

  configure_file(
    cmake/pkgconfig/coopsync_tbb.pc.in
    "${CMAKE_CURRENT_BINARY_DIR}/coopsync_tbb.pc"
    @ONLY
  )
  install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/coopsync_tbb.pc"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig/"
  )
endif()
