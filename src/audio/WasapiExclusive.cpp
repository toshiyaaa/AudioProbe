// SPDX-License-Identifier: GPL-3.0-only
// Windows audio in exclusive mode: event-driven IAudioClient streams on one
// thread with the "Pro Audio" priority. The capture side drives the callback
// when there is an input; the output then plays what the callback produced
// through a small FIFO (inputs and outputs may run on different clocks).
// Nothing is allocated, locked or written to files on the audio thread.
#include "audio/WasapiExclusive.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <thread>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <audioclient.h>
#include <avrt.h>
#include <mmdeviceapi.h>
#include <mmreg.h>

namespace ap::audio::wasapi {
namespace {

// The format GUIDs (KSDATAFORMAT_SUBTYPE_PCM / _IEEE_FLOAT).
const GUID kSubtypePcm = {0x00000001, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
const GUID kSubtypeFloat = {0x00000003, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};

// PKEY_Device_FriendlyName (defined here: no extra library needed).
const PROPERTYKEY kFriendlyName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

// PKEY_AudioEngine_DeviceFormat: the format the device itself uses.
const PROPERTYKEY kDeviceFormat = {{0xf19f064d, 0x082c, 0x4e27, {0xbc, 0x73, 0x68, 0x82, 0xa1, 0xbb, 0x8e, 0x4c}}, 0};

const unsigned kRates[] = {44100, 48000, 88200, 96000, 176400, 192000};

template <class T> void release(T *&p)
{
    if (p) {
        p->Release();
        p = nullptr;
    }
}

// A sample format to try, best first.
struct SampleFormat {
    bool isFloat;
    WORD containerBits;
    WORD validBits;
};
const SampleFormat kFormats[] = {
    {true, 32, 32}, {false, 32, 32}, {false, 32, 24}, {false, 24, 24}, {false, 16, 16},
};

WAVEFORMATEXTENSIBLE makeFormat(const SampleFormat &f, unsigned rate, WORD channels, DWORD mask)
{
    WAVEFORMATEXTENSIBLE w{};
    w.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
    w.Format.nChannels = channels;
    w.Format.nSamplesPerSec = rate;
    w.Format.wBitsPerSample = f.containerBits;
    w.Format.nBlockAlign = static_cast<WORD>(channels * f.containerBits / 8);
    w.Format.nAvgBytesPerSec = rate * w.Format.nBlockAlign;
    w.Format.cbSize = sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX);
    w.Samples.wValidBitsPerSample = f.validBits;
    w.dwChannelMask = mask;
    w.SubFormat = f.isFloat ? kSubtypeFloat : kSubtypePcm;
    return w;
}

// The device's own channel count and speaker positions.
void channelLayout(IAudioClient *client, WORD *channels, DWORD *mask)
{
    *channels = 2;
    *mask = SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT;
    WAVEFORMATEX *mix = nullptr;
    if (SUCCEEDED(client->GetMixFormat(&mix)) && mix) {
        *channels = mix->nChannels;
        if (mix->wFormatTag == WAVE_FORMAT_EXTENSIBLE && mix->cbSize >= 22)
            *mask = reinterpret_cast<WAVEFORMATEXTENSIBLE *>(mix)->dwChannelMask;
        else
            *mask = *channels == 1 ? SPEAKER_FRONT_CENTER : (*channels == 2 ? *mask : 0);
        CoTaskMemFree(mix);
    }
}

// The device's own format (sample type, channels), if Windows knows it.
bool nativeFormat(IMMDevice *dev, SampleFormat *f, WORD *channels, DWORD *mask)
{
    IPropertyStore *props = nullptr;
    bool ok = false;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &props))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(props->GetValue(kDeviceFormat, &v)) && v.vt == VT_BLOB && v.blob.cbSize >= sizeof(WAVEFORMATEX)) {
            const auto *w = reinterpret_cast<const WAVEFORMATEX *>(v.blob.pBlobData);
            *channels = w->nChannels;
            *mask = 0;
            if (w->wFormatTag == WAVE_FORMAT_EXTENSIBLE && v.blob.cbSize >= sizeof(WAVEFORMATEXTENSIBLE)) {
                const auto *x = reinterpret_cast<const WAVEFORMATEXTENSIBLE *>(w);
                *f = {x->SubFormat == kSubtypeFloat, w->wBitsPerSample, x->Samples.wValidBitsPerSample};
                *mask = x->dwChannelMask;
                ok = true;
            } else if (w->wFormatTag == WAVE_FORMAT_PCM || w->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) {
                *f = {w->wFormatTag == WAVE_FORMAT_IEEE_FLOAT, w->wBitsPerSample, w->wBitsPerSample};
                ok = true;
            }
        }
        PropVariantClear(&v);
        props->Release();
    }
    return ok;
}

