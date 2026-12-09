// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the band above the transfer function graphs: one row per mic
// with the levels of the mic and the reference input, the delay, and, in large
// numbers, the magnitude, phase and coherence at the frequency under the mouse.
#pragma once

#include <QColor>
#include <QString>
#include <QVector>
#include <QWidget>

#include <cmath>

namespace ap::app {

class TransferReadout : public QWidget {
    Q_OBJECT
public:
    struct Row {
        QString name;
        QColor color;
        double micDb = -200.0;  // input levels (dBFS, RMS)
        double refDb = -200.0;
        QString delay;
        double magnitudeDb = NAN;  // at the cursor (NaN: none)
        double phaseDeg = NAN;
        double coherence = NAN;    // 0..1
    };

    explicit TransferReadout(QWidget *parent = nullptr);
    void setRows(const QVector<Row> &rows);
    void setFrequency(double hz);  // NaN: the mouse is not over a graph
    double frequency() const { return hz_; }

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    int rowHeight() const;
    int headerHeight() const;
    QVector<Row> rows_;
    double hz_ = NAN;
};

}  // namespace ap::app
