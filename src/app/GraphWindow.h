// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - shows a graph in a window of its own (to see it large, or on
// another screen) and puts it back.
//
// The graph widget itself moves into the window, so it keeps being fed and
// keeps its zoom. Its place in the splitter shows a short note with a button
// to bring it back; closing the window brings it back as well.
#pragma once

#include <QObject>
#include <QPointer>
#include <QString>

#include <initializer_list>

class QPushButton;
class QToolButton;
class QSplitter;
class QWidget;

namespace ap::app {

class GraphWindow : public QObject {
    Q_OBJECT
public:
    // graph: a direct child of home.
    GraphWindow(QWidget *graph, QSplitter *home);
    ~GraphWindow() override;

    // The button for the graph's title row (an icon; hidden while the graph is
    // in its own window: its close button puts it back).
    QToolButton *button() const { return button_; }
    // A small widget for a graph's title row: the help button, the zoom
    // buttons (if any) and this button.
    QWidget *corner(QWidget *help, QWidget *zoomButtons = nullptr);

    void setTitle(const QString &title);  // the window's title
    bool isDetached() const { return window_ != nullptr; }
    void detach();
    // Shows or hides the graph in the main window (its settings); while it is in
    // its own window, this shows or hides the note in its place instead.
    void setShown(bool shown);
    void attach();

    // Lends the graph to another place (the custom screen): it moves into
    // `into` (a widget with a layout) and an empty place keeps its room in the
    // splitter. False while it is in its own window.
    bool lend(QWidget *into);
    void takeBack();
    bool isLent() const { return lent_; }
    QWidget *graph() const { return graph_; }

signals:
    void detachedChanged(bool detached);
    // Moved into or out of the splitter (window, custom screen).
    void placeChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void retranslate();

    QWidget *graph_;
    QSplitter *home_;
    QToolButton *button_;
    QString title_;
    QPointer<QWidget> window_;
    QPointer<QWidget> placeholder_;
    QPushButton *backButton_ = nullptr;
    QList<int> sizes_;
    bool lent_ = false;
    QPointer<QWidget> lentPlace_;
    QList<int> lentSizes_;
};

// A row of small widgets for a graph's title (help, zoom buttons...).
QWidget *graphCorner(QWidget *parent, std::initializer_list<QWidget *> widgets);

}  // namespace ap::app