// The best format the device accepts in exclusive mode at this rate: its own
// format first, then the usual ones (with and without speaker positions).
bool findFormat(IAudioClient *client, IMMDevice *dev, unsigned rate, WAVEFORMATEXTENSIBLE *out)
{
    auto accepts = [&](const SampleFormat &f, WORD channels, DWORD mask) {
        WAVEFORMATEXTENSIBLE w = makeFormat(f, rate, channels, mask);
        if (client->IsFormatSupported(AUDCLNT_SHAREMODE_EXCLUSIVE, &w.Format, nullptr) != S_OK)
            return false;
        *out = w;
        return true;
    };
    SampleFormat nf;
    WORD nch;
    DWORD nmask;
    if (nativeFormat(dev, &nf, &nch, &nmask) && accepts(nf, nch, nmask))
        return true;
    WORD channels;
    DWORD mask;
    channelLayout(client, &channels, &mask);
    for (DWORD m : {mask, DWORD(0)})
        for (const SampleFormat &f : kFormats)
            if (accepts(f, channels, m))
                return true;
    return false;
}

std::string utf8(const wchar_t *s)
{
    if (!s)
        return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, nullptr, 0, nullptr, nullptr);
    std::string r(n > 0 ? n - 1 : 0, '\0');
    if (n > 1)
        WideCharToMultiByte(CP_UTF8, 0, s, -1, r.data(), n, nullptr, nullptr);
    return r;
}

std::string friendlyName(IMMDevice *dev)
{
    IPropertyStore *props = nullptr;
    std::string name;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &props))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(props->GetValue(kFriendlyName, &v)) && v.vt == VT_LPWSTR)
            name = utf8(v.pwszVal);
        PropVariantClear(&v);
        props->Release();
    }
    return name;
}

std::wstring deviceId(IMMDevice *dev)
{
    LPWSTR id = nullptr;
    std::wstring r;
    if (SUCCEEDED(dev->GetId(&id)) && id) {
        r = id;
        CoTaskMemFree(id);
    }
    return r;
}

IMMDeviceEnumerator *enumerator()
{
    IMMDeviceEnumerator *e = nullptr;
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                     reinterpret_cast<void **>(&e));
    return e;
}

// Finds an active endpoint by its name and direction.
IMMDevice *findDevice(IMMDeviceEnumerator *e, const std::string &name, EDataFlow flow)
{
    IMMDeviceCollection *list = nullptr;
    IMMDevice *found = nullptr;
    if (FAILED(e->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &list)))
        return nullptr;
    UINT n = 0;
    list->GetCount(&n);
    for (UINT i = 0; i < n && !found; ++i) {
        IMMDevice *d = nullptr;
        if (SUCCEEDED(list->Item(i, &d))) {
            if (friendlyName(d) == name)
                found = d;
            else
                d->Release();
        }
    }
    list->Release();
    return found;
}

