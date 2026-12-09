// SPDX-License-Identifier: GPL-3.0-only
#include "app/WebCertificate.h"

#include <QBuffer>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHostAddress>
#include <QHostInfo>
#include <QNetworkInterface>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSslSocket>
#include <QStandardPaths>

namespace ap::app::webcert {
namespace {
constexpr int kDays = 825;        // the longest that phones accept for a server certificate
constexpr int kRenewDays = 30;    // made again this long before it expires
const QByteArray kPassword = QByteArrayLiteral("AudioProbe web viewer");

QString defaultFile()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/web-viewer.p12");
}
}  // namespace

void selectBackend()
{
#ifdef Q_OS_WIN
    // Windows' own TLS: nothing to ship, and it reads what CNG makes.
    if (QSslSocket::availableBackends().contains(QStringLiteral("schannel")))
        QSslSocket::setActiveBackend(QStringLiteral("schannel"));
#endif
}

bool load(const QString &file, Identity *out, QString *error)
{
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    bool ok = false;
    QByteArray data = unprotect(f.readAll(), &ok);
    if (!ok) {
        if (error)
            *error = QStringLiteral("cannot read the saved certificate");
        return false;
    }
    QBuffer buf(&data);
    buf.open(QIODevice::ReadOnly);
    Identity id;
    if (!QSslCertificate::importPkcs12(&buf, &id.key, &id.certificate, nullptr, kPassword) || id.certificate.isNull()) {
        if (error)
            *error = QStringLiteral("the saved certificate is damaged");
        return false;
    }
    *out = id;
    return true;
}

bool create(const QString &file, Identity *out, QString *error)
{
    QStringList ips{QStringLiteral("127.0.0.1")};
    for (const QHostAddress &a : QNetworkInterface::allAddresses())
        if (a.protocol() == QAbstractSocket::IPv4Protocol && !a.isLoopback() && !a.isLinkLocal())
            ips << a.toString();
    ips.removeDuplicates();
    QStringList names{QStringLiteral("localhost")};
    const QString host = QHostInfo::localHostName();
    static const QRegularExpression valid(QStringLiteral("^[A-Za-z0-9-]{1,63}$"));
    if (valid.match(host).hasMatch())
        names << host;

    const QByteArray p12 = createPkcs12(ips, names, kDays, kPassword, error);
    if (p12.isEmpty())
        return false;
    QDir().mkpath(QFileInfo(file).absolutePath());
    QSaveFile f(file);
    if (!f.open(QIODevice::WriteOnly) || f.write(protect(p12)) < 0 || !f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    // Only this user may read the key.
    QFile::setPermissions(file, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    return load(file, out, error);
}

bool loadOrCreate(Identity *out, QString *error)
{
    const QString file = defaultFile();
    Identity id;
    if (QFile::exists(file) && load(file, &id, nullptr) &&
        id.certificate.expiryDate() > QDateTime::currentDateTimeUtc().addDays(kRenewDays)) {
        *out = id;
        return true;
    }
    return create(file, out, error);
}

QString fingerprint(const QSslCertificate &certificate)
{
    const QByteArray hex = certificate.digest(QCryptographicHash::Sha256).toHex().toUpper();
    QStringList pairs;
    for (qsizetype i = 0; i < hex.size(); i += 2)
        pairs << QString::fromLatin1(hex.mid(i, 2));
    return pairs.join(QLatin1Char(':'));
}

}  // namespace ap::app::webcert
