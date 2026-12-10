// SPDX-FileCopyrightText: 2026 CERN
//
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <oneapi/tbb/task.h>

#include <alpaka/alpaka.hpp>

namespace coopsync_tbb {
/// @brief alpaka integration.
namespace alpaka {

#if defined(COOPSYNC_TBB_DOXYGEN) || (ALPAKA_VERSION) >= 300000000
/// @brief Suspends the current TBB task until all the work in a given alpaka
/// queue is complete. Available with alpaka version 3.
/// @tparam Device A type fulfilling the alpaka device requirements.
/// @param queue The alpaka queue to wait for.
/// @throws std::exception Rethrows any exception thrown by the alpaka enqueue
/// operation.
/// @note In case of error during enqueue, the task is resumed immediately and
/// the exception is rethrown.
template <typename Device>
void wait_for(::alpaka::onHost::Queue<Device>& queue);
#endif

#if defined(COOPSYNC_TBB_DOXYGEN) || \
    (200000000 <= ALPAKA_VERSION && ALPAKA_VERSION < 300000000)
/// @brief Suspends the current TBB task until all the work in a given alpaka
/// queue is complete. Available with alpaka version 2.
/// @tparam Queue A type fulfilling the alpaka queue requirements.
/// @param queue The alpaka queue to wait for.
/// @throws std::exception Rethrows any exception thrown by the alpaka enqueue
/// operation.
/// @note In case of error during enqueue, the task is resumed immediately and
/// the exception is rethrown.
template <typename Queue>
void wait_for(Queue& queue);
#endif

#if ALPAKA_VERSION >= 300000000
template <typename Device>
void wait_for(::alpaka::onHost::Queue<Device>& queue) {
    ::tbb::task::suspend([&queue](::tbb::task::suspend_point suspend_point) {
        queue.enqueueHostFnDeferred(
            [suspend_point]() { ::tbb::task::resume(suspend_point); });
    });
}
#elif ALPAKA_VERSION >= 200000000
template <typename Queue>
void wait_for(Queue& queue) {
    ::tbb::task::suspend([&queue](::tbb::task::suspend_point suspend_point) {
        ::alpaka::enqueue(
            queue, [suspend_point]() { ::tbb::task::resume(suspend_point); });
    });
}
#endif
}  // namespace alpaka
}  // namespace coopsync_tbb