std::string describe(HRESULT hr)
{
    switch (hr) {
    case AUDCLNT_E_DEVICE_IN_USE:
        return "The device is used by another program in exclusive mode.";
    case AUDCLNT_E_EXCLUSIVE_MODE_NOT_ALLOWED:
        return "Exclusive mode is turned off for this device in the Windows sound settings.";
    case AUDCLNT_E_UNSUPPORTED_FORMAT:
        return "The device does not accept this sample rate in exclusive mode.";
    case AUDCLNT_E_DEVICE_INVALIDATED:
        return "The device was removed.";
    case AUDCLNT_E_ENDPOINT_CREATE_FAILED:
        return "Windows could not open the device.";
    default: {
        char buf[64];
        std::snprintf(buf, sizeof buf, "Windows audio error 0x%08lX.", static_cast<unsigned long>(hr));
        return buf;
    }
    }
}

// ---- sample conversion ----
void toFloat(const BYTE *src, const SampleFormat &f, unsigned devChannels, float *dst, unsigned channels,
             unsigned frames)
{
    const unsigned bytes = f.containerBits / 8;
    for (unsigned i = 0; i < frames; ++i) {
        const BYTE *frame = src + static_cast<size_t>(i) * devChannels * bytes;
        for (unsigned c = 0; c < channels; ++c) {
            const BYTE *p = frame + c * bytes;
            float v;
            if (f.isFloat) {
                std::memcpy(&v, p, 4);
            } else if (bytes == 4) {
                int32_t x;
                std::memcpy(&x, p, 4);
                v = static_cast<float>(x / 2147483648.0);
            } else if (bytes == 3) {
                const int32_t x = static_cast<int32_t>((static_cast<uint32_t>(p[0]) << 8) |
                                                       (static_cast<uint32_t>(p[1]) << 16) |
                                                       (static_cast<uint32_t>(p[2]) << 24));
                v = static_cast<float>(x / 2147483648.0);
            } else {
                int16_t x;
                std::memcpy(&x, p, 2);
                v = x / 32768.0f;
            }
            dst[static_cast<size_t>(i) * channels + c] = v;
        }
    }
}

void fromFloat(const float *src, unsigned channels, BYTE *dst, const SampleFormat &f, unsigned devChannels,
               unsigned frames)
{
    const unsigned bytes = f.containerBits / 8;
    std::memset(dst, 0, static_cast<size_t>(frames) * devChannels * bytes);
    const unsigned used = std::min(channels, devChannels);
    for (unsigned i = 0; i < frames; ++i) {
        BYTE *frame = dst + static_cast<size_t>(i) * devChannels * bytes;
        for (unsigned c = 0; c < used; ++c) {
            float v = src[static_cast<size_t>(i) * channels + c];
            BYTE *p = frame + c * bytes;
            if (f.isFloat) {
                std::memcpy(p, &v, 4);
                continue;
            }
            v = std::clamp(v, -1.0f, 1.0f);
            if (bytes == 4) {
                const int32_t x = static_cast<int32_t>(std::lrint(std::clamp(v * 2147483648.0, -2147483648.0, 2147483647.0)));
                std::memcpy(p, &x, 4);
            } else if (bytes == 3) {
                const int32_t x = static_cast<int32_t>(std::lrint(std::clamp(v * 8388608.0, -8388608.0, 8388607.0)));
                p[0] = static_cast<BYTE>(x);
                p[1] = static_cast<BYTE>(x >> 8);
                p[2] = static_cast<BYTE>(x >> 16);
            } else {
                const int16_t x = static_cast<int16_t>(std::lrint(std::clamp(v * 32768.0, -32768.0, 32767.0)));
                std::memcpy(p, &x, 2);
            }
        }
    }
}

SampleFormat sampleFormat(const WAVEFORMATEXTENSIBLE &w)
{
    return {w.SubFormat == kSubtypeFloat, w.Format.wBitsPerSample, w.Samples.wValidBitsPerSample};
}

}  // namespace

