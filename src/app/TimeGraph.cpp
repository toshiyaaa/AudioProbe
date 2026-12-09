// SPDX-License-Identifier: GPL-3.0-only
#include "app/TimeGraph.h"

#include "app/GraphZoom.h"
#include "app/Theme.h"

#include <QMouseEvent>
#include <QWheelEvent>

#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {

// A "nice" step (1, 2 or 5 times a power of ten) giving about `count` steps.
double niceStep(double range, double count)
{
    const double raw = range / std::max(1.0, count);
    const double p = std::pow(10.0, std::floor(std::log10(raw)));
    for (double m : {1.0, 2.0, 5.0, 10.0})
        if (raw <= m * p)
            return m * p;
    return 10.0 * p;
}

QString timeLabel(double seconds, double step)
{
    if (step < 0.1) {
        const double ms = seconds * 1000.0;
        return QString::number(ms, 'f', step < 0.001 ? 1 : 0) + QStringLiteral(" ms");
    }
    return QString::number(seconds, 'f', step < 1.0 ? 1 : 0) + QStringLiteral(" s");
}

}  // namespace

TimeGraph::TimeGraph(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(140);
    setMouseTracking(true);
    zoom_ = new GraphZoom(this);
    zoom_->x().minSpan = 0.0005;  // 0.5 ms
    zoom_->y().minSpan = 0.01;
    zoom_->setHomeX(from_, to_);
    zoom_->setHomeY(bottom_, top_);
    connect(zoom_, &GraphZoom::changed, this, [this] {
        from_ = zoom_->x().lo;
        to_ = zoom_->x().hi;
        bottom_ = zoom_->y().lo;
        top_ = zoom_->y().hi;
        update();
    });
}

void TimeGraph::wheelEvent(QWheelEvent *event)
{
    if (!zoom_->wheel(event, plotRect()))
        QWidget::wheelEvent(event);
}

void TimeGraph::mousePressEvent(QMouseEvent *event)
{
    if (!zoom_->press(event, plotRect()))
        QWidget::mousePressEvent(event);
}

void TimeGraph::mouseMoveEvent(QMouseEvent *event)
{
    zoom_->move(event, plotRect());
    QWidget::mouseMoveEvent(event);
}

void TimeGraph::mouseReleaseEvent(QMouseEvent *event)
{
    if (!zoom_->release(event, plotRect()))
        QWidget::mouseReleaseEvent(event);
}

void TimeGraph::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (!zoom_->doubleClick(event, plotRect()))
        QWidget::mouseDoubleClickEvent(event);
}

void TimeGraph::setTitle(const QString &title, QWidget *corner)
{
    title_ = title;
    if (corner) {
        corner_ = corner;
        corner_->setParent(this);
        corner_->show();
    }
    placeCorner();
    zoom_->placeButtons(plotRect());
    update();
}

void TimeGraph::placeCorner()
{
    if (!corner_)
        return;
    const QFont bf = theme::graphTitleFont(font());
    const int x = 4 + QFontMetrics(bf).horizontalAdvance(title_) + 8;
    corner_->move(x, (titleRowHeight() - corner_->height()) / 2);
}

int TimeGraph::titleRowHeight() const
{
    const int text = QFontMetrics(theme::graphTitleFont(font())).height() + 6;
    return std::max(text, corner_ ? corner_->sizeHint().height() + 4 : 0);
}

void TimeGraph::resizeEvent(QResizeEvent *event)
{
    placeCorner();
    zoom_->placeButtons(plotRect());
    QWidget::resizeEvent(event);
}

void TimeGraph::setSeries(const QList<Series> &series)
{
    series_ = series;
    update();
}

void TimeGraph::setMarkers(const QList<Marker> &markers)
{
    markers_ = markers;
    update();
}

void TimeGraph::setRange(double fromSeconds, double toSeconds, double bottom, double top)
{
    if (toSeconds <= fromSeconds || top <= bottom)
        return;
    // The whole range; the part shown follows the zoom (kept while zoomed in).
    zoom_->setHomeX(fromSeconds, toSeconds);
    zoom_->setHomeY(bottom, top);
    from_ = zoom_->x().lo;
    to_ = zoom_->x().hi;
    bottom_ = zoom_->y().lo;
    top_ = zoom_->y().hi;
    update();
}

