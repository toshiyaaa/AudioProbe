// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - waterfall graph: one spectrum per time slice; the first slice
// at the back (up and to the right), later ones towards the front.
#pragma once

#include "analysis/Waterfall.h"

#include <QColor>
#include <QWidget>

namespace ap::app {

class WaterfallView : public QWidget {
    Q_OBJECT
public:
    explicit WaterfallView(QWidget *parent = nullptr);

    void setTitle(const QString &title, QWidget *corner = nullptr);
    void setData(const analysis::Waterfall &w, const QColor &color);
    void setRange(float bottomDb) { bottomDb_ = bottomDb; update(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void placeCorner();
    QColor sliceColor(double t) const;

    QString title_;
    QWidget *corner_ = nullptr;
    analysis::Waterfall data_;
    QColor color_;
    float bottomDb_ = -60.0f;
};

}  // namespace ap::app
