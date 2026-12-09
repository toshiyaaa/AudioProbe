// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - spectrogram: frequency (log) across, as in the spectrum above it,
// time upwards (the newest line at the bottom, older ones move up), level as colour.
#pragma once

#include <QImage>
#include <QString>
#include <QVector>
#include <QWidget>

#include <vector>

namespace ap::app {

class GraphZoom;

class SpectrogramView : public QWidget {
    Q_OBJECT
public:
    explicit SpectrogramView(QWidget *parent = nullptr);

    void setLevelRange(float bottomDb, float topDb);
    // The unit of the colour scale ("dB SPL" or "dBFS").
    void setUnit(const QString &unit);
    void setFrequencyRange(double lowHz, double highHz);
    void setTitle(const QString &title);
    void setCornerWidget(QWidget *corner);
    void clear();

    // One new line (at the bottom): level in dB per FFT bin.
    void addColumn(const std::vector<float> &db, double binHz);

    QSize minimumSizeHint() const override { return {320, 120}; }

    // Zoom: horizontal = frequency (linked with the spectrum), vertical = time.
    GraphZoom *zoom() const { return zoom_; }
    void showFrequencies(double lowHz, double highHz);
    void setNowText(const QString &text) { nowText_ = text; update(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    QRect plotRect() const;
    // The colour scale at the top right: which colour is which level.
    QRect legendBar() const;
    int legendBottom() const;
    void drawLegend(QPainter &p) const;
    void rebuildColumns(std::size_t bins, double binHz);

    QImage image_;
    QVector<QRgb> lut_;
    std::vector<std::pair<std::size_t, std::size_t>> cols_;  // bin range per stored column
    std::size_t colsBins_ = 0;
    double colsBinHz_ = 0;
    QString nowText_;
    QString unit_ = QStringLiteral("dBFS");
    float bottomDb_ = -120.0f;
    float topDb_ = 0.0f;
    double lowHz_ = 20.0;
    double highHz_ = 20000.0;
    QString title_;
    QWidget *corner_ = nullptr;
    void placeCorner();
    int titleRowHeight() const;
    GraphZoom *zoom_ = nullptr;
};

}  // namespace ap::app
