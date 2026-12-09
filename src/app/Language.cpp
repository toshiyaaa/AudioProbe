// SPDX-License-Identifier: GPL-3.0-only
#include "app/Language.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QSettings>

namespace ap::app {
namespace {
const char *kSettingsKey = "ui/language";
}

Language::Language(QObject *parent) : QObject(parent)
{
    QSettings settings;
    current_ = settings.value(kSettingsKey, defaultCode()).toString();
    bool known = false;
    for (const auto &o : options())
        known = known || o.code == current_;
    if (!known)
        current_ = defaultCode();
}

QList<LanguageOption> Language::options()
{
    return {
        {QStringLiteral("en"), QStringLiteral("English")},
        {QStringLiteral("ja"), QStringLiteral("日本語")},
    };
}

bool Language::hasSavedChoice() const
{
    return QSettings().contains(kSettingsKey);
}

void Language::apply(const QString &code)
{
    QCoreApplication::removeTranslator(&appTranslator_);
    QCoreApplication::removeTranslator(&qtTranslator_);

    current_ = code;
    if (code != QLatin1String("en")) {
        // Our own strings (compiled into the binary as resources).
        if (appTranslator_.load(QStringLiteral(":/i18n/audioprobe_%1.qm").arg(code)))
            QCoreApplication::installTranslator(&appTranslator_);
        // Qt's standard dialogs (OK/Cancel...), when Qt's translations are installed.
        if (qtTranslator_.load(QStringLiteral("qtbase_%1").arg(code),
                               QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
            QCoreApplication::installTranslator(&qtTranslator_);
    }
    QSettings().setValue(kSettingsKey, code);
}

}  // namespace ap::app
