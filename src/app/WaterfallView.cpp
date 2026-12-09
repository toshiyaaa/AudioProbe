// SPDX-License-Identifier: GPL-3.0-only
#include "app/WaterfallView.h"

#include "app/Theme.h"

#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace ap::app {

WaterfallView::WaterfallView(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(200);
}

void WaterfallView::setTitle(const QString &title, QWidget *corner)
{
    title_ = title;
    if (corner) {
        corner_ = corner;
        corner_->setParent(this);
        corner_->show();
    }
    placeCorner();
    update();
}

void WaterfallView::placeCorner()
{
    if (!corner_)
        return;
    const QFont bf = theme::graphTitleFont(font());
    const int x = 4 + QFontMetrics(bf).horizontalAdvance(title_) + 8;
    corner_->move(x, (QFontMetrics(bf).height() + 6 - corner_->height()) / 2);
}

void WaterfallView::resizeEvent(QResizeEvent *event)
{
    placeCorner();
    QWidget::resizeEvent(event);
}

void WaterfallView::setData(const analysis::Waterfall &w, const QColor &color)
{
    data_ = w;
    color_ = color;
    update();
}

// The colour of a slice: 0 = the first (bright, near white), 1 = the last
// (the input's colour, dark and faint).
QColor WaterfallView::sliceColor(double t) const
{
    const QColor a = QColor(255, 255, 255), b = color_.isValid() ? color_ : theme::color::accent;
    const QColor c = b.darker(260);
    auto mix = [](const QColor &x, const QColor &y, double u) {
        return QColor::fromRgbF(static_cast<float>(x.redF() + (y.redF() - x.redF()) * u),
                                static_cast<float>(x.greenF() + (y.greenF() - x.greenF()) * u),
                                static_cast<float>(x.blueF() + (y.blueF() - x.blueF()) * u));
    };
    QColor out = t < 0.25 ? mix(a, b, t / 0.25) : mix(b, c, (t - 0.25) / 0.75);
    out.setAlphaF(static_cast<float>(1.0 - 0.45 * t));
    return out;
}

