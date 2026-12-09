// SPDX-License-Identifier: GPL-3.0-only
// Input and output on one piece of hardware: the guess from the names (used
// when the system gives no hardware id). No audio hardware needed.
#include "audio/DeviceIdentity.h"
#include "check.h"

using ap::audio::sameHardwareByName;

int main()
{
    // Only one side used, or the same name.
    CHECK(sameHardwareByName("", "Speakers (Realtek(R) Audio)"));
    CHECK(sameHardwareByName("Line (UR22C)", ""));
    CHECK(sameHardwareByName("Steinberg UR22C", "Steinberg UR22C"));

    // Windows: the adapter in the last brackets decides, "2- " numbering ignored.
    CHECK(sameHardwareByName("Line (2- Steinberg UR22C)", "Line (2- Steinberg UR22C)"));
    CHECK(sameHardwareByName("Microphone (Steinberg UR22C)", "Speakers (2- Steinberg UR22C)"));
    CHECK(!sameHardwareByName("Line (Steinberg UR22C)", "Speakers (Realtek(R) Audio)"));
    CHECK(!sameHardwareByName("Microphone Array (AMD Audio Device)", "Speakers (Realtek(R) Audio)"));

    // Linux (PulseAudio / PipeWire, ALSA).
    CHECK(sameHardwareByName("Steinberg UR22C Analog Stereo", "Monitor of Steinberg UR22C Analog Stereo"));
    CHECK(sameHardwareByName("Steinberg UR22C Analog Stereo", "Steinberg UR22C Pro"));
    CHECK(sameHardwareByName("hw:UR22C,0", "hw:UR22C,0"));
    CHECK(!sameHardwareByName("Steinberg UR22C Analog Stereo", "Built-in Audio Analog Stereo"));
    CHECK(!sameHardwareByName("hw:UR22C,0", "hw:PCH,0"));
    return testResult("test_deviceidentity");
}
