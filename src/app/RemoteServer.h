// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the web viewer: a small HTTP server for phones, tablets and
// computers on the same network. They see the sound level, the spectrum and
// the transfer function, and may capture traces, start or stop a log and the
// timer. The signal generator and the measurement itself are never started
// from there (ears and equipment).
//
// HTTPS with the certificate the caller gives (self-signed, see
// WebCertificate.h); a browser that asks with plain HTTP on the same port is
// sent to the https:// address.
//
// Protection: off until the user turns it on; a new 6-digit code each time it
// starts; a browser exchanges the code for a token, sent with every request in
// a header (so other web sites cannot send requests in the user's name); after
// 5 wrong codes an address waits 5 minutes.
#pragma once

#include <QByteArray>
#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QSslConfiguration>
#include <QString>
#include <QStringList>

#include <functional>

class QSslCertificate;
class QSslKey;
class QTcpServer;
class QTcpSocket;
class QTimer;

namespace ap::app {

class RemoteServer : public QObject {
    Q_OBJECT
public:
    struct Handlers {
        std::function<QJsonObject()> state;                         // what the page shows
        std::function<QJsonObject(const QString &action)> action;   // {"ok": bool, "message": text}
    };
    static constexpr quint16 kDefaultPort = 8765;

    explicit RemoteServer(Handlers handlers, QObject *parent = nullptr);
    ~RemoteServer() override;

    // HTTPS from the next start on. Without it the server speaks plain HTTP (tests).
    void setIdentity(const QSslCertificate &certificate, const QSslKey &key);
    bool isSecure() const { return secure_; }
    QSslCertificate certificate() const;

    // localOnly: only this computer can connect (for tests: no firewall question).
    bool start(quint16 port, QString *error, bool localOnly = false);
    void stop();
    bool isRunning() const;
    quint16 port() const { return port_; }
    QString code() const { return code_; }
    // https://<address>:<port>/ for every network address of this computer.
    QStringList urls() const;
    // Browsers that asked for data in the last few seconds.
    int viewers() const;

    // For tests: the reply to one request (status, content type, body).
    struct Reply {
        int status = 404;
        QByteArray type;
        QByteArray body;
        QByteArray location;  // for redirects
    };
    Reply handle(const QByteArray &method, const QByteArray &path, const QHash<QByteArray, QByteArray> &headers,
                 const QByteArray &body, const QString &peer);

signals:
    void changed();  // started, stopped, a viewer came or went

private:
    void accept();
    void read(QTcpSocket *socket);
    static void send(QTcpSocket *socket, const Reply &reply, bool close);
    bool authorised(const QHash<QByteArray, QByteArray> &headers);

    Handlers handlers_;
    QTcpServer *server_ = nullptr;
    quint16 port_ = 0;
    QString code_;
    QHash<QByteArray, qint64> tokens_;  // token -> last request (ms since epoch)
    struct Failures {
        int count = 0;
        qint64 lockedUntil = 0;
    };
    QHash<QString, Failures> failures_;  // by address
    struct Connection {
        QByteArray buffer;
        bool decided = false;  // TLS or plain HTTP, from the first byte
        bool plain = false;
        QTimer *idle = nullptr;
    };
    QHash<QTcpSocket *, Connection> connections_;
    QSslConfiguration tls_;
    bool secure_ = false;
    int lastViewers_ = 0;
};

}  // namespace ap::app
