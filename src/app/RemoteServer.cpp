// SPDX-License-Identifier: GPL-3.0-only
#include "app/RemoteServer.h"

#include <QDateTime>
#include <QFile>
#include <QHostAddress>
#include <QJsonDocument>
#include <QNetworkInterface>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSslCertificate>
#include <QSslKey>
#include <QSslSocket>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>

namespace ap::app {
namespace {
constexpr int kMaxHeader = 8192;
constexpr int kMaxBody = 4096;
constexpr int kMaxFailures = 5;
constexpr qint64 kLockMs = 5 * 60 * 1000;
constexpr qint64 kViewerMs = 5000;
constexpr int kIdleMs = 15000;      // a connection with no request for this long is closed
constexpr int kMaxConnections = 32;

qint64 nowMs() { return QDateTime::currentMSecsSinceEpoch(); }

RemoteServer::Reply json(int status, const QJsonObject &o)
{
    return {status, QByteArrayLiteral("application/json; charset=utf-8"), QJsonDocument(o).toJson(QJsonDocument::Compact)};
}

RemoteServer::Reply resource(const char *path, const char *type)
{
    QFile f(QString::fromLatin1(path));
    if (!f.open(QIODevice::ReadOnly))
        return {404, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Not found")};
    return {200, QByteArray(type), f.readAll()};
}

QByteArray statusText(int status)
{
    switch (status) {
    case 200: return QByteArrayLiteral("OK");
    case 302: return QByteArrayLiteral("Found");
    case 400: return QByteArrayLiteral("Bad Request");
    case 401: return QByteArrayLiteral("Unauthorized");
    case 403: return QByteArrayLiteral("Forbidden");
    case 404: return QByteArrayLiteral("Not Found");
    case 405: return QByteArrayLiteral("Method Not Allowed");
    case 413: return QByteArrayLiteral("Payload Too Large");
    case 429: return QByteArrayLiteral("Too Many Requests");
    default: return QByteArrayLiteral("Error");
    }
}

// Compares without stopping at the first difference.
bool sameText(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size())
        return false;
    unsigned char diff = 0;
    for (qsizetype i = 0; i < a.size(); ++i)
        diff |= static_cast<unsigned char>(a[i] ^ b[i]);
    return diff == 0;
}
// Makes a socket that can switch to TLS for every connection.
class Listener : public QTcpServer {
public:
    Listener(bool tls, QObject *parent) : QTcpServer(parent), tls_(tls) {}

protected:
    void incomingConnection(qintptr handle) override
    {
        QTcpSocket *s = tls_ ? new QSslSocket(this) : new QTcpSocket(this);
        if (!s->setSocketDescriptor(handle)) {
            delete s;
            return;
        }
        addPendingConnection(s);
    }

private:
    bool tls_;
};

// The https:// address of a plain HTTP request, from its Host header.
RemoteServer::Reply redirect(const QByteArray &host, const QByteArray &path)
{
    static const QRegularExpression valid(QStringLiteral("^[A-Za-z0-9.:\\[\\]-]{1,255}$"));
    static const QRegularExpression validPath(QStringLiteral("^/[A-Za-z0-9._/-]{0,100}$"));
    if (!valid.match(QString::fromLatin1(host)).hasMatch())
        return {400, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Bad request")};
    const QByteArray target = "https://" + host + (validPath.match(QString::fromLatin1(path)).hasMatch() ? path : QByteArrayLiteral("/"));
    return {302, QByteArrayLiteral("text/html; charset=utf-8"),
            "<!DOCTYPE html><a href=\"" + target + "\">" + target + "</a>", target};
}
}  // namespace

RemoteServer::RemoteServer(Handlers handlers, QObject *parent) : QObject(parent), handlers_(std::move(handlers))
{
    // Viewers come and go without telling: look now and then.
    auto *poll = new QTimer(this);
    poll->setInterval(1000);
    connect(poll, &QTimer::timeout, this, [this] {
        const int v = viewers();
        if (v != lastViewers_) {
            lastViewers_ = v;
            emit changed();
        }
    });
    poll->start();
}

RemoteServer::~RemoteServer() { stop(); }

void RemoteServer::setIdentity(const QSslCertificate &certificate, const QSslKey &key)
{
    tls_ = QSslConfiguration::defaultConfiguration();
    tls_.setLocalCertificate(certificate);
    if (!key.isNull())
        tls_.setPrivateKey(key);
    tls_.setPeerVerifyMode(QSslSocket::VerifyNone);  // browsers have no certificate
    tls_.setProtocol(QSsl::TlsV1_2OrLater);
    secure_ = !certificate.isNull();
}

QSslCertificate RemoteServer::certificate() const { return tls_.localCertificate(); }

bool RemoteServer::start(quint16 port, QString *error, bool localOnly)
{
    stop();
    server_ = new Listener(secure_, this);
    if (!server_->listen(localOnly ? QHostAddress(QHostAddress::LocalHost) : QHostAddress(QHostAddress::Any), port)) {
        if (error)
            *error = server_->errorString();
        delete server_;
        server_ = nullptr;
        return false;
    }
    connect(server_, &QTcpServer::newConnection, this, &RemoteServer::accept);
    port_ = server_->serverPort();
    code_ = QStringLiteral("%1").arg(QRandomGenerator::system()->bounded(1000000), 6, 10, QLatin1Char('0'));
    tokens_.clear();
    failures_.clear();
    emit changed();
    return true;
}

void RemoteServer::stop()
{
    if (!server_)
        return;
    server_->close();
    const auto sockets = connections_.keys();
    connections_.clear();
    for (QTcpSocket *s : sockets)
        s->abort();
    server_->deleteLater();
    server_ = nullptr;
    code_.clear();
    tokens_.clear();  // every browser has to enter the new code next time
    emit changed();
}

bool RemoteServer::isRunning() const { return server_ && server_->isListening(); }

QStringList RemoteServer::urls() const
{
    QStringList list;
    if (!isRunning())
        return list;
    for (const QNetworkInterface &nif : QNetworkInterface::allInterfaces()) {
        const auto flags = nif.flags();
        if (!(flags & QNetworkInterface::IsUp) || !(flags & QNetworkInterface::IsRunning) ||
            (flags & QNetworkInterface::IsLoopBack))
            continue;
        for (const QNetworkAddressEntry &e : nif.addressEntries()) {
            const QHostAddress a = e.ip();
            if (a.protocol() != QAbstractSocket::IPv4Protocol || a.isLoopback() || a.isLinkLocal())
                continue;
            list << QStringLiteral("%1://%2:%3/")
                        .arg(secure_ ? QStringLiteral("https") : QStringLiteral("http"), a.toString())
                        .arg(port_);
        }
    }
    list.removeDuplicates();
    return list;
}

int RemoteServer::viewers() const
{
    const qint64 now = nowMs();
    int n = 0;
    for (auto it = tokens_.cbegin(); it != tokens_.cend(); ++it)
        if (now - it.value() < kViewerMs)
            ++n;
    return n;
}

void RemoteServer::accept()
{
    while (QTcpSocket *s = server_ ? server_->nextPendingConnection() : nullptr) {
        if (connections_.size() >= kMaxConnections) {
            s->abort();
            s->deleteLater();
            continue;
        }
        Connection c;
        // A browser that sends nothing is not kept waiting for ever.
        c.idle = new QTimer(s);
        c.idle->setSingleShot(true);
        c.idle->setInterval(kIdleMs);
        connect(c.idle, &QTimer::timeout, s, [s] { s->abort(); });
        c.idle->start();
        connections_.insert(s, c);
        connect(s, &QTcpSocket::readyRead, this, [this, s] { read(s); });
        connect(s, &QTcpSocket::disconnected, this, [this, s] {
            connections_.remove(s);
            s->deleteLater();
        });
        // A browser that refuses the certificate ends the handshake with an error.
        connect(s, &QAbstractSocket::errorOccurred, s, [s] { s->disconnectFromHost(); }, Qt::QueuedConnection);
    }
}

void RemoteServer::read(QTcpSocket *s)
{
    auto it = connections_.find(s);
    if (it == connections_.end())
        return;
    if (secure_ && !it->decided) {
        // TLS starts with a handshake record (0x16); anything else is plain HTTP.
        auto *ssl = static_cast<QSslSocket *>(s);
        char first = 0;
        if (ssl->peek(&first, 1) < 1)
            return;
        it->decided = true;
        if (first == 0x16) {
            ssl->setSslConfiguration(tls_);
            ssl->startServerEncryption();
            return;
        }
        it->plain = true;
    }
    it->buffer += s->readAll();
    it->idle->start();
    // Several requests may come on one connection (keep-alive).
    for (;;) {
        it = connections_.find(s);
        if (it == connections_.end())
            return;
        QByteArray &buf = it->buffer;
        const qsizetype end = buf.indexOf("\r\n\r\n");
        if (end < 0) {
            if (buf.size() > kMaxHeader)
                send(s, {413, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Too large")}, true);
            return;
        }
        const QList<QByteArray> lines = buf.left(end).split('\n');
        const QList<QByteArray> request = lines.value(0).trimmed().split(' ');
        if (request.size() < 3) {
            send(s, {400, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Bad request")}, true);
            return;
        }
        QHash<QByteArray, QByteArray> headers;
        for (qsizetype i = 1; i < lines.size(); ++i) {
            const qsizetype colon = lines[i].indexOf(':');
            if (colon > 0)
                headers.insert(lines[i].left(colon).trimmed().toLower(), lines[i].mid(colon + 1).trimmed());
        }
        bool ok = true;
        const int length = headers.value(QByteArrayLiteral("content-length"), QByteArrayLiteral("0")).toInt(&ok);
        if (!ok || length < 0 || length > kMaxBody) {
            send(s, {413, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Too large")}, true);
            return;
        }
        if (buf.size() - (end + 4) < length)
            return;  // the body is still coming
        const QByteArray body = buf.mid(end + 4, length);
        buf.remove(0, end + 4 + length);
        QByteArray path = request[1];
        const qsizetype q = path.indexOf('?');
        if (q >= 0)
            path.truncate(q);
        const bool plain = it->plain;
        const bool close = plain || request[2] != "HTTP/1.1" ||
                           headers.value(QByteArrayLiteral("connection")).toLower() == "close";
        // Plain HTTP on a secure server: only the way to https://.
        const Reply reply = plain ? redirect(headers.value(QByteArrayLiteral("host")), path)
                                  : handle(request[0], path, headers, body, s->peerAddress().toString());
        send(s, reply, close);
        if (close)
            return;
    }
}

void RemoteServer::send(QTcpSocket *s, const Reply &r, bool close)
{
    QByteArray out = "HTTP/1.1 " + QByteArray::number(r.status) + ' ' + statusText(r.status) + "\r\n";
    out += "Content-Type: " + (r.type.isEmpty() ? QByteArrayLiteral("text/plain") : r.type) + "\r\n";
    out += "Content-Length: " + QByteArray::number(r.body.size()) + "\r\n";
    if (!r.location.isEmpty())
        out += "Location: " + r.location + "\r\n";
    out += "Cache-Control: no-store\r\n";
    out += "X-Content-Type-Options: nosniff\r\n";
    out += "X-Frame-Options: DENY\r\n";
    out += "Referrer-Policy: no-referrer\r\n";
    out += "Content-Security-Policy: default-src 'self'; img-src 'self' data:; frame-ancestors 'none'\r\n";
    out += close ? QByteArrayLiteral("Connection: close\r\n\r\n")
                 : "Connection: keep-alive\r\nKeep-Alive: timeout=" + QByteArray::number(kIdleMs / 1000) + "\r\n\r\n";
    out += r.body;
    s->write(out);
    if (close)
        s->disconnectFromHost();
}

bool RemoteServer::authorised(const QHash<QByteArray, QByteArray> &headers)
{
    const QByteArray token = headers.value(QByteArrayLiteral("x-audioprobe-token"));
    auto it = tokens_.find(token);
    if (token.isEmpty() || it == tokens_.end())
        return false;
    it.value() = nowMs();
    return true;
}

RemoteServer::Reply RemoteServer::handle(const QByteArray &method, const QByteArray &path,
                                         const QHash<QByteArray, QByteArray> &headers, const QByteArray &body,
                                         const QString &peer)
{
    if (method == "GET") {
        if (path == "/" || path == "/index.html")
            return resource(":/web/index.html", "text/html; charset=utf-8");
        if (path == "/app.js")
            return resource(":/web/app.js", "text/javascript; charset=utf-8");
        if (path == "/app.css")
            return resource(":/web/app.css", "text/css; charset=utf-8");
        if (path == "/icon.png")
            return resource(":/assets/icon/audioprobe_64.png", "image/png");
        if (path == "/api/state") {
            if (!authorised(headers))
                return json(401, {{QStringLiteral("error"), QStringLiteral("code")}});
            return json(200, handlers_.state ? handlers_.state() : QJsonObject{});
        }
        return {404, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Not found")};
    }
    if (method != "POST")
        return {405, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Method not allowed")};

    const QJsonObject in = QJsonDocument::fromJson(body).object();
    if (path == "/api/login") {
        Failures &f = failures_[peer];
        const qint64 now = nowMs();
        if (f.lockedUntil > now)
            return json(429, {{QStringLiteral("error"), QStringLiteral("locked")},
                              {QStringLiteral("seconds"), static_cast<double>((f.lockedUntil - now) / 1000 + 1)}});
        const QByteArray given = in.value(QStringLiteral("code")).toString().trimmed().toUtf8();
        if (code_.isEmpty() || !sameText(given, code_.toUtf8())) {
            if (++f.count >= kMaxFailures) {
                f.count = 0;
                f.lockedUntil = now + kLockMs;
            }
            return json(403, {{QStringLiteral("error"), QStringLiteral("code")}});
        }
        f = Failures{};
        QByteArray token(24, Qt::Uninitialized);
        QRandomGenerator::system()->fillRange(reinterpret_cast<quint32 *>(token.data()), token.size() / 4);
        token = token.toHex();
        tokens_.insert(token, now);
        emit changed();
        return json(200, {{QStringLiteral("token"), QString::fromLatin1(token)}});
    }
    if (path == "/api/action") {
        if (!authorised(headers))
            return json(401, {{QStringLiteral("error"), QStringLiteral("code")}});
        const QString action = in.value(QStringLiteral("action")).toString();
        if (!handlers_.action)
            return json(400, {{QStringLiteral("ok"), false}});
        return json(200, handlers_.action(action));
    }
    return {404, QByteArrayLiteral("text/plain"), QByteArrayLiteral("Not found")};
}

}  // namespace ap::app
