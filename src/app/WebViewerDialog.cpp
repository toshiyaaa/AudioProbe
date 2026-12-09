// SPDX-License-Identifier: GPL-3.0-only
#include "app/WebViewerDialog.h"

#include "app/Firewall.h"
#include "app/HelpButton.h"
#include "app/RemoteServer.h"
#include "app/Theme.h"
#include "app/WebCertificate.h"

#include <QComboBox>
#include <QEvent>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QStyle>
#include <QVBoxLayout>

#include <qrcodegen.hpp>

namespace ap::app {
namespace {
const QString kPortKey = QStringLiteral("web/port");
}  // namespace

QImage WebViewerDialog::qrImage(const QString &text, int scale)
{
    try {
        const auto qr = qrcodegen::QrCode::encodeText(text.toUtf8().constData(), qrcodegen::QrCode::Ecc::MEDIUM);
        const int quiet = 4;  // white border the readers need
        const int n = qr.getSize() + 2 * quiet;
        QImage img(n * scale, n * scale, QImage::Format_RGB32);
        img.fill(Qt::white);
        QPainter p(&img);
        for (int y = 0; y < qr.getSize(); ++y)
            for (int x = 0; x < qr.getSize(); ++x)
                if (qr.getModule(x, y))
                    p.fillRect((x + quiet) * scale, (y + quiet) * scale, scale, scale, Qt::black);
        return img;
    } catch (const qrcodegen::data_too_long &) {
        return {};
    }
}

WebViewerDialog::WebViewerDialog(RemoteServer *server, QWidget *parent) : QDialog(parent), server_(server)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(14);

    intro_ = new QLabel(this);
    intro_->setWordWrap(true);
    v->addWidget(intro_);

    auto *top = new QHBoxLayout;
    top->setSpacing(8);
    portLabel_ = new QLabel(this);
    portSpin_ = new QSpinBox(this);
    portSpin_->setRange(1024, 65535);
    portSpin_->setValue(QSettings().value(kPortKey, RemoteServer::kDefaultPort).toInt());
    portSpin_->setMinimumHeight(theme::kControlHeight);
    portSpin_->setMinimumWidth(110);
    connect(portSpin_, &QSpinBox::valueChanged, this, [](int p) { QSettings().setValue(kPortKey, p); });
    top->addWidget(portLabel_);
    top->addWidget(new HelpButton(HelpTopic::WebPort, this));
    top->addWidget(portSpin_);
    top->addStretch(1);
    startButton_ = new QPushButton(this);
    theme::primary(startButton_);
    startButton_->setCheckable(true);
    connect(startButton_, &QPushButton::clicked, this, &WebViewerDialog::startOrStop);
    top->addWidget(startButton_);
    top->addWidget(new HelpButton(HelpTopic::WebViewer, this));
    v->addLayout(top);

    // While on: QR code, code, address, viewers.
    details_ = new QFrame(this);
    theme::card(details_);
    auto *h = new QHBoxLayout(details_);
    h->setContentsMargins(18, 14, 18, 14);
    h->setSpacing(18);
    qr_ = new QLabel(details_);
    qr_->setFixedSize(220, 220);
    qr_->setAlignment(Qt::AlignCenter);
    h->addWidget(qr_, 0, Qt::AlignTop);
    auto *g = new QGridLayout;
    g->setHorizontalSpacing(8);
    g->setVerticalSpacing(10);
    codeTitle_ = new QLabel(details_);
    code_ = new QLabel(details_);
    code_->setObjectName(QStringLiteral("valueChip"));
    code_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    QFont cf = code_->font();
    cf.setPointSizeF(cf.pointSizeF() * 2.0);
    cf.setLetterSpacing(QFont::PercentageSpacing, 125);
    code_->setFont(cf);
    addressTitle_ = new QLabel(details_);
    addressCombo_ = new QComboBox(details_);
    connect(addressCombo_, &QComboBox::currentIndexChanged, this, &WebViewerDialog::updateQr);
    viewersTitle_ = new QLabel(details_);
    viewers_ = new QLabel(details_);
    g->addWidget(codeTitle_, 0, 0);
    g->addWidget(new HelpButton(HelpTopic::WebCode, details_), 0, 1);
    g->addWidget(code_, 0, 2, Qt::AlignLeft);
    g->addWidget(addressTitle_, 1, 0);
    g->addWidget(new HelpButton(HelpTopic::WebAddress, details_), 1, 1);
    g->addWidget(addressCombo_, 1, 2, Qt::AlignLeft);
    g->addWidget(viewersTitle_, 2, 0);
    g->addWidget(new HelpButton(HelpTopic::WebViewers, details_), 2, 1);
    g->addWidget(viewers_, 2, 2);
    certTitle_ = new QLabel(details_);
    cert_ = new QLabel(details_);
    cert_->setWordWrap(true);
    cert_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    theme::caption(cert_);
    g->addWidget(certTitle_, 3, 0, Qt::AlignTop);
    g->addWidget(new HelpButton(HelpTopic::WebCertificate, details_), 3, 1, Qt::AlignTop);
    g->addWidget(cert_, 3, 2);
    g->setColumnStretch(2, 1);
    g->setRowStretch(4, 1);
    h->addLayout(g, 1);
    v->addWidget(details_);

