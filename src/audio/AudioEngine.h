// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - opens and runs one audio stream (input and/or output).
//
// The only place where RtAudio streams are opened. The audio callback hands
// every block to StreamProcessor.
#pragma once

#include "audio/AudioTypes.h"
#include "audio/StreamProcessor.h"

#include <atomic>
#include <memory>
#include <string>

class RtAudio;

namespace ap::audio::wasapi {
class ExclusiveStream;
}

namespace ap::audio {

struct StreamRequest {
    std::string apiId;               // ApiInfo::id
    std::string inputDeviceName;     // empty = no input
    std::string outputDeviceName;    // empty = no output
    unsigned sampleRate = 48000;     // used when the device supports it
    unsigned bufferFrames = 512;     // a wish; the driver may choose another
};

struct StreamInfo {
    unsigned sampleRate = 0;
    unsigned bufferFrames = 0;
    unsigned inputChannels = 0;
    unsigned outputChannels = 0;
};

enum class StartError {
    None,
    ApiUnavailable,
    InputDeviceNotFound,
    OutputDeviceNotFound,
    OpenFailed,
};

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    AudioEngine(const AudioEngine &) = delete;
    AudioEngine &operator=(const AudioEngine &) = delete;

    // Stops any running stream, then opens and starts a new one.
    // On failure returns the reason and puts the driver's text into *detail.
    StartError start(const StreamRequest &request, std::string *detail = nullptr);
    void stop();
    bool isRunning() const;
    const StreamInfo &info() const { return info_; }

    // Set when the driver reports an error while running (e.g. device unplugged).
    bool takeStreamError() { return streamError_.exchange(false); }

    StreamProcessor &processor() { return processor_; }

private:
    static int callback(void *out, void *in, unsigned int frames, double time,
                        unsigned int status, void *user);

    static void exclusiveCallback(const float *in, float *out, unsigned frames, bool dropout, void *user);
    StartError startExclusive(const StreamRequest &request, std::string *detail);

    std::unique_ptr<RtAudio> rt_;
#ifdef _WIN32
    std::unique_ptr<wasapi::ExclusiveStream> exclusive_;
#endif
    StreamProcessor processor_;
    StreamInfo info_;
    std::atomic<bool> streamError_{false};
    std::string lastErrorText_;
    // RtAudio closes a stream itself, on a thread of its own, when a manufacturer's
    // driver asks for a reset (sample rate or buffer changed, device unplugged).
    // stop() waits for that thread before touching RtAudio again (Windows: a HANDLE).
    std::atomic<void *> closingThread_{nullptr};
    bool driverStream_ = false;  // the stream uses a manufacturer's driver
};

}  // namespace ap::audio
