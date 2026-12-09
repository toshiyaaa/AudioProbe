// SPDX-License-Identifier: GPL-3.0-only
#include "audio/AudioEngine.h"

#include "audio/AudioSystem.h"
#include "audio/DriverPanel.h"

#include <RtAudio.h>

#ifdef _WIN32
#include "audio/WasapiExclusive.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <algorithm>

namespace ap::audio {
namespace {

bool findDevice(RtAudio &rt, const std::string &name, bool input, RtAudio::DeviceInfo *found)
{
    for (unsigned int id : rt.getDeviceIds()) {
        RtAudio::DeviceInfo d = rt.getDeviceInfo(id);
        if (d.name == name && (input ? d.inputChannels : d.outputChannels) > 0) {
            *found = d;
            return true;
        }
    }
    return false;
}

unsigned chooseRate(const std::vector<unsigned> &available, unsigned wanted, unsigned preferred)
{
    if (std::find(available.begin(), available.end(), wanted) != available.end())
        return wanted;
    if (preferred)
        return preferred;
    return available.empty() ? wanted : available.back();
}

}  // namespace

AudioEngine::AudioEngine() = default;

AudioEngine::~AudioEngine()
{
    stop();
}

int AudioEngine::callback(void *out, void *in, unsigned int frames, double, unsigned int status, void *user)
{
    auto *self = static_cast<AudioEngine *>(user);
    if (status)
        self->processor_.noteDropout();
    self->processor_.process(static_cast<const float *>(in), static_cast<float *>(out), frames);
    return 0;
}

void AudioEngine::exclusiveCallback(const float *in, float *out, unsigned frames, bool dropout, void *user)
{
    auto *self = static_cast<AudioEngine *>(user);
    if (dropout)
        self->processor_.noteDropout();
    self->processor_.process(in, out, frames);
}

StartError AudioEngine::startExclusive(const StreamRequest &req, std::string *detail)
{
#ifdef _WIN32
    // The rates the devices accept in exclusive mode decide the rate.
    std::vector<unsigned> rates;
    unsigned preferred = 0, inCh = 0, outCh = 0;
    bool foundIn = req.inputDeviceName.empty(), foundOut = req.outputDeviceName.empty();
    for (const DeviceInfo &d : wasapi::devices(nullptr)) {
        if (!foundIn && d.inputChannels > 0 && d.name == req.inputDeviceName) {
            foundIn = true;
            inCh = std::min(d.inputChannels, kMaxChannels);
            rates = d.sampleRates;
            preferred = d.preferredSampleRate;
        }
        if (!foundOut && d.outputChannels > 0 && d.name == req.outputDeviceName) {
            foundOut = true;
            outCh = std::min(d.outputChannels, kMaxChannels);
            if (req.inputDeviceName.empty()) {
                rates = d.sampleRates;
                preferred = d.preferredSampleRate;
            }
        }
    }
    if (!foundIn)
        return StartError::InputDeviceNotFound;
    if (!foundOut)
        return StartError::OutputDeviceNotFound;
    const unsigned rate = chooseRate(rates, req.sampleRate, preferred);

    exclusive_ = std::make_unique<wasapi::ExclusiveStream>();
    streamError_.store(false);
    processor_.prepare(rate, inCh, outCh);
    std::string error;
    if (!exclusive_->start(req.inputDeviceName, req.outputDeviceName, rate, req.bufferFrames, kMaxChannels,
                           &AudioEngine::exclusiveCallback, this, &streamError_, &error)) {
        exclusive_.reset();
        if (detail)
            *detail = error;
        return StartError::OpenFailed;
    }
    // A device that opened with other channel counts than it showed: prepare for those.
    if (exclusive_->inputChannels() != inCh || exclusive_->outputChannels() != outCh) {
        inCh = exclusive_->inputChannels();
        outCh = exclusive_->outputChannels();
        exclusive_->stop();
        processor_.prepare(rate, inCh, outCh);
        if (!exclusive_->start(req.inputDeviceName, req.outputDeviceName, rate, req.bufferFrames, kMaxChannels,
                               &AudioEngine::exclusiveCallback, this, &streamError_, &error)) {
            exclusive_.reset();
            if (detail)
                *detail = error;
            return StartError::OpenFailed;
        }
    }
    info_.sampleRate = exclusive_->sampleRate();
    info_.bufferFrames = exclusive_->bufferFrames();
    info_.inputChannels = inCh;
    info_.outputChannels = outCh;
    return StartError::None;
#else
    (void)req;
    (void)detail;
    return StartError::ApiUnavailable;
#endif
}

StartError AudioEngine::start(const StreamRequest &req, std::string *detail)
{
    stop();
    driverpanel::release();  // a driver loaded only for its settings window
    driverpanel::prepare();
#ifdef _WIN32
    if (req.apiId == wasapi::kExclusiveApiId)
        return startExclusive(req, detail);
#endif

    const RtAudio::Api api = RtAudio::getCompiledApiByName(req.apiId);
    if (api == RtAudio::UNSPECIFIED)
        return StartError::ApiUnavailable;

    driverStream_ = api == RtAudio::WINDOWS_ASIO;
    rt_ = std::make_unique<RtAudio>(api, [this](RtAudioErrorType type, const std::string &text) {
        lastErrorText_ = text;
#ifdef _WIN32
        // Called from RtAudio's own closing thread: remember it, so stop() can wait for it.
        if (type == RTAUDIO_DEVICE_DISCONNECT && driverStream_) {
            HANDLE h = OpenThread(SYNCHRONIZE, FALSE, GetCurrentThreadId());
            if (void *old = closingThread_.exchange(h))
                CloseHandle(old);
        }
#endif
        if (type != RTAUDIO_WARNING && type != RTAUDIO_NO_ERROR)
            streamError_.store(true);
    });
    rt_->showWarnings(false);
    streamError_.store(false);

    RtAudio::DeviceInfo inDev, outDev;
    const bool wantIn = !req.inputDeviceName.empty();
    const bool wantOut = !req.outputDeviceName.empty();
    if (wantIn && !findDevice(*rt_, req.inputDeviceName, true, &inDev)) {
        rt_.reset();
        return StartError::InputDeviceNotFound;
    }
    if (wantOut && !findDevice(*rt_, req.outputDeviceName, false, &outDev)) {
        rt_.reset();
        return StartError::OutputDeviceNotFound;
    }

    RtAudio::StreamParameters inParams, outParams;
    if (wantIn) {
        inParams.deviceId = inDev.ID;
        inParams.nChannels = std::min(inDev.inputChannels, kMaxChannels);
    }
    if (wantOut) {
        outParams.deviceId = outDev.ID;
        outParams.nChannels = std::min(outDev.outputChannels, kMaxChannels);
    }
    const RtAudio::DeviceInfo &rateDev = wantIn ? inDev : outDev;
    unsigned rate = chooseRate(rateDev.sampleRates, req.sampleRate, rateDev.preferredSampleRate);
    // A manufacturer's driver decides the buffer size (in its settings window): 0 = its choice.
    unsigned frames = api == RtAudio::WINDOWS_ASIO ? 0u : req.bufferFrames;

    RtAudio::StreamOptions options;
    options.flags = RTAUDIO_SCHEDULE_REALTIME;
    options.streamName = "AudioProbe";

    processor_.prepare(rate, inParams.nChannels, outParams.nChannels);

    lastErrorText_.clear();
    RtAudioErrorType err = rt_->openStream(wantOut ? &outParams : nullptr, wantIn ? &inParams : nullptr,
                                           RTAUDIO_FLOAT32, rate, &frames, &AudioEngine::callback, this,
                                           &options);
    if (err == RTAUDIO_NO_ERROR)
        err = rt_->startStream();
    if (err != RTAUDIO_NO_ERROR) {
        if (detail)
            *detail = lastErrorText_;
        if (rt_->isStreamOpen())
            rt_->closeStream();
        rt_.reset();
        streamError_.store(false);
        return StartError::OpenFailed;
    }

    if (driverStream_) {
        const RtAudio::DeviceInfo &rt = wantIn ? inDev : outDev;
        DeviceInfo d;
        d.id = rt.ID;
        d.name = rt.name;
        d.inputChannels = rt.inputChannels;
        d.outputChannels = rt.outputChannels;
        d.sampleRates = rt.sampleRates;
        d.preferredSampleRate = rt.preferredSampleRate;
        AudioSystem::setDriverInUse(&d);
    }
    info_.sampleRate = rt_->getStreamSampleRate();
    info_.bufferFrames = frames;
    info_.inputChannels = inParams.nChannels;
    info_.outputChannels = outParams.nChannels;
    return StartError::None;
}

void AudioEngine::stop()
{
#ifdef _WIN32
    if (exclusive_) {
        exclusive_->stop();
        exclusive_.reset();
    }
#endif
#ifdef _WIN32
    if (void *h = closingThread_.exchange(nullptr)) {
        WaitForSingleObject(h, 5000);  // RtAudio is still closing the stream after a driver reset
        CloseHandle(h);
    }
#endif
    if (rt_) {
        // A manufacturer's driver: close at once. RtAudio's stopStream() waits for
        // the driver to play out its buffers, which never happens once it stopped.
        if (rt_->isStreamRunning() && !driverStream_)
            rt_->stopStream();
        if (rt_->isStreamOpen())
            rt_->closeStream();
        rt_.reset();
        if (driverStream_)
            AudioSystem::setDriverInUse(nullptr);
    }
    info_ = {};
}

bool AudioEngine::isRunning() const
{
#ifdef _WIN32
    if (exclusive_)
        return exclusive_->isRunning();
#endif
    return rt_ && rt_->isStreamRunning();
}

}  // namespace ap::audio