    // Windows firewall: let browsers in without waiting for Windows' question.
    firewallRow_ = new QWidget(this);
    auto *fw = new QHBoxLayout(firewallRow_);
    fw->setContentsMargins(0, 0, 0, 0);
    fw->setSpacing(8);
    firewallTitle_ = new QLabel(firewallRow_);
    fw->addWidget(firewallTitle_);
    fw->addWidget(new HelpButton(HelpTopic::WebFirewall, firewallRow_));
    firewallState_ = new QLabel(firewallRow_);
    firewallState_->setWordWrap(true);
    fw->addWidget(firewallState_, 1);
    const QIcon shield = style()->standardIcon(QStyle::SP_VistaShield);
    for (QPushButton **b : {&allowTempButton_, &allowButton_, &removeButton_}) {
        *b = new QPushButton(firewallRow_);
        theme::secondary(*b);
        (*b)->setIcon(shield);
        fw->addWidget(*b);
    }
    connect(allowTempButton_, &QPushButton::clicked, this, [this] { changeFirewall(0); });
    connect(allowButton_, &QPushButton::clicked, this, [this] { changeFirewall(1); });
    connect(removeButton_, &QPushButton::clicked, this, [this] { changeFirewall(2); });
    firewallRow_->setVisible(firewall::supported());
    v->addWidget(firewallRow_);

    message_ = new QLabel(this);
    message_->setWordWrap(true);
    theme::caption(message_);
    v->addWidget(message_);

    auto *buttons = new QHBoxLayout;
    buttons->addStretch(1);
    closeButton_ = new QPushButton(this);
    theme::secondary(closeButton_);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::close);
    buttons->addWidget(closeButton_);
    v->addLayout(buttons);

    connect(server_, &RemoteServer::changed, this, &WebViewerDialog::updateState);
    retranslateUi();
}

void WebViewerDialog::startOrStop()
{
    if (server_->isRunning()) {
        server_->stop();
        // A temporary permission ends with the web viewer.
        if (firewall::addedTemporary() || firewall::current() == firewall::Rule::Temporary) {
            QString error;
            if (!firewall::remove(winId(), &error))
                error_ = tr("The temporary firewall permission was not removed: %1").arg(error);
            updateFirewall();
            updateState();
        }
        return;
    }
    QString error;
    error_.clear();
    webcert::Identity id;
    if (!webcert::loadOrCreate(&id, &error)) {
        error_ = tr("The certificate for HTTPS could not be made: %1").arg(error);
        updateState();
        return;
    }
    server_->setIdentity(id.certificate, id.key);
    if (!server_->start(static_cast<quint16>(portSpin_->value()), &error))
        error_ = tr("The web viewer could not start on port %1: %2. Choose another port.")
                     .arg(portSpin_->value())
                     .arg(error);
    updateState();
}