void TimeGraph::setEmptyText(const QString &text)
{
    emptyText_ = text;
    update();
}

void TimeGraph::setAxisNote(const QString &text)
{
    if (text == axisNote_)
        return;
    axisNote_ = text;
    update();
}

void TimeGraph::setValueStep(double step)
{
    if (step != step_ && (zoom_->x().zoomed() || zoom_->y().zoomed()))
        zoom_->reset();
    step_ = step;
    update();
}

QRectF TimeGraph::plotRect() const
{
    const int lineH = fontMetrics().height();
    const int note = axisNote_.isEmpty() ? 0 : lineH + 4;
    return QRectF(QPointF(48, std::max(lineH + 14, titleRowHeight() + 4)),
                  QPointF(width() - 12, height() - lineH - 8 - note));
}

void TimeGraph::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const QRectF r = plotRect();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color::plot);
    p.drawRoundedRect(r.adjusted(-1, -1, 1, 1), 8, 8);
    p.setBrush(Qt::NoBrush);
    p.setRenderHint(QPainter::Antialiasing, false);

    auto xFor = [&](double t) { return r.left() + (t - from_) / (to_ - from_) * r.width(); };
    auto yFor = [&](double v) { return r.bottom() - (v - bottom_) / (top_ - bottom_) * r.height(); };
    const QColor grid(255, 255, 255, 22);
    const QColor text = theme::color::muted;

    // Time grid and labels.
    const double tStep = niceStep(to_ - from_, std::max(2.0, r.width() / 110.0));
    for (double t = std::ceil(from_ / tStep - 1e-9) * tStep; t <= to_ + 1e-9; t += tStep) {
        const double x = xFor(t);
        p.setPen(QPen(grid, 1));
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
        p.setPen(text);
        // The label at the left edge starts there (clear of the value labels).
        const bool atLeft = x - r.left() < 30;
        p.drawText(atLeft ? QRectF(r.left(), r.bottom() + 2, 80, fontMetrics().height())
                          : QRectF(x - 40, r.bottom() + 2, 80, fontMetrics().height()),
                   (atLeft ? Qt::AlignLeft : Qt::AlignHCenter) | Qt::AlignTop,
                   timeLabel(std::abs(t) < tStep * 1e-6 ? 0.0 : t, tStep));
    }
    // Value grid and labels.
    double vStep = step_ > 0 ? step_ : niceStep(top_ - bottom_, std::max(2.0, r.height() / 40.0));
    if (step_ > 0 && (top_ - bottom_) / vStep > r.height() / 22.0)  // zoomed out
        vStep = niceStep(top_ - bottom_, std::max(2.0, r.height() / 40.0));
    else if (step_ > 0 && (top_ - bottom_) / vStep < 2.0)  // zoomed in: a finer grid
        vStep = niceStep(top_ - bottom_, std::max(2.0, r.height() / 40.0));
    for (double v = std::floor(top_ / vStep + 1e-9) * vStep; v >= bottom_ - 1e-9; v -= vStep) {
        const double y = yFor(v);
        p.setPen(QPen(grid, 1));
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
        p.setPen(text);
        // The label at the bottom edge sits above the line (clear of the time labels).
        const bool atBottom = r.bottom() - y < 8;
        p.drawText(atBottom ? QRectF(0, y - 20, r.left() - 6, 20) : QRectF(0, y - 10, r.left() - 6, 20),
                   Qt::AlignRight | (atBottom ? Qt::AlignBottom : Qt::AlignVCenter),
                   QString::number(std::abs(v) < vStep * 1e-6 ? 0.0 : v, 'g', 4));
    }

    // Series, clipped to the plot.
    p.save();
    p.setClipRect(r.adjusted(0, -2, 0, 2));
    p.setRenderHint(QPainter::Antialiasing, true);
    for (const Series &s : series_) {
        if (s.values.empty())
            continue;
        QColor c = s.color;
        if (s.faint)
            c.setAlphaF(0.45f);
        p.setPen(QPen(c, s.width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        // At most about one point per pixel column: min and max of each column.
        const auto n = s.values.size();
        const double first = std::max(0.0, (from_ - s.startSeconds) / s.stepSeconds);
        const double last = std::min(static_cast<double>(n - 1), (to_ - s.startSeconds) / s.stepSeconds);
        if (last <= first)
            continue;
        const auto i0 = static_cast<std::size_t>(first), i1 = static_cast<std::size_t>(std::ceil(last));
        const double perPixel = (last - first) / std::max(1.0, r.width());
        QPainterPath path;
        bool started = false;
        auto add = [&](double t, double v) {
            const QPointF pt(xFor(t), yFor(std::clamp(v, bottom_ - (top_ - bottom_), top_ + (top_ - bottom_))));
            if (!started) {
                path.moveTo(pt);
                started = true;
            } else {
                path.lineTo(pt);
            }
        };
        if (perPixel <= 2.0) {
            for (std::size_t i = i0; i <= i1 && i < n; ++i)
                add(s.startSeconds + static_cast<double>(i) * s.stepSeconds, s.values[i]);
        } else {
            const auto cols = static_cast<std::size_t>(r.width());
            for (std::size_t col = 0; col < cols; ++col) {
                const auto a = i0 + static_cast<std::size_t>(static_cast<double>(col) * perPixel);
                const auto b = std::min(n, i0 + static_cast<std::size_t>(static_cast<double>(col + 1) * perPixel) + 1);
                if (a >= b)
                    continue;
                const auto [mn, mx] = std::minmax_element(s.values.begin() + static_cast<std::ptrdiff_t>(a),
                                                          s.values.begin() + static_cast<std::ptrdiff_t>(b));
                const double t = s.startSeconds + static_cast<double>(a) * s.stepSeconds;
                add(t, *mx);
                add(t, *mn);
            }
        }
        p.drawPath(path);
    }
    // Markers.
    for (const Marker &m : markers_) {
        if (m.value < bottom_ || m.value > top_)
            continue;
        const double y = yFor(m.value);
        p.setPen(QPen(theme::color::warning, 1.2, Qt::DashLine));
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
        p.setPen(theme::color::warning);
        p.drawText(QRectF(r.left() + 8, y - fontMetrics().height() - 2, r.width() - 16, fontMetrics().height()),
                   Qt::AlignRight | Qt::AlignBottom, m.label);
    }
    p.restore();

    // Rectangle being drawn to zoom.
    if (!zoom_->band().isEmpty()) {
        QColor fill = theme::color::accent;
        fill.setAlpha(40);
        p.setPen(QPen(theme::color::accent, 1, Qt::DashLine));
        p.setBrush(fill);
        p.drawRect(zoom_->band());
        p.setBrush(Qt::NoBrush);
    }

    // What the axes show, under the time labels.
    if (!axisNote_.isEmpty()) {
        const int lineH = fontMetrics().height();
        p.setPen(text);
        const QRectF nr(r.left(), r.bottom() + lineH + 6, r.width(), lineH + 2);
        p.drawText(nr, Qt::AlignLeft | Qt::AlignVCenter,
                   fontMetrics().elidedText(axisNote_, Qt::ElideRight, static_cast<int>(nr.width())));
    }

    // Title and legend.
    if (!title_.isEmpty()) {
        const QFont bf = theme::graphTitleFont(font());
        p.setFont(bf);
        p.setPen(theme::color::text);
        p.drawText(QRectF(4, 0, 600, titleRowHeight()), Qt::AlignLeft | Qt::AlignVCenter, title_);
        p.setFont(font());
    }
    int lx = width() - 12;
    for (int i = static_cast<int>(series_.size()) - 1; i >= 0; --i) {
        const Series &s = series_[i];
        if (s.name.isEmpty())
            continue;
        const int w = fontMetrics().horizontalAdvance(s.name);
        lx -= w;
        p.setPen(theme::color::text);
        p.drawText(QRectF(lx, 2, w + 2, fontMetrics().height() + 6), Qt::AlignLeft | Qt::AlignVCenter, s.name);
        lx -= 14;
        QColor c = s.color;
        if (s.faint)
            c.setAlphaF(0.6f);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(QPointF(lx + 5, 2 + (fontMetrics().height() + 6) / 2.0), 4, 4);
        p.setBrush(Qt::NoBrush);
        lx -= 12;
    }

    if (series_.isEmpty() && !emptyText_.isEmpty()) {
        p.setPen(theme::color::muted);
        p.drawText(r.adjusted(20, 20, -20, -20), Qt::AlignCenter | Qt::TextWordWrap, emptyText_);
    }
}

}  // namespace ap::app
