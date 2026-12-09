// SPDX-License-Identifier: GPL-3.0-only
// Platforms without a hardware id for audio devices: the names decide.
#include "audio/DeviceIdentity.h"

namespace ap::audio::detail {

std::string hardwareKey(const ApiInfo &, const std::string &, bool)
{
    return {};
}

}  // namespace ap::audio::detail
