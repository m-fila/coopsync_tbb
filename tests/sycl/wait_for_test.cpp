// SPDX-FileCopyrightText: 2026 CERN
//
// SPDX-License-Identifier: Apache-2.0

#include "coopsync_tbb/sycl/wait_for.hpp"

#include <gtest/gtest.h>
#include <oneapi/tbb.h>

#include <sycl/sycl.hpp>
#include <vector>

namespace {

sycl::event submit_value(sycl::queue& queue, sycl::buffer<int, 1>& buffer,
                         int value) {
    return queue.submit([&buffer, value](sycl::handler& cgh) {
        auto output = buffer.get_access<sycl::access::mode::write>(cgh);
        cgh.single_task([=]() { output[0] = value; });
    });
}

bool is_complete(const sycl::event& event) {
    return event.get_info<sycl::info::event::command_execution_status>() ==
           sycl::info::event_command_status::complete;
}

}  // namespace

TEST(SYCL, WaitFor) {
    auto queue =
        sycl::queue{sycl::property_list{sycl::property::queue::in_order{}}};
    auto buffer = sycl::buffer<int, 1>{sycl::range<1>{1}};

    tbb::parallel_for(0, 1, [&](int) {
        auto event = submit_value(queue, buffer, 42);
        coopsync_tbb::sycl::wait_for(queue);
        EXPECT_TRUE(is_complete(event));
        auto output = buffer.get_host_access(sycl::read_only);
        EXPECT_EQ(output[0], 42);
    });
}

TEST(SYCL, WaitForEvent) {
    auto queue = sycl::queue{};
    auto buffer = sycl::buffer<int, 1>{sycl::range<1>{1}};

    tbb::parallel_for(0, 1, [&](int) {
        auto event = submit_value(queue, buffer, 42);
        coopsync_tbb::sycl::wait_for(queue, event);
        EXPECT_TRUE(is_complete(event));
        auto output = buffer.get_host_access(sycl::read_only);
        EXPECT_EQ(output[0], 42);
    });
}

TEST(SYCL, WaitForEvents) {
    auto queue = sycl::queue{};
    auto first_buffer = sycl::buffer<int, 1>{sycl::range<1>{1}};
    auto second_buffer = sycl::buffer<int, 1>{sycl::range<1>{1}};

    tbb::parallel_for(0, 1, [&](int) {
        auto events = std::vector<sycl::event>{};
        events.reserve(2);
        events.push_back(submit_value(queue, first_buffer, 42));
        events.push_back(submit_value(queue, second_buffer, 84));
        coopsync_tbb::sycl::wait_for(queue, events);
        EXPECT_TRUE(is_complete(events[0]));
        EXPECT_TRUE(is_complete(events[1]));
        auto first_output = first_buffer.get_host_access(sycl::read_only);
        auto second_output = second_buffer.get_host_access(sycl::read_only);
        EXPECT_EQ(first_output[0], 42);
        EXPECT_EQ(second_output[0], 84);
    });
}
