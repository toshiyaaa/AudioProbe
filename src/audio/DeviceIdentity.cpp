// SPDX-License-Identifier: GPL-3.0-only
#include "audio/DeviceIdentity.h"

#include <algorithm>
#include <cctype>

namespace ap::audio {
namespace {

std::string trim(std::string s)
{
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
        s.pop_back();
    std::size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i])))
        ++i;
    return s.substr(i);
}

bool startsWith(const std::string &s, const std::string &prefix)
{
    return s.size() >= prefix.size() && std::equal(prefix.begin(), prefix.end(), s.begin());
}

bool endsWith(const std::string &s, const std::string &suffix)
{
    return s.size() >= suffix.size() && std::equal(suffix.rbegin(), suffix.rend(), s.rbegin());
}

// The hardware part of a device name:
// Windows "Speakers (2- UR22C)" -> "UR22C" (the adapter in the last brackets,
// without the "2- " numbering); Linux "Monitor of X", "X Analog Stereo",
// "hw:X,0" -> "X".
std::string hardwarePart(std::string name)
{
    name = trim(name);
    if (!name.empty() && name.back() == ')') {
        const auto open = name.rfind('(');
        if (open != std::string::npos && open > 0) {
            std::string inner = trim(name.substr(open + 1, name.size() - open - 2));
            // "2- UR22C": Windows numbers a second device of the same kind.
            std::size_t i = 0;
            while (i < inner.size() && std::isdigit(static_cast<unsigned char>(inner[i])))
                ++i;
            if (i > 0 && i + 1 < inner.size() && inner[i] == '-' && inner[i + 1] == ' ')
                inner = inner.substr(i + 2);
            if (!inner.empty())
                return inner;
        }
    }
    for (const char *prefix : {"Monitor of ", "hw:", "plughw:"})
        if (startsWith(name, prefix))
            name = name.substr(std::char_traits<char>::length(prefix));
    if (const auto comma = name.rfind(','); comma != std::string::npos && comma > 0 &&
                                            std::all_of(name.begin() + static_cast<long>(comma) + 1, name.end(),
                                                        [](char c) { return std::isdigit(static_cast<unsigned char>(c)); }))
        name = name.substr(0, comma);
    for (const char *suffix : {" Analog Stereo", " Digital Stereo (IEC958)", " Digital Stereo (HDMI)", " Analog Mono",
                               " Mono", " Multichannel", " Analog Surround 5.1", " Analog Surround 7.1", " Pro"})
        if (endsWith(name, suffix))
            name = name.substr(0, name.size() - std::char_traits<char>::length(suffix));
    return trim(name);
}

}  // namespace

bool sameHardwareByName(const std::string &input, const std::string &output)
{
    if (input.empty() || output.empty() || input == output)
        return true;
    const std::string a = hardwarePart(input), b = hardwarePart(output);
    return !a.empty() && a == b;
}

bool sameHardware(const ApiInfo &api, const std::string &input, const std::string &output)
{
    if (input.empty() || output.empty() || input == output)
        return true;
    const std::string a = detail::hardwareKey(api, input, true);
    const std::string b = detail::hardwareKey(api, output, false);
    if (!a.empty() && !b.empty())
        return a == b;
    return sameHardwareByName(input, output);
}

}  // namespace ap::audio