// ---------------------------------------------------------------- devices

std::vector<DeviceInfo> devices(std::string *error)
{
    std::vector<DeviceInfo> result;
    IMMDeviceEnumerator *e = enumerator();
    if (!e) {
        if (error)
            *error = "Windows audio is not available.";
        return result;
    }
    std::wstring defaultIn, defaultOut;
    IMMDevice *d = nullptr;
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(eCapture, eConsole, &d))) {
        defaultIn = deviceId(d);
        release(d);
    }
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eConsole, &d))) {
        defaultOut = deviceId(d);
        release(d);
    }
    unsigned index = 0;
    for (EDataFlow flow : {eCapture, eRender}) {
        IMMDeviceCollection *list = nullptr;
        if (FAILED(e->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &list)))
            continue;
        UINT n = 0;
        list->GetCount(&n);
        for (UINT i = 0; i < n; ++i) {
            IMMDevice *dev = nullptr;
            if (FAILED(list->Item(i, &dev)))
                continue;
            IAudioClient *client = nullptr;
            if (SUCCEEDED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                        reinterpret_cast<void **>(&client)))) {
                DeviceInfo info;
                info.id = index++;
                info.name = friendlyName(dev);
                // Channels of the format used in exclusive mode (48 kHz if possible):
                // it may differ from what the Windows mixer shows.
                WAVEFORMATEXTENSIBLE w;
                unsigned channels = 0;
                for (unsigned r : kRates)
                    if (findFormat(client, dev, r, &w)) {
                        info.sampleRates.push_back(r);
                        if (channels == 0 || r == 48000)
                            channels = w.Format.nChannels;
                    }
                (flow == eCapture ? info.inputChannels : info.outputChannels) = channels;
                const std::wstring id = deviceId(dev);
                info.isDefaultInput = flow == eCapture && id == defaultIn;
                info.isDefaultOutput = flow == eRender && id == defaultOut;
                if (!info.sampleRates.empty()) {
                    info.preferredSampleRate =
                        std::find(info.sampleRates.begin(), info.sampleRates.end(), 48000u) != info.sampleRates.end()
                            ? 48000u
                            : info.sampleRates.front();
                    if (!info.name.empty())
                        result.push_back(std::move(info));
                }
                client->Release();
            }
            dev->Release();
        }
        list->Release();
    }
    e->Release();
    if (result.empty() && error)
        *error = "No device accepts exclusive mode.";
    return result;
}

// ---------------------------------------------------------------- stream

struct ExclusiveStream::Impl {
    // One direction of the stream.
    struct Side {
        IAudioClient *client = nullptr;
        IAudioCaptureClient *capture = nullptr;
        IAudioRenderClient *render = nullptr;
        HANDLE event = nullptr;
        WAVEFORMATEXTENSIBLE format{};
        SampleFormat sample{};
        unsigned deviceChannels = 0;
        unsigned channels = 0;     // what the callback sees
        UINT32 bufferFrames = 0;
    };
    Side in, out;
    bool hasIn = false, hasOut = false;
    unsigned rate = 0;
    Callback callback = nullptr;
    void *user = nullptr;
    std::atomic<bool> *failed = nullptr;
    HANDLE stopEvent = nullptr;
    std::thread thread;
    std::atomic<bool> running{false};

    // Buffers made before the stream starts.
    std::vector<float> inBuf, outBuf;
    std::vector<float> fifo;  // output frames waiting for the device (duplex)
    size_t fifoFrames = 0, fifoRead = 0, fifoCount = 0;
    bool fifoPrimed = false;  // the input has delivered: an empty FIFO is a dropout from then on

    bool open(IMMDevice *dev, Side &s, bool capture, unsigned wantFrames, unsigned maxChannels, std::string *error);
    void close(Side &s);
    void run();
    void fifoPush(const float *src, unsigned frames, bool *dropout);
    void fifoPop(float *dst, unsigned frames, bool *dropout);
};

