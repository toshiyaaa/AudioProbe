// SPDX-License-Identifier: GPL-3.0-only
// The web viewer's certificate on Linux: OpenSSL 3 makes the RSA key, the
// self-signed certificate and the PKCS #12 file. The file is readable only by
// the user (permissions set by the caller).
#include "app/WebCertificate.h"

#include <openssl/bio.h>
#include <openssl/bn.h>
#include <openssl/evp.h>
#include <openssl/pkcs12.h>
#include <openssl/rand.h>
#include <openssl/rsa.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>

#include <utility>

namespace ap::app::webcert {

QByteArray createPkcs12(const QStringList &ipv4, const QStringList &dnsNames, int days, const QByteArray &password,
                        QString *error)
{
    EVP_PKEY *key = EVP_RSA_gen(2048);
    X509 *cert = X509_new();
    PKCS12 *p12 = nullptr;
    BIO *bio = nullptr;
    QByteArray result;
    do {
        if (!key || !cert) {
            *error = QStringLiteral("OpenSSL: cannot make a key");
            break;
        }
        X509_set_version(cert, 2);  // version 3
        unsigned char serial[16];
        RAND_bytes(serial, sizeof serial);
        serial[0] &= 0x7f;  // positive
        BIGNUM *bn = BN_bin2bn(serial, sizeof serial, nullptr);
        ASN1_INTEGER *sn = BN_to_ASN1_INTEGER(bn, nullptr);
        X509_set_serialNumber(cert, sn);
        ASN1_INTEGER_free(sn);
        BN_free(bn);
        X509_gmtime_adj(X509_getm_notBefore(cert), -24L * 3600L);  // clocks of phones are not exact
        X509_gmtime_adj(X509_getm_notAfter(cert), static_cast<long>(days) * 24L * 3600L);
        X509_set_pubkey(cert, key);
        // A name of its own (OpenSSL 4 returns the certificate's name as const).
        X509_NAME *name = X509_NAME_new();
        X509_NAME_add_entry_by_txt(name, "CN", MBSTRING_UTF8,
                                   reinterpret_cast<const unsigned char *>("AudioProbe web viewer"), -1, -1, 0);
        X509_set_subject_name(cert, name);
        X509_set_issuer_name(cert, name);
        X509_NAME_free(name);

        X509V3_CTX ctx;
        X509V3_set_ctx_nodb(&ctx);
        X509V3_set_ctx(&ctx, cert, cert, nullptr, nullptr, 0);
        QStringList alt;
        for (const QString &ip : ipv4)
            alt << QStringLiteral("IP:") + ip;
        for (const QString &n : dnsNames)
            alt << QStringLiteral("DNS:") + n;
        const QByteArray altText = alt.join(QLatin1Char(',')).toLatin1();
        bool extOk = true;
        for (auto [nid, value] : {std::pair<int, const char *>{NID_subject_alt_name, altText.constData()},
                                  std::pair<int, const char *>{NID_ext_key_usage, "serverAuth"}}) {
            X509_EXTENSION *ext = X509V3_EXT_conf_nid(nullptr, &ctx, nid, value);
            if (!ext) {
                extOk = false;
                break;
            }
            X509_add_ext(cert, ext, -1);
            X509_EXTENSION_free(ext);
        }
        if (!extOk) {
            *error = QStringLiteral("OpenSSL: cannot add the names");
            break;
        }
        if (X509_sign(cert, key, EVP_sha256()) <= 0) {
            *error = QStringLiteral("OpenSSL: cannot sign the certificate");
            break;
        }
        p12 = PKCS12_create(password.constData(), "AudioProbe web viewer", key, cert, nullptr, 0, 0, 0, 0, 0);
        bio = BIO_new(BIO_s_mem());
        if (!p12 || !bio || i2d_PKCS12_bio(bio, p12) <= 0) {
            *error = QStringLiteral("OpenSSL: cannot write the PKCS #12 file");
            break;
        }
        char *data = nullptr;
        const long size = BIO_get_mem_data(bio, &data);
        result = QByteArray(data, static_cast<qsizetype>(size));
    } while (false);
    if (bio)
        BIO_free(bio);
    if (p12)
        PKCS12_free(p12);
    if (cert)
        X509_free(cert);
    if (key)
        EVP_PKEY_free(key);
    return result;
}

// The file's permissions protect it (only the user can read it).
QByteArray protect(const QByteArray &data) { return data; }

QByteArray unprotect(const QByteArray &data, bool *ok)
{
    *ok = true;
    return data;
}

}  // namespace ap::app::webcert
