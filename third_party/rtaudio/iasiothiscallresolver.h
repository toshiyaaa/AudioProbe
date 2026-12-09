// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe: RtAudio includes this header for its ASIO code. It is only
// needed by 32-bit GCC builds (which call the driver's methods with another
// convention); AudioProbe builds 64-bit Windows with MSVC, so it is empty.
#pragma once
#if defined(__GNUC__) && !defined(_WIN64)
#error "32-bit GCC builds need the thiscall resolver, which AudioProbe does not bundle"
#endif
