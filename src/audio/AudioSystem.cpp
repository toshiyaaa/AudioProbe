// SPDX-License-Identifier: GPL-3.0-only
#include "audio/AudioSystem.h"

#include "audio/DriverPanel.h"

#include <RtAudio.h>

#ifdef _WIN32
#include "audio/WasapiExclusive.h"
#endif

#include <algorithm>
#include <exception>

namespace ap::audio {
namespace {

ApiInfo describe(RtAudio::Api api)
{
    ApiInfo info;
    info.id = RtAudio::getApiName(api);
    info.displayName = RtAudio::getApiDisplayName(api);
    switch (api) {
    case RtAudio::WINDOWS_ASIO:
        info.kind = ApiKind::Asio;
        info.caps.singleDeviceOnly = true;
        info.caps.bufferSizeFromDriver = true;
        info.caps.sampleRateFromDriver = true;
        info.caps.hasDriverControlPanel = true;
        break;
    case RtAudio::WINDOWS_WASAPI:
        info.kind = ApiKind::Wasapi;
        break;
    case RtAudio::WINDOWS_DS:
        info.kind = ApiKind::DirectSound;
        break;
    case RtAudio::LINUX_PULSE:
        info.kind = ApiKind::Pulse;
        info.displayName = "PipeWire / PulseAudio";
        break;
    case RtAudio::UNIX_JACK:
        info.kind = ApiKind::Jack;
        info.displayName = "JACK";
        info.caps.singleDeviceOnly = true;
        info.caps.bufferSizeFromDriver = true;
        info.caps.sampleRateFromDriver = true;
        break;
    case RtAudio::LINUX_ALSA:
        info.kind = ApiKind::Alsa;
        break;
    default:
        info.kind = ApiKind::Unknown;
        break;
    }
    return info;
}

int preference(ApiKind kind)
{
    switch (kind) {
    case ApiKind::Asio: return 0;
    case ApiKind::WasapiExclusive: return 1;
    case ApiKind::Wasapi: return 2;
    case ApiKind::DirectSound: return 3;
    case ApiKind::Pulse: return 0;
    case ApiKind::Jack: return 1;
    case ApiKind::Alsa: return 2;
    default: return 9;
    }
}

}  // namespace

std::vector<ApiInfo> AudioSystem::availableApis()
{
    std::vector<RtAudio::Api> compiled;
    RtAudio::getCompiledApi(compiled);

    std::vector<ApiInfo> result;
    for (RtAudio::Api api : compiled) {
        if (api == RtAudio::RTAUDIO_DUMMY)
            continue;
        result.push_back(describe(api));
    }
#ifdef _WIN32
    ApiInfo ex;
    ex.kind = ApiKind::WasapiExclusive;
    ex.id = wasapi::kExclusiveApiId;
    ex.displayName = "WASAPI (exclusive)";
    result.push_back(ex);
#endif
    std::stable_sort(result.begin(), result.end(), [](const ApiInfo &a, const ApiInfo &b) {
        return preference(a.kind) < preference(b.kind);
    });
    return result;
}

namespace {
bool driverInUse = false;               // GUI thread only
std::vector<DeviceInfo> driverCache;    // the last list of manufacturers' drivers
}  // namespace

void AudioSystem::setDriverInUse(const DeviceInfo *running)
{
    driverInUse = running != nullptr;
    if (!running)
        return;
    auto it = std::find_if(driverCache.begin(), driverCache.end(),
                           [&](const DeviceInfo &d) { return d.name == running->name; });
    if (it == driverCache.end())
        driverCache.push_back(*running);
}

std::vector<DeviceInfo> AudioSystem::devices(const ApiInfo &api, std::string *error)
{
#ifdef _WIN32
    if (api.id == wasapi::kExclusiveApiId)
        return wasapi::devices(error);
#endif
    std::vector<DeviceInfo> result;
    const RtAudio::Api rtApi = RtAudio::getCompiledApiByName(api.id);
    if (rtApi == RtAudio::UNSPECIFIED) {
        if (error)
            *error = "This audio API is not available in this build.";
        return result;
    }

    if (api.kind == ApiKind::Asio) {
        if (driverInUse)
            return driverCache;
        driverpanel::release();  // the drivers are loaded one by one to list them
        driverpanel::prepare();
    }
    try {
        std::string lastError;
        RtAudio audio(rtApi, [&lastError](RtAudioErrorType, const std::string &text) {
            lastError = text;
        });
        audio.showWarnings(false);

        for (unsigned int id : audio.getDeviceIds()) {
            const RtAudio::DeviceInfo rt = audio.getDeviceInfo(id);
            if (rt.name.empty())
                continue;
            DeviceInfo d;
            d.id = rt.ID;
            d.name = rt.name;
            d.inputChannels = rt.inputChannels;
            d.outputChannels = rt.outputChannels;
            d.sampleRates = rt.sampleRates;
            d.preferredSampleRate = rt.preferredSampleRate;
            d.isDefaultInput = rt.isDefaultInput;
            d.isDefaultOutput = rt.isDefaultOutput;
            result.push_back(std::move(d));
        }
        if (result.empty() && error && !lastError.empty())
            *error = lastError;
        if (api.kind == ApiKind::Asio)
            driverCache = result;
    } catch (const std::exception &e) {
        if (error)
            *error = e.what();
        result.clear();
    }
    return result;
}

}  // namespace ap::audio
