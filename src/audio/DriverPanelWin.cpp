// SPDX-License-Identifier: GPL-3.0-only
// The settings window of a manufacturer's driver, through the Steinberg Audio
// Stream I/O SDK (bundled in third_party/asiosdk).
#include "audio/DriverPanel.h"

#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "asiosys.h"
#include "asio.h"
#include "asiodrivers.h"

extern AsioDrivers *asioDrivers;  // asiodrivers.cpp

namespace ap::audio::driverpanel {
namespace {
bool initialised = false;  // a driver is loaded here for its window (not by the engine)
}  // namespace

void prepare()
{
    if (!asioDrivers)
        asioDrivers = new AsioDrivers();  // kept for the whole run
}

bool show(const std::string &driverName, std::uintptr_t window, std::string *error)
{
    release();
    prepare();
    std::vector<char> name(driverName.begin(), driverName.end());
    name.push_back('\0');
    if (!asioDrivers->loadDriver(name.data())) {
        asioDrivers->removeCurrentDriver();
        if (error)
            *error = "The driver could not be loaded.";
        return false;
    }
    initialised = true;  // ASIOExit() unloads it from here on
    ASIODriverInfo info{};
    info.asioVersion = 2;
    info.sysRef = reinterpret_cast<void *>(window);
    if (ASIOInit(&info) != ASE_OK) {
        if (error)
            *error = info.errorMessage[0] ? info.errorMessage : "The driver could not be started.";
        release();
        return false;
    }
    if (ASIOControlPanel() != ASE_OK) {
        release();
        if (error)
            *error = "The driver has no settings window.";
        return false;
    }
    return true;
}

void release()
{
    if (initialised) {
        ASIOExit();  // also unloads the driver from the global list
        initialised = false;
    }
}

}  // namespace ap::audio::driverpanel
