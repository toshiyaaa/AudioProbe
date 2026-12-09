// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - plain data types for the audio layer (no RtAudio, no Qt).
#pragma once

#include <string>
#include <vector>

namespace ap::audio {

// The host audio "windows" (APIs) AudioProbe can talk to.
enum class ApiKind {
    Asio,         // Windows (added in stage 8)
    Wasapi,       // Windows (shared: through the Windows mixer)
    WasapiExclusive,  // Windows (exclusive: the device directly)
    DirectSound,  // Windows
    Pulse,        // Linux: PulseAudio / PipeWire (pipewire-pulse)
    Jack,         // Linux: JACK / PipeWire (pipewire-jack)
    Alsa,         // Linux: direct hardware access
    Unknown,
};

// What an API can and cannot do. The measurement code and the UI must ask
// these instead of assuming Linux-like behaviour (a manufacturer's driver, for
// example, allows one device at a time and decides the buffer size itself).
struct ApiCapabilities {
    bool singleDeviceOnly = false;       // only one device can be open at a time (ASIO, JACK)
    bool bufferSizeFromDriver = false;   // buffer size is decided by the driver/server
    bool sampleRateFromDriver = false;   // sample rate may be fixed by the driver/server
    bool hasDriverControlPanel = false;  // the driver has its own settings window (ASIO)
};

struct ApiInfo {
    ApiKind kind = ApiKind::Unknown;
    std::string id;           // stable id for saving settings, e.g. "pulse"
    std::string displayName;  // human readable, e.g. "PulseAudio"
    ApiCapabilities caps;
};

struct DeviceInfo {
    unsigned int id = 0;          // id inside its API (not stable across restarts)
    std::string name;             // used to find the device again next time
    unsigned int inputChannels = 0;
    unsigned int outputChannels = 0;
    std::vector<unsigned int> sampleRates;
    unsigned int preferredSampleRate = 0;
    bool isDefaultInput = false;
    bool isDefaultOutput = false;
};

}  // namespace ap::audio
