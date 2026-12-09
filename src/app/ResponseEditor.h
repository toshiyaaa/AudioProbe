// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - a microphone response drawn like a graphic equalizer.
//
// One handle per fractional-octave band between 20 Hz and 20 kHz. Dragging
// with the mouse sets every band the pointer passes over, so a curve can be
// traced in one stroke. A picture of a response graph (from a data sheet)
// can be shown behind the bands:
//  - Align mode shows the picture as it is, with two markers (A and B) to
//    put on two known points of its grid.
//  - Trace mode shows the picture moved and stretched so that its grid
//    lies on the editor's own frequency and dB scale.
#pragma once

#include "dsp/MicCorrection.h"

#include <QImage>
#include <QPointF>
#include <QWidget>

#include <vector>

namespace ap::app {

class ResponseEditor : public QWidget {
    Q_OBJECT
public:
    enum class Mode { Trace, Align };

    explicit ResponseEditor(QWidget *parent = nullptr);

    void setMode(Mode mode);
    Mode mode() const { return mode_; }

    // Bands per octave (3, 6, 12, 24). The curve is kept.
    void setResolution(int bandsPerOctave);
    void setDbRange(double plusMinus);

    void setPoints(const std::vector<dsp::CorrectionPoint> &points);
    std::vector<dsp::CorrectionPoint> points() const;
    void flatten();
    // Moves the curve so that 1 kHz is 0 dB.
    void normalizeAt1k();

    // The picture behind the bands: `display` is drawn (already enhanced by
    // the caller), `original` is searched by autoTrace(). Same size.
    void setImage(const QImage &display, const QImage &original);
    // Finds the response line in the aligned picture and sets the bands to
    // it. Bands where no line is found keep the nearest found value.
    // Returns the number of bands found.
    int autoTrace();
    bool hasImage() const { return !image_.isNull(); }
    void setImageOpacity(double opacity);
    // Marker positions in picture pixels, and the values they stand for.
    QPointF markerA() const { return markerA_; }
    QPointF markerB() const { return markerB_; }
    void setMarkers(QPointF a, QPointF b);
    void setMarkerValues(double hzA, double dbA, double hzB, double dbB);
    bool alignmentValid() const;

signals:
    void changed();         // the curve changed
    void markersChanged();  // a marker was moved

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    QSize sizeHint() const override { return {900, 520}; }
    QSize minimumSizeHint() const override { return {480, 300}; }

private:
    QRectF plotRect() const;
    double xOf(double hz) const;
    double hzOf(double x) const;
    double yOf(double db) const;
    double dbOf(double y) const;
    QTransform imageToWidget() const;   // trace mode
    QTransform alignImageToWidget() const;  // align mode: picture fitted to the widget
    void paintTrace(QPainter &p);
    void paintAlign(QPainter &p);
    void setFromStroke(QPointF from, QPointF to);

    Mode mode_ = Mode::Trace;
    int perOctave_ = 6;
    double range_ = 20.0;
    std::vector<double> hz_;
    std::vector<double> db_;
    QImage image_;
    QImage original_;
    double zoom_ = 1.0;   // align mode
    QPointF pan_;         // align mode, widget pixels
    bool panning_ = false;
    QPointF panStart_;
    double opacity_ = 0.6;
    QPointF markerA_, markerB_;
    double hzA_ = 20.0, dbA_ = -20.0, hzB_ = 20000.0, dbB_ = 20.0;
    int dragMarker_ = 0;  // 0 none, 1 A, 2 B
    bool stroking_ = false;
    QPointF lastPos_;
};

}  // namespace ap::app
