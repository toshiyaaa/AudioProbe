// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - list of stored traces: colour, name (editable), show, delete.
#pragma once

#include <QWidget>

class QLabel;
class QPushButton;
class QVBoxLayout;

namespace ap::app {

class TraceLibrary;

class TracesPanel : public QWidget {
    Q_OBJECT
public:
    explicit TracesPanel(TraceLibrary *library, QWidget *parent = nullptr);

protected:
    void changeEvent(QEvent *event) override;

private:
    void rebuild();
    void importFile();
    void exportTrace(const QString &id);
    void calculate();

    TraceLibrary *library_;
    QVBoxLayout *list_ = nullptr;
    QLabel *empty_ = nullptr;
    QPushButton *importButton_ = nullptr;
    QPushButton *mathButton_ = nullptr;
    QList<QWidget *> rows_;
};

}  // namespace ap::app
