// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the certificate of the web viewer (HTTPS). Made on this
// computer the first time it is needed (self-signed: browsers warn once), kept
// in the application's data folder and made again shortly before it expires.
//
// Making a key and a certificate needs the system's crypto library:
// WebCertificateWin.cpp (Windows CNG) and WebCertificateOpenSsl.cpp (Linux).
#pragma once

#include <QByteArray>
#include <QSslCertificate>
#include <QSslKey>
#include <QString>
#include <QStringList>

namespace ap::app::webcert {

struct Identity {
    QSslCertificate certificate;
    QSslKey key;  // may be empty with Windows' TLS: the key then travels with the certificate
};

// The saved certificate, or a new one when there is none or it expires soon.
// The certificate names this computer and its present IPv4 addresses.
bool loadOrCreate(Identity *out, QString *error);

// Makes a new one in the given file (for tests: not the user's file).
bool create(const QString &file, Identity *out, QString *error);
bool load(const QString &file, Identity *out, QString *error);

// SHA-256 of the certificate, "AB:CD:…" as browsers show it.
QString fingerprint(const QSslCertificate &certificate);

// Chooses the system's TLS on Windows (before anything uses TLS).
void selectBackend();

// ---- by platform ----
// A PKCS #12 file with a new RSA key and a self-signed certificate.
QByteArray createPkcs12(const QStringList &ipv4, const QStringList &dnsNames, int days,
                        const QByteArray &password, QString *error);
// Protects the saved file (Windows: only this user can read it).
QByteArray protect(const QByteArray &data);
QByteArray unprotect(const QByteArray &data, bool *ok);

}  // namespace ap::app::webcert
