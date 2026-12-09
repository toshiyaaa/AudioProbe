// SPDX-License-Identifier: GPL-3.0-only
#include "audio/SpscRingBuffer.h"
#include "check.h"

#include <atomic>
#include <thread>
#include <vector>

using ap::audio::SpscRingBuffer;

static void basicPushPop()
{
    SpscRingBuffer<float> rb(5);
    CHECK(rb.capacity() == 8);

    const float a[5] = {1, 2, 3, 4, 5};
    CHECK(rb.push(a, 5));
    CHECK(rb.available() == 5);
    CHECK(!rb.push(a, 4));  // all-or-nothing: only 3 free

    float out[8] = {};
    CHECK(rb.pop(out, 3) == 3);
    CHECK(out[0] == 1 && out[2] == 3);

    // Wrap around the end of the storage.
    CHECK(rb.push(a, 5));
    CHECK(rb.available() == 7);
    CHECK(rb.pop(out, 8) == 7);
    const float expected[7] = {4, 5, 1, 2, 3, 4, 5};
    for (int i = 0; i < 7; ++i)
        CHECK(out[i] == expected[i]);
    CHECK(rb.available() == 0);
    CHECK(rb.pop(out, 1) == 0);
}

static void twoThreads()
{
    // Producer writes 0,1,2,... in blocks; consumer must read them in order.
    constexpr int total = 200000;
    SpscRingBuffer<int> rb(1024);
    std::atomic<bool> orderOk{true};

    std::thread consumer([&] {
        int next = 0;
        int buf[97];
        while (next < total) {
            const std::size_t n = rb.pop(buf, 97);
            for (std::size_t i = 0; i < n; ++i) {
                if (buf[i] != next)
                    orderOk = false;
                ++next;
            }
        }
    });

    int value = 0;
    std::vector<int> block(64);
    while (value < total) {
        const int n = std::min(64, total - value);
        for (int i = 0; i < n; ++i)
            block[i] = value + i;
        if (rb.push(block.data(), static_cast<std::size_t>(n)))
            value += n;
        else
            std::this_thread::yield();
    }
    consumer.join();
    CHECK(orderOk.load());
}

int main()
{
    basicPushPop();
    twoThreads();
    return testResult("test_ringbuffer");
}
