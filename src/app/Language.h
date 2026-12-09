// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - UI language (English or Japanese, chosen by the user).
#pragma once

#include <QObject>
#include <QString>
#include <QTranslator>
#include <QList>

namespace ap::app {

struct LanguageOption {
    QString code;        // "en", "ja"
    QString nativeName;  // shown in the menu in its own script, never translated
};

class Language : public QObject {
    Q_OBJECT
public:
    explicit Language(QObject *parent = nullptr);

    static QList<LanguageOption> options();
    static QString defaultCode() { return QStringLiteral("en"); }

    // Saved choice, or English when nothing is saved yet.
    QString current() const { return current_; }
    bool hasSavedChoice() const;

    // Installs the translators and saves the choice. Widgets receive
    // QEvent::LanguageChange and retranslate themselves.
    void apply(const QString &code);

private:
    QString current_;
    QTranslator appTranslator_;
    QTranslator qtTranslator_;
};

}  // namespace ap::app
