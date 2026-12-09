// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the About window: the icon, the name and the version large,
// then links to the website, the license and the third-party notices.
#pragma once

#include <QDialog>

class QLabel;
class QPushButton;

namespace ap::app {

class AboutDialog : public QDialog {
    Q_OBJECT
public:
    explicit AboutDialog(QWidget *parent = nullptr);

private:
    void retranslateUi();
    // Opens one of the documents: the copy next to the program if there is
    // one, otherwise the copy inside the program (written to a temporary file).
    void openDocument(const QString &resource, const QString &fileName);

    QLabel *version_ = nullptr;
    QLabel *contact_ = nullptr;
    QLabel *status_ = nullptr;
    QPushButton *website_ = nullptr;
    QPushButton *license_ = nullptr;
    QPushButton *notices_ = nullptr;
};

}  // namespace ap::app