void WebViewerDialog::updateState()
{
    const bool on = server_->isRunning();
    startButton_->setChecked(on);
    startButton_->setText(on ? tr("■  Stop") : tr("▶  Start"));
    portSpin_->setEnabled(!on);
    details_->setVisible(on);
    if (on) {
        code_->setText(server_->code());
        cert_->setText(server_->isSecure()
                           ? tr("Self-signed. SHA-256: %1").arg(webcert::fingerprint(server_->certificate()))
                           : QString());
        const QString current = addressCombo_->currentText();
        const QStringList urls = server_->urls();
        {
            const QSignalBlocker b(addressCombo_);
            addressCombo_->clear();
            addressCombo_->addItems(urls);
            const int i = addressCombo_->findText(current);
            addressCombo_->setCurrentIndex(i >= 0 ? i : 0);
            theme::fitCombo(addressCombo_);
        }
        viewers_->setText(tr("%n browser(s)", nullptr, server_->viewers()));
        message_->setText(urls.isEmpty() ? tr("This computer has no network address: connect it to a network.")
                                         : tr("Open the address in a browser on the same network, or scan the QR "
                                              "code. The browser warns once about the certificate: continue to the "
                                              "page. The web viewer stops when AudioProbe closes."));
        if (!error_.isEmpty())
            message_->setText(error_);
        updateQr();
    } else {
        message_->setText(error_.isEmpty() ? tr("Off. Nobody can see the measurement from another device.") : error_);
    }
    adjustSize();
}

void WebViewerDialog::updateFirewall()
{
    if (!firewall::supported())
        return;
    const firewall::Rule rule = firewall::current();
    switch (rule) {
    case firewall::Rule::None:
        firewallState_->setText(tr("Not allowed by AudioProbe. If Windows asked and you allowed it, nothing more is needed."));
        break;
    case firewall::Rule::Temporary:
        firewallState_->setText(tr("Allowed until the web viewer stops (all networks)."));
        break;
    case firewall::Rule::Permanent:
        firewallState_->setText(tr("Always allowed (private and domain networks)."));
        break;
    }
    allowTempButton_->setVisible(rule == firewall::Rule::None);
    allowButton_->setVisible(rule != firewall::Rule::Permanent);
    removeButton_->setVisible(rule != firewall::Rule::None);
}

void WebViewerDialog::changeFirewall(int what)
{
    QString error;
    const bool ok = what == 2 ? firewall::remove(winId(), &error) : firewall::allow(what == 1, winId(), &error);
    error_ = ok ? QString() : error;
    updateFirewall();
    updateState();
}

void WebViewerDialog::updateQr()
{
    const QString url = addressCombo_->currentText();
    if (url.isEmpty() || !server_->isRunning()) {
        qr_->clear();
        return;
    }
    // The code goes after "#": the page enters it for you.
    const QImage img = qrImage(url + QStringLiteral("#code=") + server_->code(), 6);
    qr_->setPixmap(QPixmap::fromImage(img).scaled(qr_->size(), Qt::KeepAspectRatio, Qt::FastTransformation));
}

void WebViewerDialog::retranslateUi()
{
    setWindowTitle(tr("Web viewer"));
    intro_->setText(tr("See the sound level, the spectrum and the transfer function in a browser on a phone, tablet "
                       "or computer on the same network (LAN), and capture traces or start a log from there. The "
                       "signal generator and the measurement are only controlled here."));
    portLabel_->setText(tr("Port"));
    codeTitle_->setText(tr("Connection code"));
    addressTitle_->setText(tr("Address"));
    viewersTitle_->setText(tr("Looking now"));
    certTitle_->setText(tr("Certificate"));
    firewallTitle_->setText(tr("Windows firewall"));
    allowTempButton_->setText(tr("Allow for now"));
    allowTempButton_->setToolTip(tr("Lets browsers in until the web viewer stops. Windows asks for administrator rights."));
    allowButton_->setText(tr("Always allow"));
    allowButton_->setToolTip(tr("Lets browsers in on private networks from now on. Windows asks for administrator rights."));
    removeButton_->setText(tr("Remove permission"));
    removeButton_->setToolTip(tr("Removes the firewall rule of AudioProbe. Windows asks for administrator rights."));
    updateFirewall();
    closeButton_->setText(tr("Close"));
    updateState();
}

void WebViewerDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange && closeButton_)
        retranslateUi();
    QDialog::changeEvent(event);
}

}  // namespace ap::app
