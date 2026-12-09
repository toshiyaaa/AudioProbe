// SPDX-License-Identifier: GPL-3.0-only
#include "app/SpectrumView.h"

#include "app/GraphZoom.h"
#include "app/Theme.h"

#include <QMouseEvent>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace ap::app {


QString formatHz(double hz, bool precise)
{
    if (hz >= 1000.0) {
        const double k = hz / 1000.0;
        return QString::number(k, 'g', precise ? 4 : 3) + QLatin1Char('k');
    }
    return QString::number(hz, 'g', precise ? 4 : 3);
}

SpectrumView::SpectrumView(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    zoom_ = new GraphZoom(this);
    zoom_->x().log = true;
    zoom_->x().minSpan = 1.12;  // about 1/6 octave
    zoom_->y().minSpan = 3.0;
    zoom_->setHomeX(lowHz_, highHz_);
    zoom_->setHomeY(bottomDb_, topDb_);
    connect(zoom_, &GraphZoom::changed, this, &SpectrumView::fromZoom);
}

void SpectrumView::fromZoom()
{
    lowHz_ = zoom_->x().lo;
    highHz_ = zoom_->x().hi;
    bottomDb_ = static_cast<float>(zoom_->y().lo);
    topDb_ = static_cast<float>(zoom_->y().hi);
    update();
}

void SpectrumView::showFrequencies(double lowHz, double highHz)
{
    zoom_->showX(lowHz, highHz);
}

void SpectrumView::wheelEvent(QWheelEvent *event)
{
    if (!zoom_->wheel(event, plotRect()))
        QWidget::wheelEvent(event);
}

void SpectrumView::mousePressEvent(QMouseEvent *event)
{
    if (!zoom_->press(event, plotRect()))
        QWidget::mousePressEvent(event);
}

void SpectrumView::mouseReleaseEvent(QMouseEvent *event)
{
    if (!zoom_->release(event, plotRect()))
        QWidget::mouseReleaseEvent(event);
}

void SpectrumView::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (!zoom_->doubleClick(event, plotRect()))
        QWidget::mouseDoubleClickEvent(event);
}

void SpectrumView::setTraces(const QList<Trace> &traces)
{
    traces_ = traces;
    update();
}

void SpectrumView::setTitle(const QString &title, QWidget *corner)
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

void SpectrumView::placeCorner()
{
    if (!corner_)
        return;
    const QFont bf = theme::graphTitleFont(font());
    const int x = 4 + QFontMetrics(bf).horizontalAdvance(title_) + 8;
    corner_->move(x, (titleRowHeight() - corner_->height()) / 2);
}

int SpectrumView::titleRowHeight() const
{
    const int text = QFontMetrics(theme::graphTitleFont(font())).height() + 6;
    return std::max(text, corner_ ? corner_->sizeHint().height() + 4 : 0);
}

void SpectrumView::resizeEvent(QResizeEvent *event)
{
    placeCorner();
    zoom_->placeButtons(plotRect());
    QWidget::resizeEvent(event);
}

void SpectrumView::setFrequencyLabelsVisible(bool on)
{
    freqLabels_ = on;
    zoom_->placeButtons(plotRect());
    update();
}

void SpectrumView::setLevelRange(float bottomDb, float topDb)
{
    if (topDb - bottomDb < 10.0f)
        return;
    zoom_->setHomeY(bottomDb, topDb);
    fromZoom();
}

void SpectrumView::setFrequencyRange(double lowHz, double highHz)
{
    if (lowHz <= 0.0 || highHz <= lowHz)
        return;
    zoom_->setHomeX(lowHz, highHz);
    fromZoom();
}

QRectF SpectrumView::plotRect() const
{
    const int lineH = fontMetrics().height();
    const bool topRow = !title_.isEmpty() || unitLabel_ || (legend_ && traces_.size() > 1);
    return QRectF(QPointF(48, topRow ? std::max(lineH + 12, titleRowHeight() + 4) : 8),
                  QPointF(width() - (overlay_.isEmpty() ? 12 : 44), height() - (freqLabels_ ? lineH + 8 : 6)));
}

