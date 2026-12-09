// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the custom screen: graphs and meters of different measurements
// side by side, as tiles on a grid.
//
// A tile shows the real graph of its screen (lent while the custom screen is
// shown, given back when another screen is chosen), so it keeps its settings,
// zoom and readings. Tiles snap to a grid of 12 columns; drag the title to
// move a tile, the corner to resize it; tiles never overlap. Layouts are kept
// by name (several), and are part of a session.
#pragma once

#include <QFrame>
#include <QList>
#include <QPointer>
#include <QRect>
#include <QString>
#include <QWidget>

class QComboBox;
class QLabel;
class QPushButton;
class QScrollArea;

namespace ap::app {

class GraphWindow;
class HelpButton;

class CustomPanel : public QWidget {
    Q_OBJECT
public:
    struct Instrument {
        QString id;            // e.g. "transfer.magnitude"
        GraphWindow *window;   // holds the graph
    };
    explicit CustomPanel(QWidget *parent = nullptr);
    ~CustomPanel() override;

    void setInstruments(const QList<Instrument> &instruments);
    // Showing the screen: the tiles borrow their graphs. Leaving it: they go back.
    void activate();
    void deactivate();
    bool isActive() const { return active_; }
    // Name of an instrument, in words.
    static QString instrumentTitle(const QString &id);

protected:
    void changeEvent(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    struct Tile {
        QString id;
        QRect cells;  // in grid cells (x, y, width, height)
        QPointer<QFrame> frame;
        QPointer<QWidget> body;
        QPointer<QWidget> header, grip;
        QPointer<QLabel> title, note;
        bool lent = false;
        int minRows = 3;  // from what the tile holds
    };
    void retranslateUi();
    void loadLayouts();
    void saveLayouts() const;
    void showLayout(const QString &name);
    void rebuildTiles();
    void placeTiles();
    void addInstrument(const QString &id);
    void removeTile(int index);
    void openAddMenu();
    void saveAs();
    void deleteLayout();
    void storeCurrent();
    QRect cellRect(const QRect &cells) const;
    bool fits(const QRect &cells, int except) const;
    void growToMinimum();
    QRect freeSpot(int w, int h) const;
    GraphWindow *windowFor(const QString &id) const;
    void lendAll();
    void takeBackAll();

    QList<Instrument> instruments_;
    QList<Tile> tiles_;
    QList<std::pair<QString, QList<std::pair<QString, QRect>>>> layouts_;  // name, tiles
    QString current_;
    bool active_ = false;

    QLabel *layoutLabel_;
    QComboBox *layoutCombo_;
    QPushButton *addButton_, *saveAsButton_, *deleteButton_;
    QScrollArea *scroll_;
    QWidget *canvas_;
    QLabel *empty_;

    // Dragging
    int dragTile_ = -1;
    bool resizing_ = false;
    QPoint dragStart_;
    QRect dragFrom_;
};

}  // namespace ap::app