void WaterfallView::paintEvent(QPaintEvent *)
{
    // All slices on the same axes (frequency, level): the first one (the
    // start of the response) bright and thick, later ones darker. A colour
    // scale at the top right gives the time of each colour.
    QPainter p(this);
    const QFontMetrics fm = fontMetrics();
    QFont small = font();
    small.setPointSizeF(font().pointSizeF() * 0.85);
    const QFontMetrics sfm(small);
    const QFont bf = theme::graphTitleFont(font());
    const int titleRow = QFontMetrics(bf).height() + 6;
    const int legendTop = 4, legendH = 8;
    const int legendBottom = legendTop + legendH + 2 + sfm.height();
    const QRectF r(QPointF(52, std::max(titleRow, legendBottom) + 6), QPointF(width() - 13, height() - fm.height() - 8));
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color::plot);
    p.drawRoundedRect(r.adjusted(-1, -1, 1, 1), 8, 8);
    p.setBrush(Qt::NoBrush);

    if (!title_.isEmpty()) {
        p.setFont(bf);
        p.setPen(theme::color::text);
        p.drawText(QRectF(4, 0, 600, titleRow), Qt::AlignLeft | Qt::AlignVCenter, title_);
        p.setFont(font());
    }
    const int n = static_cast<int>(data_.db.size());
    if (n == 0 || data_.hz.size() < 2)
        return;

    const double lowHz = data_.hz.front(), highHz = data_.hz.back();
    // Bottom of the level axis: 15 dB under the typical level of the last
    // slice, in steps of 10 dB, so that the whole decay is above it.
    std::vector<float> last = data_.db.back();
    std::nth_element(last.begin(), last.begin() + static_cast<std::ptrdiff_t>(last.size() / 2), last.end());
    const float median = last[last.size() / 2];
    const float top = 0.0f;
    const float bottom = std::clamp(std::floor((median - 15.0f) / 10.0f) * 10.0f, std::min(bottomDb_, -80.0f), -30.0f);
    auto xFor = [&](double hz) { return r.left() + std::log(hz / lowHz) / std::log(highHz / lowHz) * r.width(); };
    auto yFor = [&](double db) {
        const double t = (std::clamp(static_cast<float>(db), bottom, top) - bottom) / (top - bottom);
        return r.bottom() - t * r.height();
    };

    const QColor grid(255, 255, 255, 26);
    const QColor text = theme::color::muted;
    for (double f : {20.0, 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0, 20000.0}) {
        if (f < lowHz || f > highHz * 1.001)
            continue;
        const double x = xFor(f);
        p.setPen(QPen(grid, 1));
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
        p.setPen(text);
        const QString label = f >= 1000 ? QString::number(f / 1000) + QStringLiteral("k") : QString::number(f);
        p.drawText(QRectF(x - 30, r.bottom() + 2, 60, fm.height()), Qt::AlignHCenter | Qt::AlignTop, label);
    }
    for (float db = top; db >= bottom - 0.01f; db -= 10.0f) {
        const double y = yFor(db);
        p.setPen(QPen(grid, 1));
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
        p.setPen(text);
        p.drawText(QRectF(0, y - 10, r.left() - 6, 20), Qt::AlignRight | Qt::AlignVCenter, QString::number(db));
    }

    // Slices from the last to the first, so that the first is on top.
    p.save();
    p.setClipRect(r.adjusted(-1, -2, 1, 1));
    for (int k = n - 1; k >= 0; --k) {
        const auto &row = data_.db[static_cast<std::size_t>(k)];
        QPainterPath line;
        for (std::size_t j = 0; j < row.size(); ++j) {
            const QPointF pt(xFor(data_.hz[j]), yFor(row[j]));
            if (j == 0)
                line.moveTo(pt);
            else
                line.lineTo(pt);
        }
        const double t = n > 1 ? static_cast<double>(k) / (n - 1) : 0.0;
        p.setPen(QPen(sliceColor(t), k == 0 ? 2.2 : 1.1));
        p.drawPath(line);
    }
    p.restore();

    // The colour scale: time after the start of the response.
    const double t0 = data_.seconds.front() * 1000.0, t1 = data_.seconds.back() * 1000.0;
    const int barW = std::clamp(width() / 4, 120, 320);
    const QRect bar(width() - 13 - barW, legendTop, barW, legendH);
    QLinearGradient g(bar.topLeft(), bar.topRight());
    for (int i = 0; i <= 16; ++i) {
        QColor c = sliceColor(i / 16.0);
        c.setAlpha(255);
        g.setColorAt(i / 16.0, c);
    }
    p.setPen(QPen(QColor(255, 255, 255, 60), 1));
    p.setBrush(g);
    p.drawRect(bar.adjusted(0, 0, -1, -1));
    p.setBrush(Qt::NoBrush);
    p.setFont(small);
    p.setPen(text);
    const double span = std::max(1.0, t1 - t0);
    const double step = span <= 120 ? 20 : span <= 300 ? 50 : span <= 600 ? 100 : 200;
    int lastRight = -(1 << 30);
    for (double ms = std::ceil(t0 / step) * step; ms <= t1 + 0.01; ms += step) {
        const int x = bar.left() + static_cast<int>((ms - t0) / span * bar.width());
        const QString lab = QString::number(ms, 'f', 0);
        const int w = sfm.horizontalAdvance(lab);
        const int left = std::clamp(x - w / 2, bar.left() - w / 2, bar.right() - w / 2 + 2);
        if (left < lastRight + 6)
            continue;
        lastRight = left + w;
        p.drawLine(x, bar.bottom(), x, bar.bottom() + 2);
        p.drawText(QRect(left, bar.bottom() + 2, w + 2, sfm.height()), Qt::AlignLeft | Qt::AlignTop, lab);
    }
    p.setFont(font());
    const QString what = tr("Colour = time after the start (ms)");
    const int tw = fm.horizontalAdvance(what);
    const int titleEnd = 4 + QFontMetrics(bf).horizontalAdvance(title_) + (corner_ ? corner_->width() + 12 : 0) + 12;
    if (bar.left() - tw - 10 > titleEnd)
        p.drawText(QRect(bar.left() - tw - 10, 0, tw + 4, legendBottom), Qt::AlignRight | Qt::AlignVCenter, what);
}

}  // namespace ap::app