double SpectrumView::xFor(double hz, const QRectF &r) const
{
    const double t = std::log(hz / lowHz_) / std::log(highHz_ / lowHz_);
    return r.left() + t * r.width();
}

double SpectrumView::hzFor(double x, const QRectF &r) const
{
    const double t = (x - r.left()) / r.width();
    return lowHz_ * std::pow(highHz_ / lowHz_, t);
}

double SpectrumView::yFor(double db, const QRectF &r) const
{
    // Outside the shown range the line leaves the plot (it is clipped), as when zoomed in.
    const double span = topDb_ - bottomDb_;
    const double t = (std::clamp<double>(db, bottomDb_ - span, topDb_ + span) - bottomDb_) / span;
    return r.bottom() - t * r.height();
}

float SpectrumView::valueAt(const Trace &t, double hz) const
{
    if (t.db.empty())
        return -300.0f;
    if (t.bands) {
        for (std::size_t i = 0; i < t.db.size(); ++i)
            if (hz >= t.lo[i] && hz < t.hi[i])
                return t.db[i];
        return -300.0f;
    }
    // Nearest bin (bins are evenly spaced).
    if (t.hz.size() < 2)
        return t.db.front();
    if (t.points) {  // nearest point (hz ascending)
        const auto it = std::lower_bound(t.hz.begin(), t.hz.end(), static_cast<float>(hz));
        std::size_t k = static_cast<std::size_t>(it - t.hz.begin());
        if (k >= t.hz.size())
            k = t.hz.size() - 1;
        else if (k > 0 && hz - t.hz[k - 1] < t.hz[k] - hz)
            --k;
        return t.db[k];
    }
    const double step = t.hz[1] - t.hz[0];
    const auto k = static_cast<std::size_t>(std::clamp(std::lround((hz - t.hz[0]) / step), 0L,
                                                       static_cast<long>(t.db.size() - 1)));
    return t.db[k];
}