bool ExclusiveStream::Impl::open(IMMDevice *dev, Side &s, bool capture, unsigned wantFrames, unsigned maxChannels,
                                 std::string *error)
{
    auto activate = [&]() -> bool {
        return SUCCEEDED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                       reinterpret_cast<void **>(&s.client)));
    };
    if (!activate()) {
        *error = "Windows could not open the device.";
        return false;
    }
    if (!findFormat(s.client, dev, rate, &s.format)) {
        *error = describe(AUDCLNT_E_UNSUPPORTED_FORMAT);
        return false;
    }
    s.sample = sampleFormat(s.format);
    s.deviceChannels = s.format.Format.nChannels;
    s.channels = std::min(s.deviceChannels, maxChannels);

    REFERENCE_TIME defPeriod = 0, minPeriod = 0;
    s.client->GetDevicePeriod(&defPeriod, &minPeriod);
    REFERENCE_TIME period = static_cast<REFERENCE_TIME>(10000000.0 * wantFrames / rate + 0.5);
    // Not below the device's usual period (about 10 ms): some USB drivers report
    // a shorter minimum but lose data with it. Measuring does not need less.
    period = std::max(period, std::max(minPeriod, defPeriod));
    HRESULT hr = s.client->Initialize(AUDCLNT_SHAREMODE_EXCLUSIVE, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, period, period,
                                      &s.format.Format, nullptr);
    if (hr == AUDCLNT_E_BUFFER_SIZE_NOT_ALIGNED) {
        // The device wants another size: ask it, and start again with that.
        UINT32 frames = 0;
        s.client->GetBufferSize(&frames);
        release(s.client);
        if (!activate()) {
            *error = "Windows could not open the device.";
            return false;
        }
        period = static_cast<REFERENCE_TIME>(10000000.0 * frames / rate + 0.5);
        hr = s.client->Initialize(AUDCLNT_SHAREMODE_EXCLUSIVE, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, period, period,
                                  &s.format.Format, nullptr);
    }
    if (FAILED(hr)) {
        *error = describe(hr);
        return false;
    }
    s.client->GetBufferSize(&s.bufferFrames);
    s.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    s.client->SetEventHandle(s.event);
    hr = capture ? s.client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void **>(&s.capture))
                 : s.client->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void **>(&s.render));
    if (FAILED(hr)) {
        *error = describe(hr);
        return false;
    }
    return true;
}

void ExclusiveStream::Impl::close(Side &s)
{
    release(s.capture);
    release(s.render);
    release(s.client);
    if (s.event) {
        CloseHandle(s.event);
        s.event = nullptr;
    }
}

void ExclusiveStream::Impl::fifoPush(const float *src, unsigned frames, bool *dropout)
{
    const unsigned ch = out.channels;
    for (unsigned i = 0; i < frames; ++i) {
        if (fifoCount == fifoFrames) {  // full: drop the oldest
            fifoRead = (fifoRead + 1) % fifoFrames;
            --fifoCount;
            *dropout = true;
        }
        const size_t w = (fifoRead + fifoCount) % fifoFrames;
        std::memcpy(&fifo[w * ch], src + static_cast<size_t>(i) * ch, ch * sizeof(float));
        ++fifoCount;
    }
    fifoPrimed = true;
}

void ExclusiveStream::Impl::fifoPop(float *dst, unsigned frames, bool *dropout)
{
    const unsigned ch = out.channels;
    for (unsigned i = 0; i < frames; ++i) {
        if (fifoCount == 0) {
            std::memset(dst + static_cast<size_t>(i) * ch, 0, (frames - i) * ch * sizeof(float));
            if (fifoPrimed)  // not before the first input: the output may come first at the start
                *dropout = true;
            return;
        }
        std::memcpy(dst + static_cast<size_t>(i) * ch, &fifo[fifoRead * ch], ch * sizeof(float));
        fifoRead = (fifoRead + 1) % fifoFrames;
        --fifoCount;
    }
}

