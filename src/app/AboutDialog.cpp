// SPDX-License-Identifier: GPL-3.0-only
#include "app/AboutDialog.h"

#include "app/Theme.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QStandardPaths>
#include <QUrl>
#include <QVBoxLayout>

namespace ap::app {

AboutDialog::AboutDialog(QWidget *parent) : QDialog(parent)
{
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);
    setMinimumWidth(640);
    resize(720, 460);
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    // The icon, the name and the version, large.
    auto *body = new QWidget(this);
    auto *bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(16, 16, 16, 18);
    auto *hero = new QFrame(body);
    theme::card(hero);
    auto *heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(26, 20, 26, 20);
    heroLayout->setSpacing(32);
    auto *icon = new QLabel(hero);
    icon->setFixedSize(168, 168);
    icon->setAlignment(Qt::AlignCenter);
    icon->setPixmap(QIcon(QStringLiteral(":/assets/icon/audioprobe_256.png")).pixmap(168, 168));
    heroLayout->addWidget(icon);
    auto *details = new QVBoxLayout;
    details->setSpacing(14);
    details->addStretch();
    auto *title = new QLabel(QStringLiteral("AudioProbe"), hero);
    QFont tf = title->font();
    tf.setPointSize(34);
    tf.setWeight(QFont::Bold);
    title->setFont(tf);
    details->addWidget(title);
    version_ = new QLabel(hero);
    version_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    QFont vf = version_->font();
    vf.setPointSizeF(vf.pointSizeF() * 1.3);
    version_->setFont(vf);
    details->addWidget(version_);
    details->addStretch();
    heroLayout->addLayout(details, 1);
    bodyLayout->addWidget(hero);
    outer->addWidget(body, 1);

    // Links, then the copyright and the notices.
    auto *footer = new QWidget(this);
    auto *footerLayout = new QVBoxLayout(footer);
    footerLayout->setContentsMargins(32, 4, 32, 18);
    footerLayout->setSpacing(8);
    auto *links = new QHBoxLayout;
    links->setSpacing(16);
    links->addStretch();
    auto addLink = [&] {
        auto *b = new QPushButton(footer);
        theme::secondary(b);
        b->setCursor(Qt::PointingHandCursor);
        links->addWidget(b);
        return b;
    };
    website_ = addLink();
    license_ = addLink();
    notices_ = addLink();
    links->addStretch();
    footerLayout->addLayout(links);
    footerLayout->addSpacing(6);
    auto *copyright = new QLabel(QStringLiteral("AudioProbe © 2026 TOSHIYA INOUE"), footer);
    copyright->setAlignment(Qt::AlignCenter);
    footerLayout->addWidget(copyright);
    contact_ = new QLabel(footer);
    contact_->setAlignment(Qt::AlignCenter);
    contact_->setOpenExternalLinks(true);
    contact_->setTextInteractionFlags(Qt::TextBrowserInteraction);
    footerLayout->addWidget(contact_);
    auto *notices = new QLabel(QStringLiteral("Free software under the GNU General Public License version 3. "
                                              "Uses Qt (LGPLv3, © The Qt Company Ltd.), RtAudio, pocketfft and "
                                              "QR Code generator; see License and Notices."),
                               footer);
    theme::caption(notices);
    notices->setAlignment(Qt::AlignCenter);
    notices->setWordWrap(true);
    footerLayout->addWidget(notices);
    status_ = new QLabel(footer);
    theme::alert(status_);
    status_->setAlignment(Qt::AlignCenter);
    status_->setWordWrap(true);
    status_->hide();
    footerLayout->addWidget(status_);
    outer->addWidget(footer);

    connect(website_, &QPushButton::clicked, this, [this] {
        const QString url = QStringLiteral(AUDIOPROBE_HOMEPAGE);
        status_->setVisible(!QDesktopServices::openUrl(QUrl(url)));
        status_->setText(tr("Could not open: %1").arg(url));
    });
    connect(license_, &QPushButton::clicked, this,
            [this] { openDocument(QStringLiteral(":/LICENSE"), QStringLiteral("LICENSE.txt")); });
    connect(notices_, &QPushButton::clicked, this,
            [this] { openDocument(QStringLiteral(":/THIRD_PARTY.md"), QStringLiteral("THIRD-PARTY-NOTICES.txt")); });
    retranslateUi();
}

void AboutDialog::retranslateUi()
{
    setWindowTitle(tr("About AudioProbe"));
    version_->setText(tr("Version %1").arg(QStringLiteral(AUDIOPROBE_VERSION)));
    website_->setText(tr("Website"));
    website_->setToolTip(QStringLiteral(AUDIOPROBE_HOMEPAGE));
    const QString mail = QStringLiteral("apps@fhs.fukuoka.jp");
    contact_->setText(tr("Contact: %1").arg(QStringLiteral("<a href=\"mailto:%1\" style=\"color:%2\">%1</a>")
                                                 .arg(mail, theme::color::accent.name())));
    license_->setText(tr("License"));
    license_->setToolTip(tr("GNU General Public License version 3"));
    notices_->setText(tr("Notices"));
    notices_->setToolTip(tr("The software AudioProbe uses, and its licenses"));
    for (QPushButton *b : {website_, license_, notices_})
        theme::fitText(b);
}

void AboutDialog::openDocument(const QString &resource, const QString &fileName)
{
    // Installed with the program (licenses folder), else from inside the program.
    QString path = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("licenses/") + fileName);
    if (!QFileInfo::exists(path)) {
        const QString dir = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + QStringLiteral("/AudioProbe");
        QDir().mkpath(dir);
        path = dir + QLatin1Char('/') + fileName;
        QFile in(resource);
        QFile out(path);
        if (in.open(QIODevice::ReadOnly) && out.open(QIODevice::WriteOnly | QIODevice::Truncate))
            out.write(in.readAll());
    }
    const bool ok = QFileInfo::exists(path) && QDesktopServices::openUrl(QUrl::fromLocalFile(path));
    status_->setText(tr("Could not open: %1").arg(QDir::toNativeSeparators(path)));
    status_->setVisible(!ok);
}

}  // namespace ap::app
