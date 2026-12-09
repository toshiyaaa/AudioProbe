// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the layer that hides the differences between audio APIs.
//
// Everything above this layer (measurements, UI) talks only to AudioSystem and
// the types in AudioTypes.h. RtAudio and API-specific rules stay in here.
#pragma once

#include "audio/AudioTypes.h"

#include <string>
#include <vector>

namespace ap::audio {

class AudioSystem {
public:
    // APIs compiled into this build, in the order we prefer them.
    // Windows: manufacturer's driver (ASIO) > WASAPI exclusive > WASAPI shared > DirectSound.
    // Linux: PulseAudio(PipeWire) > JACK > ALSA.
    static std::vector<ApiInfo> availableApis();

    // Devices reachable through one API. On failure returns an empty list and
    // puts a short English description into *error (if given).
    static std::vector<DeviceInfo> devices(const ApiInfo &api, std::string *error = nullptr);

    // While a stream runs on a manufacturer's driver, listing those drivers would
    // load them again and break the stream: devices() then returns the last list
    // (with the running device in it). Set by AudioEngine.
    static void setDriverInUse(const DeviceInfo *running);
};

}  // namespace ap::audio
