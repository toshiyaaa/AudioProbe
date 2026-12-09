// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the order and the sizes of the graphs of one screen.
//
// The graphs of a screen sit in a splitter, one above the other. Their sizes
// change by dragging the borders (kept), whether they are shown is set with
// the screen's buttons, and their order with a small dialog (kept).
#pragma once

#include <QList>
#include <QObject>
#include <QString>

#include <functional>

class QSplitter;
class QWidget;

namespace ap::app {

class GraphWindow;

class GraphArranger : public QObject {
    Q_OBJECT
public:
    struct Graph {
        QString id;            // stable, e.g. "magnitude"
        GraphWindow *window;   // the graph's window helper (holds the graph)
    };
    // settingsKey: e.g. "transfer/graphs". keepSizes: also keep the sizes
    // (false when the screen keeps them itself).
    GraphArranger(QSplitter *splitter, const QString &settingsKey, QList<Graph> graphs,
                  std::function<QString(const QString &id)> title, bool keepSizes, QObject *parent);

    // The order (and sizes) kept before; call once the screen is built.
    void restore();
    void openDialog(QWidget *parent);

signals:
    void orderChanged();

private:
    void applyOrder(const QStringList &ids);
    QStringList currentOrder() const;
    void saveSizes() const;

    QSplitter *splitter_;
    QString key_;
    QList<Graph> graphs_;
    std::function<QString(const QString &)> title_;
    bool keepSizes_;
};

}  // namespace ap::app
