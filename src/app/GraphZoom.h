// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - zooming and moving a graph, the same way in every graph:
// - wheel over the graph: horizontal; Shift + wheel: vertical; over an axis's
//   numbers: that axis only;
// - drag with the left button: zoom to the rectangle drawn;
// - drag with the right (or middle) button: move;
// - double-click: back to the whole range;
// - small buttons at the bottom right of the graph (shown while the mouse is
//   over it, and on touch): horizontal - +, vertical - +, back.
// The graph keeps its "home" range (set by its settings); the zoom never goes
// outside it. Axes may be logarithmic (frequency).
#pragma once

#include <QObject>
#include <QPointF>
#include <QRectF>

#include <functional>

class QMouseEvent;
class QWheelEvent;
class QWidget;
class QToolButton;

namespace ap::app {

class GraphZoom : public QObject {
    Q_OBJECT
public:
    struct Axis {
        double homeLo = 0.0, homeHi = 1.0;  // the whole range
        double lo = 0.0, hi = 1.0;          // shown now
        bool log = false;
        double minSpan = 0.0;               // smallest span (log axes: as a ratio hi/lo)
        bool zoomed() const { return lo != homeLo || hi != homeHi; }
    };

    // graph: the widget that draws; its mouse events must be passed on.
    explicit GraphZoom(QWidget *graph);

    Axis &x() { return x_; }
    Axis &y() { return y_; }
    const Axis &x() const { return x_; }
    const Axis &y() const { return y_; }
    void setEnabledAxes(bool horizontal, bool vertical);

    // A new whole range (from the graph's settings). Keeps the zoom inside it.
    void setHomeX(double lo, double hi);
    void setHomeY(double lo, double hi);
    // Shows this horizontal range (e.g. from a linked graph), without signals.
    void showX(double lo, double hi);
    // Shows this vertical range (the fit button).
    void showY(double lo, double hi);
    // Adds a button that fits the vertical range to the data (the handler does it).
    void setFitHandler(std::function<void()> fit);
    void reset();

    // Mouse handling; return true when used. plot: the drawing area in the graph.
    bool wheel(QWheelEvent *event, const QRectF &plot);
    bool press(QMouseEvent *event, const QRectF &plot);
    bool move(QMouseEvent *event, const QRectF &plot);
    bool release(QMouseEvent *event, const QRectF &plot);
    bool doubleClick(QMouseEvent *event, const QRectF &plot);
    // While zooming to a rectangle: the rectangle to draw (else empty).
    QRectF band() const { return band_; }
    bool dragging() const { return mode_ != Mode::None; }

    // The zoom buttons (icons), for the graph's title row outside the plot.
    // Once taken, they stay visible there.
    QWidget *buttons();
    // Without buttons() taken: places them at the bottom right of the plot,
    // shown while hovering.
    void placeButtons(const QRectF &plot);
    void setButtonsVisible(bool on);

signals:
    void changed();                       // the shown range changed (repaint)
    void xChanged(double lo, double hi);  // for graphs that share the horizontal axis

private:
    enum class Mode { None, Band, Move };
    void zoomAxis(Axis &a, double factor, double at);  // at: 0..1 along the axis
    void moveAxis(Axis &a, double by);                 // by: fraction of the shown span
    void clampAxis(Axis &a) const;
    void emitChanged(bool xMoved);
    void retranslate();

    QWidget *graph_;
    Axis x_, y_;
    bool xOn_ = true, yOn_ = true;
    Mode mode_ = Mode::None;
    QPointF start_, last_;
    QRectF band_;
    QWidget *buttons_ = nullptr;
    QToolButton *xOut_ = nullptr, *xIn_ = nullptr, *yOut_ = nullptr, *yIn_ = nullptr, *home_ = nullptr, *fit_ = nullptr;
    std::function<void()> fitHandler_;
    bool docked_ = false;
    bool eventFilter(QObject *watched, QEvent *event) override;
};

}  // namespace ap::app
