// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - whether an input device and an output device are the same
// hardware. Different hardware runs on different word clocks: the generator
// signal and the recording drift apart, so AudioProbe allows one device only.
// Windows: DeviceIdentityWin.cpp; elsewhere: DeviceIdentityOther.cpp.
#pragma once

#include "audio/AudioTypes.h"

#include <string>

namespace ap::audio {

// True when either name is empty (input only / output only) or both name the
// same hardware.
bool sameHardware(const ApiInfo &api, const std::string &input, const std::string &output);

// The guess from the names alone (used when the system gives no hardware id).
// Exposed for tests.
bool sameHardwareByName(const std::string &input, const std::string &output);

namespace detail {
// The hardware behind one device as the platform reports it; empty = unknown.
std::string hardwareKey(const ApiInfo &api, const std::string &name, bool input);
}

}  // namespace ap::audio
