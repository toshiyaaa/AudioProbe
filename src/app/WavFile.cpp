// SPDX-License-Identifier: GPL-3.0-only
#include "app/WavFile.h"

#include <QCoreApplication>
#include <QFile>
#include <QSaveFile>

#include <cstring>

namespace ap::app::wav {

namespace {

void put16(QByteArray &b, quint16 v)
{
    b.append(static_cast<char>(v & 0xff));
    b.append(static_cast<char>(v >> 8));
}
void put32(QByteArray &b, quint32 v)
{
    for (int i = 0; i < 4; ++i)
        b.append(static_cast<char>((v >> (8 * i)) & 0xff));
}
quint32 get(const uchar *p, int bytes)
{
    quint32 v = 0;
    for (int i = 0; i < bytes; ++i)
        v |= static_cast<quint32>(p[i]) << (8 * i);
    return v;
}

QString tr(const char *s) { return QCoreApplication::translate("ap::app::wav", s); }

}  // namespace

bool write(const QString &path, const std::vector<float> &samples, double sampleRate, QString *error)
{
    const auto rate = static_cast<quint32>(sampleRate + 0.5);
    const auto dataBytes = static_cast<quint32>(samples.size() * 4);
    QByteArray b;
    b.reserve(static_cast<int>(dataBytes) + 64);
    b.append("RIFF");
    put32(b, 4 + (8 + 16) + (8 + 4) + (8 + dataBytes));
    b.append("WAVE");
    b.append("fmt ");
    put32(b, 16);
    put16(b, 3);  // IEEE float
    put16(b, 1);
    put32(b, rate);
    put32(b, rate * 4);
    put16(b, 4);
    put16(b, 32);
    b.append("fact");
    put32(b, 4);
    put32(b, static_cast<quint32>(samples.size()));
    b.append("data");
    put32(b, dataBytes);
    for (float f : samples) {
        quint32 u;
        std::memcpy(&u, &f, 4);
        put32(b, u);
    }
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(b) != b.size() || !file.commit()) {
        if (error)
            *error = file.errorString();
        return false;
    }
    return true;
}

bool read(const QString &path, std::vector<std::vector<float>> *channels, double *sampleRate, QString *error)
{
    auto fail = [&](const QString &e) {
        if (error)
            *error = e;
        return false;
    };
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return fail(file.errorString());
    const QByteArray all = file.readAll();
    const auto *d = reinterpret_cast<const uchar *>(all.constData());
    const auto size = static_cast<std::size_t>(all.size());
    if (size < 12 || std::memcmp(d, "RIFF", 4) != 0 || std::memcmp(d + 8, "WAVE", 4) != 0)
        return fail(tr("This is not a WAV file."));
    int format = 0, nch = 0, bits = 0;
    quint32 rate = 0;
    const uchar *data = nullptr;
    std::size_t dataSize = 0;
    std::size_t pos = 12;
    while (pos + 8 <= size) {
        const uchar *c = d + pos;
        const std::size_t len = get(c + 4, 4);
        const std::size_t body = pos + 8;
        if (std::memcmp(c, "fmt ", 4) == 0 && len >= 16 && body + 16 <= size) {
            format = static_cast<int>(get(d + body, 2));
            nch = static_cast<int>(get(d + body + 2, 2));
            rate = get(d + body + 4, 4);
            bits = static_cast<int>(get(d + body + 14, 2));
            if (format == 0xfffe && len >= 40 && body + 26 <= size)
                format = static_cast<int>(get(d + body + 24, 2));  // sub-format GUID starts with the format code
        } else if (std::memcmp(c, "data", 4) == 0) {
            data = d + body;
            dataSize = std::min(len, size - body);
            break;
        }
        pos = body + len + (len & 1);
    }
    if (!data || nch <= 0 || rate == 0)
        return fail(tr("The WAV file has no audio data."));
    const bool isFloat = format == 3 && (bits == 32 || bits == 64);
    const bool isPcm = format == 1 && (bits == 16 || bits == 24 || bits == 32);
    if (!isFloat && !isPcm)
        return fail(tr("This kind of WAV file cannot be read (%1-bit, format %2).").arg(bits).arg(format));
    const int bytes = bits / 8;
    const std::size_t frames = dataSize / (static_cast<std::size_t>(bytes) * static_cast<std::size_t>(nch));
    channels->assign(static_cast<std::size_t>(nch), std::vector<float>(frames));
    for (std::size_t f = 0; f < frames; ++f)
        for (int ch = 0; ch < nch; ++ch) {
            const uchar *p = data + (f * static_cast<std::size_t>(nch) + static_cast<std::size_t>(ch)) * static_cast<std::size_t>(bytes);
            float v;
            if (isFloat && bits == 32) {
                const quint32 u = get(p, 4);
                std::memcpy(&v, &u, 4);
            } else if (isFloat) {
                quint64 u = 0;
                for (int i = 0; i < 8; ++i)
                    u |= static_cast<quint64>(p[i]) << (8 * i);
                double dv;
                std::memcpy(&dv, &u, 8);
                v = static_cast<float>(dv);
            } else if (bits == 16) {
                v = static_cast<float>(static_cast<qint16>(get(p, 2))) / 32768.0f;
            } else if (bits == 24) {
                qint32 s = static_cast<qint32>(get(p, 3) << 8) >> 8;
                v = static_cast<float>(s) / 8388608.0f;
            } else {
                v = static_cast<float>(static_cast<double>(static_cast<qint32>(get(p, 4))) / 2147483648.0);
            }
            (*channels)[static_cast<std::size_t>(ch)][f] = v;
        }
    *sampleRate = rate;
    return true;
}

}  // namespace ap::app::wav
