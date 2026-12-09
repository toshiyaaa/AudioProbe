// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - acoustic measurement for everyone.
// Copyright (C) 2026 AudioProbe contributors
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License version 3 as published by
// the Free Software Foundation. See the LICENSE file.

#include "app/WebCertificate.h"
#include "app/Language.h"
#include "app/MainWindow.h"
#include "app/Theme.h"

#include <QApplication>
#include <QIcon>
#include <QTimer>

#include <functional>
#include <memory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ap::app::webcert::selectBackend();  // before anything uses TLS
    ap::app::theme::apply(app);
    QApplication::setOrganizationName(QStringLiteral("AudioProbe"));
    QApplication::setApplicationName(QStringLiteral("AudioProbe"));
    QApplication::setApplicationVersion(QStringLiteral(AUDIOPROBE_VERSION));
    QApplication::setDesktopFileName(QStringLiteral("io.github.toshiyaaa.AudioProbe"));
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/assets/icon/audioprobe_256.png")));

    ap::app::Language language;
    language.apply(language.current());

    // Opening a session builds the window again with the new settings.
    std::unique_ptr<ap::app::MainWindow> window;
    std::function<void(const QByteArray &)> open = [&](const QByteArray &geometry) {
        window = std::make_unique<ap::app::MainWindow>(&language);
        if (!geometry.isEmpty())
            window->restoreGeometry(geometry);
        QObject::connect(window.get(), &ap::app::MainWindow::rebuildRequested, &app, [&] {
            QTimer::singleShot(0, &app, [&] {
                const QByteArray geometry = window->saveGeometry();
                app.setQuitOnLastWindowClosed(false);
                window.reset();
                open(geometry);
                app.setQuitOnLastWindowClosed(true);
            });
        });
        window->show();
        window->startup();
    };
    open({});
    const int result = app.exec();
    window.reset();
    return result;
}
