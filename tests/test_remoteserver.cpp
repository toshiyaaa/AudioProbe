// SPDX-License-Identifier: GPL-3.0-only
// The web viewer's server: nothing without the code, the code gives a token,
// wrong codes lock an address, the token is checked on every request, a new
// start makes a new code, real HTTP requests over the network work (several on
// one connection), and with a certificate the server speaks HTTPS and sends
// plain HTTP to the https:// address.
#include "check.h"
#include "app/RemoteServer.h"
#include "app/WebCertificate.h"

#include <QCoreApplication>
#include <QDateTime>

#include <cstdio>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QSslSocket>
#include <QTcpSocket>
#include <QTemporaryDir>

using namespace ap::app;

namespace {

using Headers = QHash<QByteArray, QByteArray>;

QJsonObject body(const RemoteServer::Reply &r) { return QJsonDocument::fromJson(r.body).object(); }

QByteArray login(RemoteServer &s, const QString &code, const QString &peer, int *status = nullptr)
{
    const auto r = s.handle("POST", "/api/login", {},
                            QJsonDocument(QJsonObject{{QStringLiteral("code"), code}}).toJson(), peer);
    if (status)
        *status = r.status;
    return body(r).value(QStringLiteral("token")).toString().toUtf8();
}

QString wrongCode(const QString &code) { return code == QStringLiteral("000000") ? QStringLiteral("000001") : QStringLiteral("000000"); }

// Sends raw bytes to the server and returns everything it answers.
QByteArray roundTrip(quint16 port, const QByteArray &request, bool tls = false)
{
    QSslSocket sock;
    if (tls) {
        sock.setPeerVerifyMode(QSslSocket::VerifyNone);  // self-signed
        sock.connectToHostEncrypted(QStringLiteral("127.0.0.1"), port);
    } else {
        sock.connectToHost(QStringLiteral("127.0.0.1"), port);
    }
    QByteArray answer;
    QElapsedTimer clock;
    clock.start();
    bool sent = false;
    while (clock.elapsed() < 5000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        if (!sent && sock.state() == QAbstractSocket::ConnectedState && (!tls || sock.isEncrypted())) {
            sock.write(request);
            sent = true;
        }
        answer += sock.readAll();
        if (sent && sock.state() == QAbstractSocket::UnconnectedState)
            break;
    }
    answer += sock.readAll();
    return answer;
}

void protection()
{
    QStringList actions;
    RemoteServer::Handlers h;
    h.state = [] { return QJsonObject{{QStringLiteral("measuring"), true}}; };
    h.action = [&](const QString &a) {
        actions << a;
        return QJsonObject{{QStringLiteral("ok"), true}};
    };
    RemoteServer s(h);
    QString error;
    CHECK(s.start(0, &error, true));  // any free port
    CHECK(s.isRunning());
    CHECK(s.port() > 0);
    CHECK(s.code().size() == 6);
    const QString code = s.code();

    // Nothing without a token.
    CHECK(s.handle("GET", "/api/state", {}, {}, QStringLiteral("10.0.0.1")).status == 401);
    CHECK(s.handle("POST", "/api/action", {}, R"({"action":"capture"})", QStringLiteral("10.0.0.1")).status == 401);
    CHECK(s.handle("GET", "/api/state", {{"x-audioprobe-token", "abc"}}, {}, QStringLiteral("10.0.0.1")).status == 401);
    CHECK(actions.isEmpty());

    // Wrong codes: refused, and after 5 the address waits even with the right code.
    int status = 0;
    for (int i = 0; i < 5; ++i) {
        CHECK(login(s, wrongCode(code), QStringLiteral("10.0.0.2"), &status).isEmpty());
        CHECK(status == 403);
    }
    CHECK(login(s, code, QStringLiteral("10.0.0.2"), &status).isEmpty());
    CHECK(status == 429);

    // Another address with the right code gets a token.
    const QByteArray token = login(s, code, QStringLiteral("10.0.0.3"), &status);
    CHECK(status == 200);
    CHECK(token.size() >= 32);
    const Headers auth{{"x-audioprobe-token", token}};
    const auto st = s.handle("GET", "/api/state", auth, {}, QStringLiteral("10.0.0.3"));
    CHECK(st.status == 200);
    CHECK(body(st).value(QStringLiteral("measuring")).toBool());
    CHECK(s.viewers() == 1);
    const auto ac = s.handle("POST", "/api/action", auth, R"({"action":"capture"})", QStringLiteral("10.0.0.3"));
    CHECK(ac.status == 200);
    CHECK((actions == QStringList{QStringLiteral("capture")}));

    // Other methods and paths.
    CHECK(s.handle("PUT", "/api/state", auth, {}, QStringLiteral("10.0.0.3")).status == 405);
    CHECK(s.handle("GET", "/secret", auth, {}, QStringLiteral("10.0.0.3")).status == 404);

    // A new start: a new code, the old token no longer works.
    s.stop();
    CHECK(!s.isRunning());
    CHECK(s.start(0, &error, true));
    CHECK(s.handle("GET", "/api/state", auth, {}, QStringLiteral("10.0.0.3")).status == 401);
    s.stop();
}

void overTheNetwork()
{
    RemoteServer::Handlers h;
    h.state = [] { return QJsonObject{{QStringLiteral("device"), QStringLiteral("Test")}}; };
    RemoteServer s(h);
    QString error;
    CHECK(s.start(0, &error, true));
    const QByteArray login = QJsonDocument(QJsonObject{{QStringLiteral("code"), s.code()}}).toJson(QJsonDocument::Compact);
    QByteArray answer = roundTrip(s.port(), "POST /api/login HTTP/1.1\r\nHost: x\r\nConnection: close\r\nContent-Type: application/json\r\n"
                                            "Content-Length: " + QByteArray::number(login.size()) + "\r\n\r\n" + login);
    CHECK(answer.startsWith("HTTP/1.1 200"));
    CHECK(answer.contains("X-Content-Type-Options: nosniff"));
    const qsizetype split = answer.indexOf("\r\n\r\n");
    const QByteArray token = QJsonDocument::fromJson(answer.mid(split + 4)).object().value(QStringLiteral("token")).toString().toUtf8();
    CHECK(!token.isEmpty());

    // Two requests on one connection: two answers, then closed by "Connection: close".
    answer = roundTrip(s.port(), "GET /api/state HTTP/1.1\r\nHost: x\r\nX-AudioProbe-Token: " + token +
                                     "\r\n\r\nGET /api/state HTTP/1.1\r\nHost: x\r\nConnection: close\r\n"
                                     "X-AudioProbe-Token: " + token + "\r\n\r\n");
    CHECK(answer.startsWith("HTTP/1.1 200"));
    CHECK(answer.count("HTTP/1.1 200") == 2);
    CHECK(answer.contains("Connection: keep-alive"));
    CHECK(answer.contains("\"device\":\"Test\""));

    // Too large a body is refused before it is read.
    answer = roundTrip(s.port(), "POST /api/login HTTP/1.1\r\nContent-Length: 100000\r\n\r\n");
    CHECK(answer.startsWith("HTTP/1.1 413"));
    // Not HTTP at all.
    answer = roundTrip(s.port(), "hello\r\n\r\n");
    CHECK(answer.startsWith("HTTP/1.1 400"));
    s.stop();
}

void https()
{
    QTemporaryDir dir;
    webcert::Identity id;
    QString error;
    const bool made = webcert::create(dir.filePath(QStringLiteral("web.p12")), &id, &error);
    CHECK(made);
    if (!made) {
        std::printf("certificate: %s\n", qPrintable(error));
        return;
    }
    CHECK(id.certificate.expiryDate() > QDateTime::currentDateTimeUtc().addDays(800));
    CHECK(webcert::fingerprint(id.certificate).size() == 32 * 3 - 1);
    // Read back from the file: the same certificate.
    webcert::Identity again;
    CHECK(webcert::load(dir.filePath(QStringLiteral("web.p12")), &again, &error));
    CHECK(again.certificate == id.certificate);

    RemoteServer::Handlers h;
    h.state = [] { return QJsonObject{{QStringLiteral("device"), QStringLiteral("Secure")}}; };
    RemoteServer s(h);
    s.setIdentity(id.certificate, id.key);
    CHECK(s.isSecure());
    CHECK(s.start(0, &error, true));

    // Over TLS, and still nothing without the code.
    QByteArray answer = roundTrip(s.port(), "GET /api/state HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n", true);
    CHECK(answer.startsWith("HTTP/1.1 401"));
    const QByteArray login = QJsonDocument(QJsonObject{{QStringLiteral("code"), s.code()}}).toJson(QJsonDocument::Compact);
    answer = roundTrip(s.port(), "POST /api/login HTTP/1.1\r\nHost: x\r\nConnection: close\r\nContent-Length: " +
                                     QByteArray::number(login.size()) + "\r\n\r\n" + login, true);
    CHECK(answer.startsWith("HTTP/1.1 200"));
    const QByteArray token = QJsonDocument::fromJson(answer.mid(answer.indexOf("\r\n\r\n") + 4))
                                 .object().value(QStringLiteral("token")).toString().toUtf8();
    answer = roundTrip(s.port(), "GET /api/state HTTP/1.1\r\nHost: x\r\nConnection: close\r\nX-AudioProbe-Token: " +
                                     token + "\r\n\r\n", true);
    CHECK(answer.contains("\"device\":\"Secure\""));

    // Plain HTTP on the same port: sent to https://, nothing else.
    answer = roundTrip(s.port(), "GET /api/state HTTP/1.1\r\nHost: 192.168.1.20:8765\r\nX-AudioProbe-Token: " + token +
                                     "\r\n\r\n");
    CHECK(answer.startsWith("HTTP/1.1 302"));
    CHECK(answer.contains("Location: https://192.168.1.20:8765/api/state\r\n"));
    CHECK(!answer.contains("Secure"));
    answer = roundTrip(s.port(), "GET / HTTP/1.1\r\nHost: evil\"><script>\r\n\r\n");
    CHECK(answer.startsWith("HTTP/1.1 400"));
    CHECK(s.urls().isEmpty() || s.urls().first().startsWith(QStringLiteral("https://")));
    s.stop();
}

}  // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    webcert::selectBackend();
    protection();
    overTheNetwork();
    https();
    return testResult("test_remoteserver");
}
