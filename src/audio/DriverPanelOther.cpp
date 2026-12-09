// SPDX-License-Identifier: GPL-3.0-only
// No manufacturer driver windows outside Windows.
#include "audio/DriverPanel.h"

namespace ap::audio::driverpanel {

bool show(const std::string &, std::uintptr_t, std::string *error)
{
    if (error)
        *error = "Not available on this system.";
    return false;
}

void prepare() {}

void release() {}

}  // namespace ap::audio::driverpanel