void ExclusiveStream::Impl::run()
{
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    DWORD taskIndex = 0;
    HANDLE task = AvSetMmThreadCharacteristicsW(L"Pro Audio", &taskIndex);

    HANDLE handles[3];
    DWORD count = 0;
    handles[count++] = stopEvent;
    const DWORD inSlot = hasIn ? count : MAXDWORD;
    if (hasIn)
        handles[count++] = in.event;
    const DWORD outSlot = hasOut ? count : MAXDWORD;
    if (hasOut)
        handles[count++] = out.event;

    bool dropout = false;
    bool ok = true;
    int timeouts = 0;
    // The first half second: the device settles (the first packet is often marked
    // discontinuous, input and output start a little apart): not a dropout.
    std::int64_t warmupFrames = rate / 2;
    while (ok) {
        const DWORD r = WaitForMultipleObjects(count, handles, FALSE, 1000);
        if (r == WAIT_OBJECT_0)
            break;
        if (r == WAIT_TIMEOUT) {
            if (++timeouts >= 3) {  // the device stopped sending events
                ok = false;
                break;
            }
            continue;
        }
        timeouts = 0;
        const DWORD slot = r - WAIT_OBJECT_0;
        if (slot == inSlot) {
            UINT32 packet = 0;
            while (ok && SUCCEEDED(in.capture->GetNextPacketSize(&packet)) && packet > 0) {
                BYTE *data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                const HRESULT hr = in.capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
                if (FAILED(hr)) {
                    ok = false;
                    break;
                }
                frames = std::min<UINT32>(frames, in.bufferFrames);
                if (flags & AUDCLNT_BUFFERFLAGS_SILENT)
                    std::memset(inBuf.data(), 0, static_cast<size_t>(frames) * in.channels * sizeof(float));
                else
                    toFloat(data, in.sample, in.deviceChannels, inBuf.data(), in.channels, frames);
                if (flags & AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY)
                    dropout = true;
                in.capture->ReleaseBuffer(frames);
                // The input drives the callback; what it plays waits in the FIFO.
                if (warmupFrames > 0) {
                    warmupFrames -= frames;
                    dropout = false;
                }
                callback(inBuf.data(), hasOut ? outBuf.data() : nullptr, frames, dropout, user);
                dropout = false;
                if (hasOut)
                    fifoPush(outBuf.data(), frames, &dropout);
            }
        } else if (slot == outSlot) {
            BYTE *data = nullptr;
            if (FAILED(out.render->GetBuffer(out.bufferFrames, &data))) {
                ok = false;
                break;
            }
            if (hasIn) {
                fifoPop(outBuf.data(), out.bufferFrames, &dropout);
            } else {
                if (warmupFrames > 0) {
                    warmupFrames -= out.bufferFrames;
                    dropout = false;
                }
                callback(nullptr, outBuf.data(), out.bufferFrames, dropout, user);
                dropout = false;
            }
            fromFloat(outBuf.data(), out.channels, data, out.sample, out.deviceChannels, out.bufferFrames);
            out.render->ReleaseBuffer(out.bufferFrames, 0);
        }
    }
    if (!ok && failed)
        failed->store(true);
    if (task)
        AvRevertMmThreadCharacteristics(task);
    CoUninitialize();
}

ExclusiveStream::ExclusiveStream() : d_(std::make_unique<Impl>()) {}

ExclusiveStream::~ExclusiveStream() { stop(); }

