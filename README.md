<!--
SPDX-FileCopyrightText: 2026 CERN

SPDX-License-Identifier: Apache-2.0
-->

# CoopSync for TBB

[![documentation](https://img.shields.io/badge/docs-latest-blue.svg)](https://m-fila.github.io/coopsync_tbb/)
[![tests](https://github.com/m-fila/coopsync_tbb/actions/workflows/tests.yml/badge.svg)](https://github.com/m-fila/coopsync_tbb/actions/workflows/tests.yml)
[![sanitizers](https://github.com/m-fila/coopsync_tbb/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/m-fila/coopsync_tbb/actions/workflows/sanitizers.yml)
[![codecov](https://codecov.io/gh/m-fila/coopsync_tbb/graph/badge.svg?token=IKWQ0R4I2F)](https://codecov.io/gh/m-fila/coopsync_tbb)
[![license](https://img.shields.io/github/license/m-fila/coopsync_tbb)](https://github.com/m-fila/coopsync_tbb/blob/main/LICENSE)

Cooperative synchronization primitives for TBB resumable tasks

## Features

This library provides a set of cooperative synchronization primitives designed for use with oneTBB tasks. Unlike standard primitives that block the CPU, these primitives suspend the current task, allowing other tasks to execute while waiting.

The interfaces of the primitives are modelled after the C++ standard library wherever there is a direct correspondence.

| Primitive              | Status |
| ---------------------- | ------ |
| `atomic_condition`     | ✔️     |
| `atomic_ref_condition` | ✔️     |
| `atomic_flag`          | ✔️     |
| `barrier`              | ✔️     |
| `buffered_channel`     | ❌     |
| `unbuffered_channel`   | ❌     |
| `unbounded_channel`    | ❌     |
| `condition_variable`   | ✔️     |
| `future`               | ✔️     |
| `packaged_task`        | ✔️     |
| `latch`                | ✔️     |
| `mutex`                | ✔️     |
| `recursive_mutex`      | ❌     |
| `shared_mutex`         | ✔️     |
| `semaphore`            | ✔️     |

✔️: supported, ❌: not implemented

The project also provides optional integrations for GPU and other libraries. These integrations allow the current task to be suspended until the associated asynchronous operations complete.

| Accelerators and libraries | Status |
| -------------------------- | ------ |
| CUDA                       | ✔️     |
| HIP                        | ✔️     |
| SYCL                       | ✔️     |
| OpenCL                     | ❌     |
| alpaka                     | ✔️     |
| ONNX Runtime               | ✔️     |
| gRPC                       | ❌     |

✔️: supported, ❌: not implemented

## Requirements

Build requirements:

- compiler supporting C++11 or later
- oneTBB v2021.8 or later

Additional requirements for C++20 module builds:

- compiler supporting C++20 modules
- CMake v3.28 or later
- oneTBB v2023.0 or later

Optional dependencies (only required for integration headers):

- CUDA
- HIP v1.6 or later
- SYCL 2020 compiler such as IntelSYCL/oneAPI DPC++. The SYCL integration isn't compatible with AdaptiveCPP as it doesn't support SYCL `host_task`
- alpaka v2.0.0 or later, compiler supporting C++20 or later. Consult the [alpaka documentation](https://alpaka.readthedocs.io) for additional requirements and limitations regarding the supported backends and compilers
- ONNX Runtime v1.16 or later

The optional dependencies are not needed to build the core library. They are only required if you include headers that provide given integration, such as `coopsync/cuda/wait_for.hpp` for CUDA.

## Building

This project uses CMake. To configure and build the library with default settings, run the following:

```sh
cmake --preset default
cmake --build --preset default
```

By default the project will fetch the dependencies. To find and use the system dependencies instead, set the CMake `-DCOOPSYNC_TBB_USE_SYSTEM_LIBS=ON` flag during configuration.

To disable building the tests, set the CMake `-DCOOPSYNC_TBB_BUILD_TESTING=OFF` flag during configuration. Tests for the integrations are built by default if the corresponding dependencies are found. To disable building the tests for a specific integration, set the CMake `-DCOOPSYNC_TBB_BUILD_XXX_TESTING=OFF` flag during configuration, where `XXX` is the name of the integration, e.g. `CUDA`, `ALPAKA`, etc.

To disable installing the library, set the CMake `-DCOOPSYNC_TBB_INSTALL=OFF` flag during configuration.

### Building with C++20 modules

The project provides an optional `coopsync_tbb` C++20 module interface.
To build and install the module interface, enable module builds with `-DCOOPSYNC_TBB_BUILD_MODULES=ON` and use at least C++20.

## Using in a CMake project

This project installs a CMake configuration and exports a CMake target, making it easy to use in other projects. The library can be located with `find_package` and linked to other targets:

```cmake
find_package(CoopSync_TBB REQUIRED)

target_link_libraries(your_target PUBLIC CoopSync_TBB::coopsync_tbb)
```

`CoopSync_TBB::CoopSync_TBB` target also includes the C++20 modules if the library was build with them enabled.

## License

This project is licensed under [Apache License, Version 2.0](LICENSES/Apache-2.0.txt).

## Disclaimer

CoopSync for TBB is an independent extension library designed to work with oneTBB.

This project is not affiliated with, endorsed by, sponsored by, or otherwise associated with Intel Corporation, UXL Foundation or the oneTBB project.
