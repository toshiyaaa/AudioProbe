// SPDX-License-Identifier: GPL-3.0-only
// The web viewer's certificate on Windows: CNG makes the RSA key, CryptoAPI
// the self-signed certificate and the PKCS #12 file, DPAPI protects it.
#include "app/WebCertificate.h"

#include <QHostAddress>
#include <QUuid>

#include <string>
#include <vector>

#include <windows.h>
#include <wincrypt.h>
#include <ncrypt.h>

namespace ap::app::webcert {
namespace {

QString failure(const char *what, unsigned long code)
{
    return QStringLiteral("%1 (0x%2)").arg(QLatin1String(what)).arg(code, 8, 16, QLatin1Char('0'));
}

FILETIME shifted(const FILETIME &base, long long days)
{
    ULARGE_INTEGER u;
    u.LowPart = base.dwLowDateTime;
    u.HighPart = base.dwHighDateTime;
    u.QuadPart += static_cast<unsigned long long>(days * 24LL * 3600LL * 10000000LL);
    return FILETIME{u.LowPart, u.HighPart};
}

}  // namespace

QByteArray createPkcs12(const QStringList &ipv4, const QStringList &dnsNames, int days, const QByteArray &password,
                        QString *error)
{
    NCRYPT_PROV_HANDLE prov = 0;
    NCRYPT_KEY_HANDLE key = 0;
    PCCERT_CONTEXT cert = nullptr;
    HCERTSTORE store = nullptr;
    BYTE *san = nullptr;
    BYTE *eku = nullptr;
    QByteArray result;
    // A key container that only lives while the file is made.
    const std::wstring container =
        L"AudioProbe web viewer " + QUuid::createUuid().toString(QUuid::WithoutBraces).toStdWString();

    auto finish = [&] {
        if (cert)
            CertFreeCertificateContext(cert);
        if (store)
            CertCloseStore(store, 0);
        if (key)
            NCryptDeleteKey(key, 0);  // also frees the handle
        if (prov)
            NCryptFreeObject(prov);
        if (san)
            LocalFree(san);
        if (eku)
            LocalFree(eku);
    };

    do {
        SECURITY_STATUS st = NCryptOpenStorageProvider(&prov, MS_KEY_STORAGE_PROVIDER, 0);
        if (st != ERROR_SUCCESS) {
            *error = failure("NCryptOpenStorageProvider", st);
            break;
        }
        st = NCryptCreatePersistedKey(prov, &key, BCRYPT_RSA_ALGORITHM, container.c_str(), 0, NCRYPT_OVERWRITE_KEY_FLAG);
        if (st != ERROR_SUCCESS) {
            *error = failure("NCryptCreatePersistedKey", st);
            break;
        }
        DWORD bits = 2048;
        NCryptSetProperty(key, NCRYPT_LENGTH_PROPERTY, reinterpret_cast<PBYTE>(&bits), sizeof bits, 0);
        DWORD exportPolicy = NCRYPT_ALLOW_EXPORT_FLAG | NCRYPT_ALLOW_PLAINTEXT_EXPORT_FLAG;
        NCryptSetProperty(key, NCRYPT_EXPORT_POLICY_PROPERTY, reinterpret_cast<PBYTE>(&exportPolicy),
                          sizeof exportPolicy, NCRYPT_PERSIST_FLAG);
        st = NCryptFinalizeKey(key, 0);
        if (st != ERROR_SUCCESS) {
            *error = failure("NCryptFinalizeKey", st);
            break;
        }

        // Subject.
        const wchar_t *subject = L"CN=AudioProbe web viewer";
        DWORD subjectSize = 0;
        if (!CertStrToNameW(X509_ASN_ENCODING, subject, CERT_X500_NAME_STR, nullptr, nullptr, &subjectSize, nullptr)) {
            *error = failure("CertStrToName", GetLastError());
            break;
        }
        std::vector<BYTE> subjectData(subjectSize);
        CertStrToNameW(X509_ASN_ENCODING, subject, CERT_X500_NAME_STR, nullptr, subjectData.data(), &subjectSize, nullptr);
        CERT_NAME_BLOB subjectBlob{subjectSize, subjectData.data()};

        // Names of this computer: addresses and host names.
        std::vector<std::vector<BYTE>> ipData;
        std::vector<std::wstring> dnsData;
        for (const QString &ip : ipv4) {
            const quint32 v = QHostAddress(ip).toIPv4Address();
            ipData.push_back({static_cast<BYTE>(v >> 24), static_cast<BYTE>(v >> 16), static_cast<BYTE>(v >> 8),
                              static_cast<BYTE>(v)});
        }
        for (const QString &n : dnsNames)
            dnsData.push_back(n.toStdWString());
        std::vector<CERT_ALT_NAME_ENTRY> entries;
        for (auto &d : ipData) {
            CERT_ALT_NAME_ENTRY e{};
            e.dwAltNameChoice = CERT_ALT_NAME_IP_ADDRESS;
            e.IPAddress = CRYPT_DATA_BLOB{static_cast<DWORD>(d.size()), d.data()};
            entries.push_back(e);
        }
        for (auto &d : dnsData) {
            CERT_ALT_NAME_ENTRY e{};
            e.dwAltNameChoice = CERT_ALT_NAME_DNS_NAME;
            e.pwszDNSName = d.data();
            entries.push_back(e);
        }
        CERT_ALT_NAME_INFO altNames{static_cast<DWORD>(entries.size()), entries.data()};
        DWORD sanSize = 0;
        if (!CryptEncodeObjectEx(X509_ASN_ENCODING, X509_ALTERNATE_NAME, &altNames, CRYPT_ENCODE_ALLOC_FLAG, nullptr,
                                 &san, &sanSize)) {
            *error = failure("CryptEncodeObjectEx (names)", GetLastError());
            break;
        }
        LPSTR usages[] = {const_cast<LPSTR>(szOID_PKIX_KP_SERVER_AUTH)};
        CERT_ENHKEY_USAGE usage{1, usages};
        DWORD ekuSize = 0;
        if (!CryptEncodeObjectEx(X509_ASN_ENCODING, X509_ENHANCED_KEY_USAGE, &usage, CRYPT_ENCODE_ALLOC_FLAG, nullptr,
                                 &eku, &ekuSize)) {
            *error = failure("CryptEncodeObjectEx (usage)", GetLastError());
            break;
        }
        CERT_EXTENSION ext[2] = {{const_cast<LPSTR>(szOID_SUBJECT_ALT_NAME2), FALSE, {sanSize, san}},
                                 {const_cast<LPSTR>(szOID_ENHANCED_KEY_USAGE), FALSE, {ekuSize, eku}}};
        CERT_EXTENSIONS extensions{2, ext};

        CRYPT_ALGORITHM_IDENTIFIER algorithm{const_cast<LPSTR>(szOID_RSA_SHA256RSA), {0, nullptr}};
        CRYPT_KEY_PROV_INFO provInfo{};
        provInfo.pwszContainerName = const_cast<LPWSTR>(container.c_str());
        provInfo.pwszProvName = const_cast<LPWSTR>(MS_KEY_STORAGE_PROVIDER);
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        const FILETIME from = shifted(now, -1);  // clocks of phones are not exact
        const FILETIME until = shifted(now, days);
        SYSTEMTIME start, end;
        FileTimeToSystemTime(&from, &start);
        FileTimeToSystemTime(&until, &end);
        cert = CertCreateSelfSignCertificate(key, &subjectBlob, 0, &provInfo, &algorithm, &start, &end, &extensions);
        if (!cert) {
            *error = failure("CertCreateSelfSignCertificate", GetLastError());
            break;
        }

        store = CertOpenStore(CERT_STORE_PROV_MEMORY, 0, 0, 0, nullptr);
        if (!store || !CertAddCertificateContextToStore(store, cert, CERT_STORE_ADD_ALWAYS, nullptr)) {
            *error = failure("CertAddCertificateContextToStore", GetLastError());
            break;
        }
        const std::wstring pass = QString::fromUtf8(password).toStdWString();
        CRYPT_DATA_BLOB pfx{0, nullptr};
        const DWORD flags = EXPORT_PRIVATE_KEYS | REPORT_NOT_ABLE_TO_EXPORT_PRIVATE_KEY;
        if (!PFXExportCertStoreEx(store, &pfx, pass.c_str(), nullptr, flags)) {
            *error = failure("PFXExportCertStoreEx", GetLastError());
            break;
        }
        result.resize(static_cast<qsizetype>(pfx.cbData));
        pfx.pbData = reinterpret_cast<BYTE *>(result.data());
        if (!PFXExportCertStoreEx(store, &pfx, pass.c_str(), nullptr, flags)) {
            *error = failure("PFXExportCertStoreEx", GetLastError());
            result.clear();
            break;
        }
        result.resize(static_cast<qsizetype>(pfx.cbData));
    } while (false);

    finish();
    return result;
}

QByteArray protect(const QByteArray &data)
{
    DATA_BLOB in{static_cast<DWORD>(data.size()), reinterpret_cast<BYTE *>(const_cast<char *>(data.constData()))};
    DATA_BLOB out{0, nullptr};
    if (!CryptProtectData(&in, L"AudioProbe web viewer", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return {};
    QByteArray r(reinterpret_cast<const char *>(out.pbData), static_cast<qsizetype>(out.cbData));
    LocalFree(out.pbData);
    return r;
}

QByteArray unprotect(const QByteArray &data, bool *ok)
{
    DATA_BLOB in{static_cast<DWORD>(data.size()), reinterpret_cast<BYTE *>(const_cast<char *>(data.constData()))};
    DATA_BLOB out{0, nullptr};
    *ok = CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out) != FALSE;
    if (!*ok)
        return {};
    QByteArray r(reinterpret_cast<const char *>(out.pbData), static_cast<qsizetype>(out.cbData));
    LocalFree(out.pbData);
    return r;
}

}  // namespace ap::app::webcert
