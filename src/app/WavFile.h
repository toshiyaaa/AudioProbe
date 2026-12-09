// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - WAV files: write an impulse response (32-bit float), read
// audio (PCM 16/24/32 bit, float 32/64 bit, any number of channels).
#pragma once

#include <QString>

#include <vector>

namespace ap::app::wav {

bool write(const QString &path, const std::vector<float> &samples, double sampleRate, QString *error);

// channels: one vector per channel.
bool read(const QString &path, std::vector<std::vector<float>> *channels, double *sampleRate, QString *error);

}  // namespace ap::app::wav
