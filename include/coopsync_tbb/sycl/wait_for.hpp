// SPDX-FileCopyrightText: 2026 CERN
//
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <oneapi/tbb/task.h>

#include <optional>
#include <sycl/sycl.hpp>

namespace coopsync_tbb {
/// @brief SYCL integration.
namespace sycl {

namespace detail {

template <typename ConfigureDependencies>
void wait_for_impl(::sycl::queue& queue,
                   ConfigureDependencies configure_dependencies) {
    auto completion_event = std::optional<::sycl::event>{};
    ::tbb::task::suspend([&](::tbb::task::suspend_point suspend_point) {
        try {
            completion_event.emplace(queue.submit(
                [suspend_point, configure_dependencies](::sycl::handler& cgh) {
                    configure_dependencies(cgh);
                    cgh.host_task([suspend_point]() {
                        ::tbb::task::resume(suspend_point);
                    });
                }));
        } catch (...) {
            ::tbb::task::resume(suspend_point);
            throw;
        }
    });
    completion_event->wait_and_throw();
}

}  // namespace detail

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
static inline void wait_for(::sycl::queue& queue) {
    detail::wait_for_impl(queue, [](::sycl::handler&) {});
}

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @param event The SYCL event to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
static inline void wait_for(::sycl::queue& queue, ::sycl::event& event) {
    detail::wait_for_impl(
        queue, [&event](::sycl::handler& cgh) { cgh.depends_on(event); });
}

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @param events The SYCL events to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
static inline void wait_for(::sycl::queue& queue,
                            const std::vector<::sycl::event>& events) {
    detail::wait_for_impl(
        queue, [&events](::sycl::handler& cgh) { cgh.depends_on(events); });
}
}  // namespace sycl
}  // namespace coopsync_tbb
