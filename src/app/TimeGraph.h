// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - a graph over time (linear axis): impulse response waveform,
// energy-time curve and decay curves.
#pragma once

#include <QColor>
#include <QList>
#include <QWidget>

#include <vector>

namespace ap::app {

class GraphZoom;

class TimeGraph : public QWidget {
    Q_OBJECT
public:
    struct Series {
        std::vector<float> values;
        double startSeconds = 0;  // time of values[0]
        double stepSeconds = 0.001;
        QColor color;
        double width = 2.0;
        bool faint = false;
        QString name;  // legend (empty = not listed)
    };
    struct Marker {  // a horizontal dashed line with a label (e.g. the noise level)
        double value = 0;
        QString label;
    };

    explicit TimeGraph(QWidget *parent = nullptr);

    void setTitle(const QString &title, QWidget *corner = nullptr);
    void setSeries(const QList<Series> &series);
    void setMarkers(const QList<Marker> &markers);
    void setRange(double fromSeconds, double toSeconds, double bottom, double top);
    void setEmptyText(const QString &text);
    // A line under the time labels saying what the axes (and lines) show. Empty: none.
    void setAxisNote(const QString &text);
    // Grid spacing of the values (0 = automatic). Another step means another
    // kind of graph (waveform, decay): the zoom goes back to the whole range.
    void setValueStep(double step);
    GraphZoom *zoom() const { return zoom_; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    QRectF plotRect() const;
    void placeCorner();
    int titleRowHeight() const;

    QString title_;
    QWidget *corner_ = nullptr;
    QList<Series> series_;
    QList<Marker> markers_;
    double from_ = 0, to_ = 1, bottom_ = -80, top_ = 0, step_ = 0;
    QString emptyText_;
    QString axisNote_;
    GraphZoom *zoom_ = nullptr;
};

}  // namespace ap::app
