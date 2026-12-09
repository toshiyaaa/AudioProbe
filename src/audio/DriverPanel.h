// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the settings window of a manufacturer's driver (buffer size,
// clock, sample rate are set there). Windows only: DriverPanelWin.cpp;
// DriverPanelOther.cpp elsewhere.
//
// Only one driver can be loaded at a time: use it only while no stream runs
// (I/O setup cannot be changed while measuring). The driver is loaded here and
// stays loaded until release(): the window of many drivers lives only as long
// as the driver is loaded.
#pragma once

#include <cstdint>
#include <string>

namespace ap::audio::driverpanel {

// window: the owner window's native handle (0: none).
bool show(const std::string &driverName, std::uintptr_t window, std::string *error);

// Creates the SDK's global driver list, which its ASIOExit() uses (RtAudio
// keeps a list of its own and never sets it). Call before RtAudio touches a
// manufacturer's driver.
void prepare();

// Unloads a driver loaded by show() (before a stream opens or devices are listed).
void release();

}  // namespace ap::audio::driverpanel
