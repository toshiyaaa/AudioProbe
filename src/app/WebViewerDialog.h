// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the web viewer screen: turn it on or off, the connection
// code, the addresses with a QR code, and how many browsers are looking.
// Not modal: the web viewer keeps running when the screen is closed.
#pragma once

#include <QDialog>

class QComboBox;
class QImage;
class QLabel;
class QPushButton;
class QSpinBox;
class QWidget;

namespace ap::app {

class RemoteServer;

class WebViewerDialog : public QDialog {
    Q_OBJECT
public:
    explicit WebViewerDialog(RemoteServer *server, QWidget *parent = nullptr);

    // The QR code of a text (black on white, with the quiet zone), `scale`
    // pixels per module. Empty image when the text is too long.
    static QImage qrImage(const QString &text, int scale);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void startOrStop();
    void updateState();
    void updateQr();
    void updateFirewall();
    void changeFirewall(int what);  // 0 temporary, 1 permanent, 2 remove

    RemoteServer *server_;

    QLabel *intro_ = nullptr;
    QLabel *portLabel_ = nullptr;
    QSpinBox *portSpin_ = nullptr;
    QPushButton *startButton_ = nullptr;
    QWidget *details_ = nullptr;
    QLabel *qr_ = nullptr;
    QLabel *codeTitle_ = nullptr;
    QLabel *code_ = nullptr;
    QLabel *addressTitle_ = nullptr;
    QComboBox *addressCombo_ = nullptr;
    QLabel *viewersTitle_ = nullptr;
    QLabel *viewers_ = nullptr;
    QLabel *certTitle_ = nullptr;
    QLabel *cert_ = nullptr;
    QWidget *firewallRow_ = nullptr;
    QLabel *firewallTitle_ = nullptr;
    QLabel *firewallState_ = nullptr;
    QPushButton *allowTempButton_ = nullptr;
    QPushButton *allowButton_ = nullptr;
    QPushButton *removeButton_ = nullptr;
    QLabel *message_ = nullptr;
    QPushButton *closeButton_ = nullptr;
    QString error_;  // why the last start failed
};

}  // namespace ap::app