void SpectrumView::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const QRectF r = plotRect();
    if (r.width() < 50 || r.height() < 24)
        return;
    const QColor text = theme::color::muted;
    const QColor grid(255, 255, 255, 28);
    const QColor gridStrong(255, 255, 255, 64);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color::plot);
    p.drawRoundedRect(r.adjusted(-1, -1, 1, 1), 8, 8);
    p.setRenderHint(QPainter::Antialiasing, false);

    // ---- Grid and labels ----
    p.setPen(QPen(grid, 1));
    const double majors[] = {20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000};
    for (double decade = 10; decade <= 100000; decade *= 10)
        for (int m = 1; m < 10; ++m) {
            const double f = decade * m;
            if (f < lowHz_ || f > highHz_)
                continue;
            const double x = xFor(f, r);
            p.setPen(QPen(m == 1 ? gridStrong : grid, 1));
            p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
        }
    p.setPen(text);
    for (double f : majors) {
        if (!freqLabels_ || f < lowHz_ || f > highHz_)
            continue;
        const double x = xFor(f, r);
        p.drawText(QRectF(x - 30, r.bottom() + 2, 60, fontMetrics().height()), Qt::AlignHCenter | Qt::AlignTop,
                   formatHz(f));
    }
    // The set step, unless the range shown is too small for it (zoomed or fitted).
    const float range = topDb_ - bottomDb_;
    float step = step_ > 0 && range >= 3.0f * step_ ? step_ : range > 80 ? 10.0f : range > 30 ? 6.0f : range > 12 ? 3.0f : 1.0f;
    // Keep the labels apart: double the step until they fit.
    while (r.height() * step / (topDb_ - bottomDb_) < fontMetrics().height() * 1.5 && step < (topDb_ - bottomDb_))
        step *= 2.0f;
    for (float db = std::floor(topDb_ / step + 0.001f) * step; db >= bottomDb_ - 0.01f; db -= step) {
        const double y = yFor(db, r);
        p.setPen(QPen(grid, 1));
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
        p.setPen(text);
        p.drawText(QRectF(0, y - 10, r.left() - 6, 20), Qt::AlignRight | Qt::AlignVCenter, QString::number(db, 'g', 4));
    }
    if (!title_.isEmpty()) {
        const QFont bf = theme::graphTitleFont(font());
        p.setFont(bf);
        p.setPen(theme::color::text);
        p.setRenderHint(QPainter::TextAntialiasing, true);
        p.drawText(QRectF(4, 0, 600, titleRowHeight()), Qt::AlignLeft | Qt::AlignVCenter, title_);
        p.setFont(font());
        p.setPen(text);
    } else if (unitLabel_) {
        p.drawText(QRectF(4, 2, 200, fontMetrics().height()), Qt::AlignLeft | Qt::AlignVCenter, unit_);
    }

    if (traces_.isEmpty() && !emptyText_.isEmpty()) {
        p.setPen(theme::color::muted);
        p.drawText(r.adjusted(20, 20, -20, -20), Qt::AlignCenter | Qt::TextWordWrap, emptyText_);
    }

    // ---- Overlay on the right-hand axis (0..100) ----
    if (!overlay_.isEmpty()) {
        p.setPen(text);
        for (int v = 0; v <= 100; v += 25) {
            const double y = r.bottom() - r.height() * v / 100.0;
            p.drawText(QRectF(r.right() + 6, y - 10, 40, 20), Qt::AlignLeft | Qt::AlignVCenter,
                       QString::number(v) + (v == 100 ? overlayUnit_ : QString()));
        }
        p.save();
        p.setClipRect(r);
        p.setRenderHint(QPainter::Antialiasing, true);
        for (const Trace &t : overlay_) {
            QPainterPath path;
            bool started = false;
            for (std::size_t i = 0; i < t.db.size() && i < t.hz.size(); ++i) {
                if (t.hz[i] < lowHz_ * 0.8 || t.hz[i] > highHz_ * 1.25)
                    continue;
                const QPointF pt(xFor(t.hz[i], r), r.bottom() - r.height() * std::clamp(t.db[i], 0.0f, 100.0f) / 100.0);
                if (started)
                    path.lineTo(pt);
                else
                    path.moveTo(pt);
                started = true;
            }
            QColor c = t.color;
            c.setAlpha(110);
            p.setPen(QPen(c, 1.1, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
            p.setBrush(Qt::NoBrush);
            p.drawPath(path);
        }
        p.restore();
    }

    // ---- Traces ----
    p.save();
    p.setClipRect(r);
    p.setRenderHint(QPainter::Antialiasing, true);
    for (const Trace &t : traces_) {
        if (t.db.empty())
            continue;
        const qreal width = t.emphasised ? 2.8 : t.faded ? 1.4 : 2.0;
        // Soft fill: strong at the top of the plot, fading towards the bottom.
        QLinearGradient grad(r.topLeft(), r.bottomLeft());
        QColor top = t.color, bottom = t.color;
        const bool several = traces_.size() > 1;
        top.setAlpha(several ? 120 : 190);
        bottom.setAlpha(several ? 12 : 30);
        grad.setColorAt(0.0, top);
        grad.setColorAt(1.0, bottom);
        if (t.bands && bars_) {
            const double gap = std::clamp((xFor(t.hi[0], r) - xFor(t.lo[0], r)) * 0.12, 1.0, 4.0);
            const bool weighted = t.weight.size() == t.db.size();
            for (std::size_t i = 0; i < t.db.size(); ++i) {
                const double x0 = xFor(t.lo[i], r) + gap / 2, x1 = xFor(t.hi[i], r) - gap / 2;
                const double y = yFor(t.db[i], r);
                if (y >= r.bottom())
                    continue;
                const bool weak = weighted && t.weight[i] < kReliable;
                QPainterPath bar;
                const double rad = std::min(3.0, (x1 - x0) / 2);
                bar.addRoundedRect(QRectF(QPointF(x0, y), QPointF(x1, r.bottom() + rad)), rad, rad);
                if (weak) {
                    // Not dependable: outline only, faint.
                    QColor c = t.color;
                    c.setAlpha(70);
                    p.setPen(QPen(c, 1.0, Qt::DashLine));
                    p.setBrush(Qt::NoBrush);
                    p.drawPath(bar);
                    continue;
                }
                p.fillPath(bar, grad);
                p.setPen(QPen(t.color, width, Qt::SolidLine, Qt::RoundCap));
                p.drawLine(QPointF(x0 + rad / 2, y), QPointF(x1 - rad / 2, y));
            }
            continue;
        }
        QPainterPath path;
        QPainterPath faint;  // unreliable stretches (low weight)
        bool started = false;
        if (t.points) {
            const bool weighted = t.weight.size() == t.db.size();
            QPointF prev;
            bool havePrev = false;
            for (std::size_t i = 0; i < t.db.size(); ++i) {
                // One point beyond each edge, so the line reaches the edge.
                const bool inside = t.hz[i] >= lowHz_ && t.hz[i] <= highHz_;
                const bool nextIn = i + 1 < t.db.size() && t.hz[i + 1] >= lowHz_;
                const bool prevIn = i > 0 && t.hz[i - 1] <= highHz_;
                if (!inside && !(t.hz[i] < lowHz_ && nextIn) && !(t.hz[i] > highHz_ && prevIn)) {
                    havePrev = false;
                    continue;
                }
                const QPointF pt(xFor(t.hz[i], r), yFor(t.db[i], r));
                const bool jump = t.wrap && i > 0 && std::fabs(t.db[i] - t.db[i - 1]) > 180.0f;
                if (havePrev && !jump) {
                    const bool weak = weighted && std::min(t.weight[i], t.weight[i - 1]) < kReliable;
                    QPainterPath &into = weak ? faint : path;
                    if (into.isEmpty() || into.currentPosition() != prev)
                        into.moveTo(prev);
                    into.lineTo(pt);
                }
                prev = pt;
                havePrev = true;
                started = true;
            }
        } else if (t.bands) {
            const bool weighted = t.weight.size() == t.db.size();
            QPointF prev;
            for (std::size_t i = 0; i < t.db.size(); ++i) {
                const QPointF pt(xFor(t.hz[i], r), yFor(t.db[i], r));
                if (i > 0) {
                    const bool weak = weighted && std::min(t.weight[i], t.weight[i - 1]) < kReliable;
                    QPainterPath &into = weak ? faint : path;
                    if (into.isEmpty() || into.currentPosition() != prev)
                        into.moveTo(prev);
                    into.lineTo(pt);
                }
                prev = pt;
                started = true;
            }
        } else {
            // FFT bins: one point per pixel column (the highest bin in it).
            double colX = -1;
            float colMax = -1e9f;
            for (std::size_t k = 0; k < t.db.size(); ++k) {
                const double f = t.hz[k];
                if (f < lowHz_ * 0.9 || f > highHz_ * 1.1)
                    continue;
                const double x = std::floor(xFor(f, r));
                if (x != colX && colX >= -0.5) {
                    const QPointF pt(colX, yFor(colMax, r));
                    if (started)
                        path.lineTo(pt);
                    else
                        path.moveTo(pt);
                    started = true;
                    colMax = -1e9f;
                }
                colX = x;
                colMax = std::max(colMax, t.db[k]);
            }
            if (colX >= 0)
                path.lineTo(QPointF(colX, yFor(colMax, r)));
        }
        if (t.fill && !t.emphasised && !t.wrap && !path.isEmpty() && !t.points) {
            QPainterPath area = path;
            area.lineTo(path.currentPosition().x(), r.bottom() + 2);
            area.lineTo(path.elementAt(0).x, r.bottom() + 2);
            area.closeSubpath();
            QLinearGradient g2 = grad;
            QColor a = t.color;
            a.setAlpha(several ? 60 : 90);
            g2.setColorAt(0.0, a);
            a.setAlpha(0);
            g2.setColorAt(1.0, a);
            p.fillPath(area, g2);
        }
        QColor line = t.color;
        if (t.faded)
            line.setAlpha(190);
        p.setPen(QPen(line, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);  // a line only: never fill the area under it (it would hide other traces)
        p.drawPath(path);
        if (!faint.isEmpty()) {
            QColor weak = t.color;
            weak.setAlpha(55);
            p.setPen(QPen(weak, 1.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPath(faint);
        }
    }
    p.restore();

    // ---- Legend (top right, in the title row; inside the plot when the row
    // has no room, e.g. a narrow graph on the custom screen) ----
    if (legend_ && traces_.size() > 1) {
        const QFontMetrics fm = fontMetrics();
        QList<int> widths;
        int total = 0;
        for (const Trace &t : traces_) {
            widths << fm.horizontalAdvance(t.name) + 22;
            total += widths.last();
        }
        int free = 0;  // the first x the title row leaves free
        if (corner_ && corner_->isVisible())
            free = corner_->geometry().right() + 12;
        else if (!title_.isEmpty())
            free = 12 + fm.horizontalAdvance(title_) + 24;
        const int rowH = fm.height() + 4;
        p.setRenderHint(QPainter::Antialiasing, true);
        auto item = [&](int i, int x, int y) {
            p.setPen(Qt::NoPen);
            p.setBrush(traces_[i].color);
            p.drawEllipse(QRectF(x + 1, y + (rowH - 10) / 2.0, 10, 10));
            p.setPen(theme::color::text);
            p.drawText(QRect(x + 16, y, widths[i] - 16, rowH), Qt::AlignLeft | Qt::AlignVCenter, traces_[i].name);
        };
        if (r.right() - total >= free) {
            int x = static_cast<int>(r.right());
            for (int i = traces_.size() - 1; i >= 0; --i) {
                x -= widths[i];
                item(i, x, 0);
            }
        } else {
            // Lines from the top right of the plot, on a dark box.
            const int maxW = std::max(60, static_cast<int>(r.width()) - 16);
            QList<QList<int>> lines{{}};
            int lineW = 0;
            for (int i = 0; i < traces_.size(); ++i) {
                if (!lines.last().isEmpty() && lineW + widths[i] > maxW) {
                    lines.append(QList<int>());
                    lineW = 0;
                }
                lines.last() << i;
                lineW += widths[i];
            }
            int boxW = 0;
            for (const auto &l : lines) {
                int lw = 0;
                for (int i : l)
                    lw += widths[i];
                boxW = std::max(boxW, lw);
            }
            const QRectF box(r.right() - boxW - 10, r.top() + 4, boxW + 6, lines.size() * rowH + 4);
            QColor bg = theme::color::window;
            bg.setAlpha(210);
            p.setPen(Qt::NoPen);
            p.setBrush(bg);
            p.drawRoundedRect(box, 6, 6);
            int y = static_cast<int>(box.top()) + 2;
            for (const auto &l : lines) {
                int x = static_cast<int>(box.left()) + 3;
                for (int i : l) {
                    item(i, x, y);
                    x += widths[i];
                }
                y += rowH;
            }
        }
    }

    // ---- Rectangle being drawn to zoom ----
    if (!zoom_->band().isEmpty()) {
        p.setRenderHint(QPainter::Antialiasing, false);
        QColor fill = theme::color::accent;
        fill.setAlpha(40);
        p.setPen(QPen(theme::color::accent, 1, Qt::DashLine));
        p.setBrush(fill);
        p.drawRect(zoom_->band());
    }

    // ---- Cursor from a linked graph ----
    if (!(hover_ && r.contains(mouse_)) && std::isfinite(cursorHz_) && cursorHz_ >= lowHz_ && cursorHz_ <= highHz_) {
        const double x = xFor(cursorHz_, r);
        p.setPen(QPen(QColor(255, 255, 255, 120), 1, Qt::DashLine));
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
    }

    // ---- Hover readout ----
    if (hover_ && r.contains(mouse_) && !zoom_->dragging() && !hoverBox_) {
        p.setPen(QPen(QColor(255, 255, 255, 120), 1, Qt::DashLine));
        p.drawLine(QPointF(mouse_.x(), r.top()), QPointF(mouse_.x(), r.bottom()));
    }
    if (hover_ && hoverBox_ && r.contains(mouse_) && !zoom_->dragging()) {
        const double hz = hzFor(mouse_.x(), r);
        p.setPen(QPen(QColor(255, 255, 255, 120), 1, Qt::DashLine));
        p.drawLine(QPointF(mouse_.x(), r.top()), QPointF(mouse_.x(), r.bottom()));
        QStringList lines;
        lines << formatHz(hz, true) + QStringLiteral(" Hz");
        for (const Trace &t : traces_) {
            const float v = valueAt(t, hz);
            lines << QStringLiteral("%1: %2 %3").arg(t.name, v > -250 ? QString::number(v, 'f', 1) : QStringLiteral("—"), unit_);
        }
        const QString s = lines.join(QLatin1Char('\n'));
        QRect box = fontMetrics().boundingRect(QRect(0, 0, 400, 400), Qt::AlignLeft, s).adjusted(-10, -7, 10, 7);
        box.moveTopLeft(QPoint(static_cast<int>(mouse_.x()) + 12, static_cast<int>(r.top()) + 8));
        if (box.right() > r.right())
            box.moveRight(static_cast<int>(mouse_.x()) - 12);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(QPen(theme::color::border, 1));
        p.setBrush(QColor(28, 32, 42, 235));
        p.drawRoundedRect(QRectF(box), 8, 8);
        p.setPen(theme::color::text);
        p.drawText(box.adjusted(10, 7, -10, -7), Qt::AlignLeft, s);
    }
}

void SpectrumView::mouseMoveEvent(QMouseEvent *event)
{
    hover_ = true;
    mouse_ = event->position();
    zoom_->move(event, plotRect());
    const QRectF r = plotRect();
    emit hoverHz(r.contains(mouse_) ? hzFor(mouse_.x(), r) : NAN);
    update();
}

void SpectrumView::leaveEvent(QEvent *)
{
    hover_ = false;
    emit hoverHz(NAN);
    update();
}

void SpectrumView::setOverlay(const QList<Trace> &overlay, const QString &unit)
{
    const bool axis = overlay_.isEmpty() != overlay.isEmpty();
    overlay_ = overlay;
    overlayUnit_ = unit;
    if (axis)
        zoom_->placeButtons(plotRect());
    update();
}

void SpectrumView::setCursorHz(double hz)
{
    if (hz == cursorHz_ || (std::isnan(hz) && std::isnan(cursorHz_)))
        return;
    cursorHz_ = hz;
    update();
}

}  // namespace ap::app

namespace ap::app {

void SpectrumView::fitValues()
{
    float lo = 1e9f, hi = -1e9f;
    auto scan = [&](bool storedToo) {
        for (const Trace &t : traces_) {
            if (t.wrap || (t.faded && !storedToo))
                continue;
            const bool weighted = t.weight.size() == t.db.size();
            for (std::size_t i = 0; i < t.db.size() && i < t.hz.size(); ++i) {
                if (t.hz[i] < lowHz_ || t.hz[i] > highHz_ || !std::isfinite(t.db[i]))
                    continue;
                if (weighted && t.weight[i] < kReliable)
                    continue;
                lo = std::min(lo, t.db[i]);
                hi = std::max(hi, t.db[i]);
            }
        }
    };
    scan(false);
    if (lo > hi)
        scan(true);
    if (lo > hi)
        return;
    // Round outwards to a tidy step, with a little room.
    const float span = hi - lo;
    const float step = span > 60.0f ? 10.0f : span > 24.0f ? 6.0f : 3.0f;
    float bottom = std::floor((lo - step * 0.5f) / step) * step;
    float top = std::ceil((hi + step * 0.5f) / step) * step;
    if (top - bottom < 12.0f) {
        const float c = (top + bottom) / 2;
        bottom = std::floor((c - 6.0f) / step) * step;
        top = bottom + std::ceil(12.0f / step) * step;
    }
    GraphZoom::Axis &y = zoom_->y();
    zoom_->setHomeY(std::min(y.homeLo, static_cast<double>(bottom)), std::max(y.homeHi, static_cast<double>(top)));
    zoom_->showY(bottom, top);
}

}  // namespace ap::app
