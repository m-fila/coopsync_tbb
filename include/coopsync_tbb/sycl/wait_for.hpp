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

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
void wait_for(::sycl::queue& queue) {
    std::optional<::sycl::event> completion_event{};
    ::tbb::task::suspend(
        [&queue, &completion_event](::tbb::task::suspend_point suspend_point) {
            try {
                completion_event.emplace(
                    queue.submit([suspend_point](::sycl::handler& cgh) {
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

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @param event The SYCL event to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
void wait_for(::sycl::queue& queue, ::sycl::event& event) {
    std::optional<::sycl::event> completion_event{};
    ::tbb::task::suspend([&queue, &event, &completion_event](
                             ::tbb::task::suspend_point suspend_point) {
        try {
            completion_event.emplace(
                queue.submit([suspend_point, &event](::sycl::handler& cgh) {
                    cgh.depends_on(event);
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

/// @brief Suspends the current TBB task until all the work in a given SYCL
/// queue is complete.
/// @param queue The SYCL queue to wait for.
/// @param events The SYCL events to wait for.
/// @throws std::exception Rethrows any exception thrown by the queue submit
/// operation or asynchronous SYCL errors.
/// @note In case of error during submit, the task is resumed immediately and
/// the exception is rethrown.
void wait_for(::sycl::queue& queue, const std::vector<::sycl::event>& events) {
    std::optional<::sycl::event> completion_event;
    ::tbb::task::suspend([&queue, &events, &completion_event](
                             ::tbb::task::suspend_point suspend_point) {
        try {
            completion_event.emplace(
                queue.submit([suspend_point, &events](::sycl::handler& cgh) {
                    cgh.depends_on(events);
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
}  // namespace sycl
}  // namespace coopsync_tbb