bool ExclusiveStream::start(const std::string &inputName, const std::string &outputName, unsigned sampleRate,
                            unsigned bufferFrames, unsigned maxChannels, Callback callback, void *user,
                            std::atomic<bool> *failed, std::string *error)
{
    stop();
    Impl &d = *d_;
    std::string dummy;
    std::string &err = error ? *error : dummy;
    d.rate = sampleRate;
    d.callback = callback;
    d.user = user;
    d.failed = failed;
    d.hasIn = !inputName.empty();
    d.hasOut = !outputName.empty();

    IMMDeviceEnumerator *e = enumerator();
    if (!e) {
        err = "Windows audio is not available.";
        return false;
    }
    bool ok = true;
    for (int side = 0; side < 2 && ok; ++side) {
        const bool capture = side == 0;
        if (capture ? !d.hasIn : !d.hasOut)
            continue;
        IMMDevice *dev = findDevice(e, capture ? inputName : outputName, capture ? eCapture : eRender);
        if (!dev) {
            err = "The device was not found.";
            ok = false;
            break;
        }
        ok = d.open(dev, capture ? d.in : d.out, capture, bufferFrames, maxChannels, &err);
        dev->Release();
    }
    e->Release();
    if (!ok) {
        d.close(d.in);
        d.close(d.out);
        return false;
    }

    // Buffers for the audio thread, made now.
    const UINT32 frames = std::max(d.hasIn ? d.in.bufferFrames : 0u, d.hasOut ? d.out.bufferFrames : 0u);
    d.inBuf.assign(static_cast<size_t>(frames) * std::max(1u, d.in.channels), 0.0f);
    d.outBuf.assign(static_cast<size_t>(frames) * std::max(1u, d.out.channels), 0.0f);
    d.fifoFrames = d.hasIn && d.hasOut ? static_cast<size_t>(frames) * 8 : 1;
    d.fifo.assign(d.fifoFrames * std::max(1u, d.out.channels), 0.0f);
    d.fifoRead = 0;
    d.fifoCount = 0;
    d.fifoPrimed = false;
    if (d.hasIn && d.hasOut) {  // one period of silence so the output does not start empty
        bool unused = false;
        std::vector<float> silence(static_cast<size_t>(d.out.bufferFrames) * d.out.channels, 0.0f);
        d.fifoPush(silence.data(), d.out.bufferFrames, &unused);
    }
    // The output starts with one buffer of silence (exclusive mode needs it filled before starting).
    if (d.hasOut) {
        BYTE *data = nullptr;
        if (SUCCEEDED(d.out.render->GetBuffer(d.out.bufferFrames, &data)))
            d.out.render->ReleaseBuffer(d.out.bufferFrames, AUDCLNT_BUFFERFLAGS_SILENT);
    }

    d.stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HRESULT hr = S_OK;
    if (d.hasIn)
        hr = d.in.client->Start();
    if (SUCCEEDED(hr) && d.hasOut)
        hr = d.out.client->Start();
    if (FAILED(hr)) {
        err = describe(hr);
        stop();
        return false;
    }
    d.running = true;
    d.thread = std::thread([&d] { d.run(); });
    return true;
}

void ExclusiveStream::stop()
{
    Impl &d = *d_;
    if (d.thread.joinable()) {
        SetEvent(d.stopEvent);
        d.thread.join();
    }
    if (d.in.client)
        d.in.client->Stop();
    if (d.out.client)
        d.out.client->Stop();
    d.close(d.in);
    d.close(d.out);
    if (d.stopEvent) {
        CloseHandle(d.stopEvent);
        d.stopEvent = nullptr;
    }
    d.running = false;
}

bool ExclusiveStream::isRunning() const { return d_->running; }
unsigned ExclusiveStream::sampleRate() const { return d_->rate; }
unsigned ExclusiveStream::bufferFrames() const
{
    return d_->hasIn ? d_->in.bufferFrames : (d_->hasOut ? d_->out.bufferFrames : 0);
}
unsigned ExclusiveStream::inputChannels() const { return d_->hasIn ? d_->in.channels : 0; }
unsigned ExclusiveStream::outputChannels() const { return d_->hasOut ? d_->out.channels : 0; }

}  // namespace ap::audio::wasapi
