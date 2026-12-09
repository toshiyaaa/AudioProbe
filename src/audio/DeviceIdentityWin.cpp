// SPDX-License-Identifier: GPL-3.0-only
// Windows: the hardware behind an audio endpoint. An endpoint's topology
// connects to the driver's filter (the chip or USB function); its device
// path, without the interface part, is the same for the input and output
// endpoints of one piece of hardware ("Line (UR22C)" in and out) and differs
// between two pieces of hardware, also inside one PC (onboard speakers and a
// separate microphone array).
#include "audio/DeviceIdentity.h"

#include <algorithm>
#include <cwctype>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <devicetopology.h>
#include <mmdeviceapi.h>

namespace ap::audio::detail {
namespace {

// PKEY_Device_FriendlyName (defined here: no extra library needed).
const PROPERTYKEY kFriendlyName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

template <class T> void release(T *&p)
{
    if (p) {
        p->Release();
        p = nullptr;
    }
}

std::string utf8(const wchar_t *s)
{
    if (!s)
        return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1)
        return {};
    std::string r(static_cast<std::size_t>(n - 1), '\0');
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

// "{2}.\?\usb#vid_0499&pid_172f&mi_00#7&2a&0&0000#{6994ad04-...}\elineouttopo"
// -> "usb#vid_0499&pid_172f&mi_00#7&2a&0&0000"
std::string hardwareOf(std::wstring id)
{
    std::transform(id.begin(), id.end(), id.begin(), [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    if (const auto p = id.find(L"\\?\\"); p != std::wstring::npos)
        id = id.substr(p + 4);
    if (const auto p = id.find(L"#{"); p != std::wstring::npos)
        id = id.substr(0, p);
    return utf8(id.c_str());
}

// The device path of the driver filter the endpoint is connected to.
std::string filterKey(IMMDevice *dev)
{
    IDeviceTopology *topology = nullptr;
    IConnector *connector = nullptr, *other = nullptr;
    IPart *part = nullptr;
    IDeviceTopology *filter = nullptr;
    std::string key;
    if (SUCCEEDED(dev->Activate(__uuidof(IDeviceTopology), CLSCTX_ALL, nullptr, reinterpret_cast<void **>(&topology))) &&
        SUCCEEDED(topology->GetConnector(0, &connector)) && SUCCEEDED(connector->GetConnectedTo(&other)) &&
        SUCCEEDED(other->QueryInterface(__uuidof(IPart), reinterpret_cast<void **>(&part))) &&
        SUCCEEDED(part->GetTopologyObject(&filter))) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(filter->GetDeviceId(&id)) && id) {
            key = hardwareOf(id);
            CoTaskMemFree(id);
        }
    }
    release(filter);
    release(part);
    release(other);
    release(connector);
    release(topology);
    return key;
}

}  // namespace

std::string hardwareKey(const ApiInfo &api, const std::string &name, bool input)
{
    if (api.kind != ApiKind::Wasapi && api.kind != ApiKind::WasapiExclusive && api.kind != ApiKind::DirectSound)
        return {};  // a manufacturer's driver opens one device; the names decide
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    IMMDeviceEnumerator *enumerator = nullptr;
    IMMDeviceCollection *list = nullptr;
    std::string key;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                   reinterpret_cast<void **>(&enumerator))) &&
        SUCCEEDED(enumerator->EnumAudioEndpoints(input ? eCapture : eRender, DEVICE_STATE_ACTIVE, &list))) {
        UINT n = 0;
        list->GetCount(&n);
        IMMDevice *prefixMatch = nullptr;
        for (UINT i = 0; i < n && key.empty(); ++i) {
            IMMDevice *d = nullptr;
            if (FAILED(list->Item(i, &d)))
                continue;
            const std::string endpoint = friendlyName(d);
            if (endpoint == name) {
                key = filterKey(d);
            } else if (!prefixMatch && api.kind == ApiKind::DirectSound && name.size() >= 16 &&
                       endpoint.compare(0, name.size(), name) == 0) {
                prefixMatch = d;  // DirectSound shortens long names
                d = nullptr;
            }
            release(d);
        }
        if (key.empty() && prefixMatch)
            key = filterKey(prefixMatch);
        release(prefixMatch);
    }
    release(list);
    release(enumerator);
    if (init == S_OK || init == S_FALSE)
        CoUninitialize();
    return key;
}

}  // namespace ap::audio::detail
