// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - spectrum graph: logarithmic frequency axis, level in dB.
// Shows band levels as bars or lines, and FFT spectra as lines. Hovering the
// mouse shows the frequency and the level of every trace.
#pragma once

#include <QColor>
#include <QList>
#include <QPointF>
#include <QString>
#include <QWidget>

#include <cmath>

#include <vector>

namespace ap::app {

class GraphZoom;

class SpectrumView : public QWidget {
    Q_OBJECT
    // Used by the report pictures (each one shows its frequency scale).
    Q_PROPERTY(bool frequencyLabelsVisible READ frequencyLabelsVisible WRITE setFrequencyLabelsVisible)
public:
    struct Trace {
        QString name;
        QColor color;
        bool bands = false;       // true: hz/lo/hi are band centre/edges
        std::vector<float> hz;    // band centres, or bin frequencies
        std::vector<float> lo, hi;  // band edges (bands only)
        std::vector<float> db;    // level per band/bin
        bool emphasised = false;  // drawn thicker (e.g. the average)
        bool points = false;      // hz: arbitrary (e.g. log-spaced) points, drawn as given
        bool wrap = false;        // values wrap at ±180 (phase): no line across the jump
        bool fill = true;         // soft fill below the line
        bool faded = false;       // drawn thinner and lighter (stored traces)
        // How reliable each point or band is (0..1, e.g. the coherence, or 0 for
        // a band finer than the FFT resolution). Below kReliable: drawn faint.
        // Empty: all reliable.
        std::vector<float> weight;
    };

    static constexpr float kReliable = 0.5f;

    explicit SpectrumView(QWidget *parent = nullptr);
    // Shows the vertical range that holds the lines now shown (reliable points
    // only), widening the whole range if they go beyond it. Not for wrapped values.
    void fitValues();
    // A second set of lines on a right-hand axis of 0..100 % (the coherence on
    // the magnitude graph), drawn thin under the main lines. Empty: no axis.
    void setOverlay(const QList<Trace> &overlay, const QString &unit = QStringLiteral("%"));
    // A cursor line at this frequency, from a linked graph (NaN: none).
    void setCursorHz(double hz);
    // false: no value box while hovering (a readout elsewhere shows the values).
    void setHoverBoxVisible(bool on) { hoverBox_ = on; update(); }

    void setTraces(const QList<Trace> &traces);
    void setBarsForBands(bool bars) { bars_ = bars; update(); }
    void setLevelRange(float bottomDb, float topDb);
    void setValueStep(float step) { step_ = step; update(); }  // 0 = automatic
    void setLegendVisible(bool on) { legend_ = on; update(); }
    void setUnitLabelVisible(bool on) { unitLabel_ = on; update(); }  // the unit is still used in the readout
    // Title drawn at the top left of the graph; `corner` (e.g. a "?" button) is placed after it.
    void setTitle(const QString &title, QWidget *corner = nullptr);
    // Frequency numbers under the graph (off when another graph below shows them).
    void setFrequencyLabelsVisible(bool on);
    bool frequencyLabelsVisible() const { return freqLabels_; }
    void setFrequencyRange(double lowHz, double highHz);
    void setUnit(const QString &unit) { unit_ = unit; update(); }
    void setEmptyText(const QString &text) { emptyText_ = text; update(); }

    QSize minimumSizeHint() const override { return {320, 90}; }

    // Zoom and move (wheel, drag, double-click, buttons). Graphs stacked on the
    // same frequency axis link through zoom()->xChanged and showFrequencies().
    GraphZoom *zoom() const { return zoom_; }
    void showFrequencies(double lowHz, double highHz);

signals:
    // The mouse is at this frequency over the plot (NaN: it left).
    void hoverHz(double hz);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    QRectF plotRect() const;
    double xFor(double hz, const QRectF &r) const;
    double hzFor(double x, const QRectF &r) const;
    double yFor(double db, const QRectF &r) const;
    float valueAt(const Trace &t, double hz) const;

    QList<Trace> traces_;
    bool bars_ = true;
    float bottomDb_ = -120.0f;
    float topDb_ = 0.0f;
    float step_ = 0.0f;
    bool legend_ = true;
    bool unitLabel_ = true;
    bool freqLabels_ = true;
    QString title_;
    QWidget *corner_ = nullptr;
    void placeCorner();
    int titleRowHeight() const;  // the title and its buttons (tall enough for both)
    double lowHz_ = 20.0;
    double highHz_ = 20000.0;
    QString unit_ = QStringLiteral("dBFS");
    QString emptyText_;
    bool hover_ = false;
    bool hoverBox_ = true;
    double cursorHz_ = NAN;
    QList<Trace> overlay_;
    QString overlayUnit_;
    QPointF mouse_;
    GraphZoom *zoom_ = nullptr;
    void fromZoom();
};

// Formats a frequency for labels: "63", "1k", "1.25k", "12.5k".
QString formatHz(double hz, bool precise = false);

}  // namespace ap::app
