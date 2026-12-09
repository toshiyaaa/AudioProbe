// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - Windows audio in exclusive mode (WASAPI exclusive).
//
// The device is used directly: no Windows mixer, volume, sound effects or
// sample-rate conversion in between, and no other program can use it at the
// same time. Windows only (WasapiExclusive.cpp); the layer above sees it as
// one more audio system next to the ones RtAudio offers.
#pragma once

#include "audio/AudioTypes.h"

#include <atomic>
#include <memory>
#include <string>
#include <vector>

namespace ap::audio::wasapi {

inline constexpr const char *kExclusiveApiId = "wasapi-exclusive";

// Active endpoints (inputs and outputs listed separately, as Windows names
// them) with the sample rates they accept in exclusive mode.
std::vector<DeviceInfo> devices(std::string *error);

class ExclusiveStream {
public:
    // Real-time: in/out are interleaved float buffers (null when the stream
    // has no input/output). dropout: data was lost since the last call.
    using Callback = void (*)(const float *in, float *out, unsigned frames, bool dropout, void *user);

    ExclusiveStream();
    ~ExclusiveStream();
    ExclusiveStream(const ExclusiveStream &) = delete;
    ExclusiveStream &operator=(const ExclusiveStream &) = delete;

    // Opens and starts. channels: how many the callback sees (at most the
    // device's). failed is set when the device stops while running.
    bool start(const std::string &inputName, const std::string &outputName, unsigned sampleRate,
               unsigned bufferFrames, unsigned maxChannels, Callback callback, void *user,
               std::atomic<bool> *failed, std::string *error);
    void stop();
    bool isRunning() const;

    unsigned sampleRate() const;
    unsigned bufferFrames() const;
    unsigned inputChannels() const;
    unsigned outputChannels() const;

private:
    struct Impl;
    std::unique_ptr<Impl> d_;
};

}  // namespace ap::audio::wasapi
