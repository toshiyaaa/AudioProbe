// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - single-producer / single-consumer lock-free ring buffer.
//
// Used to hand audio from the audio callback (producer) to the DSP thread
// (consumer). push() never allocates, never locks and never blocks, so it is
// safe to call inside the audio callback (real-time rule: no allocation, locking, file I/O or GUI work in the audio callback).
#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <memory>
#include <stdexcept>

namespace ap::audio {

// head_ and tail_ sit on separate cache lines on purpose (no false sharing);
// MSVC warns about the padding this adds.
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4324)
#endif

template <typename T>
class SpscRingBuffer {
public:
    // capacity is rounded up to a power of two. Allocation happens only here.
    explicit SpscRingBuffer(std::size_t minCapacity)
    {
        if (minCapacity == 0)
            throw std::invalid_argument("SpscRingBuffer capacity must be > 0");
        std::size_t cap = 1;
        while (cap < minCapacity)
            cap <<= 1;
        capacity_ = cap;
        mask_ = cap - 1;
        data_ = std::make_unique<T[]>(cap);
    }

    SpscRingBuffer(const SpscRingBuffer &) = delete;
    SpscRingBuffer &operator=(const SpscRingBuffer &) = delete;

    std::size_t capacity() const noexcept { return capacity_; }

    // Producer side. Writes all n items or nothing (returns false when full,
    // so the caller can count an overrun instead of corrupting data).
    bool push(const T *items, std::size_t n) noexcept
    {
        const std::size_t head = head_.load(std::memory_order_relaxed);
        const std::size_t tail = tail_.load(std::memory_order_acquire);
        if (capacity_ - (head - tail) < n)
            return false;
        const std::size_t start = head & mask_;
        const std::size_t first = std::min(n, capacity_ - start);
        std::copy(items, items + first, data_.get() + start);
        std::copy(items + first, items + n, data_.get());
        head_.store(head + n, std::memory_order_release);
        return true;
    }

    // Consumer side. Reads up to n items, returns how many were read.
    std::size_t pop(T *out, std::size_t n) noexcept
    {
        const std::size_t tail = tail_.load(std::memory_order_relaxed);
        const std::size_t head = head_.load(std::memory_order_acquire);
        const std::size_t count = std::min(n, head - tail);
        const std::size_t start = tail & mask_;
        const std::size_t first = std::min(count, capacity_ - start);
        std::copy(data_.get() + start, data_.get() + start + first, out);
        std::copy(data_.get(), data_.get() + (count - first), out + first);
        tail_.store(tail + count, std::memory_order_release);
        return count;
    }

    // Items ready for the consumer (approximate when called from the producer).
    std::size_t available() const noexcept
    {
        return head_.load(std::memory_order_acquire) - tail_.load(std::memory_order_acquire);
    }

private:
    std::size_t capacity_ = 0;
    std::size_t mask_ = 0;
    std::unique_ptr<T[]> data_;
    alignas(64) std::atomic<std::size_t> head_{0};  // written by producer
    alignas(64) std::atomic<std::size_t> tail_{0};  // written by consumer
};

#ifdef _MSC_VER
#pragma warning(pop)
#endif

}  // namespace ap::audio
