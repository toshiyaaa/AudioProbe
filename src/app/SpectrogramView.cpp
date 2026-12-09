// SPDX-License-Identifier: GPL-3.0-only
#include "app/SpectrogramView.h"

#include "app/GraphZoom.h"
#include "app/Theme.h"

#include "app/SpectrumView.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace ap::app {
namespace {
// Graph background -> indigo -> teal -> lavender -> pink -> near white.
QVector<QRgb> makeLut()
{
    struct Stop {
        double t;
        int r, g, b;
    };
    const Stop stops[] = {{0.00, 22, 25, 33},    {0.30, 42, 48, 130},   {0.55, 40, 170, 190},
                          {0.75, 167, 139, 250}, {0.90, 255, 126, 182}, {1.00, 255, 238, 244}};
    QVector<QRgb> lut(256);
    for (int i = 0; i < 256; ++i) {
        const double t = i / 255.0;
        int s = 0;
        while (s < 4 && t > stops[s + 1].t)
            ++s;
        const Stop &a = stops[s], &b = stops[s + 1];
        const double u = (t - a.t) / (b.t - a.t);
        lut[i] = qRgb(int(a.r + u * (b.r - a.r)), int(a.g + u * (b.g - a.g)), int(a.b + u * (b.b - a.b)));
    }
    return lut;
}
}  // namespace

SpectrogramView::SpectrogramView(QWidget *parent) : QWidget(parent), lut_(makeLut())
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    zoom_ = new GraphZoom(this);
    zoom_->x().log = true;
    zoom_->x().minSpan = 1.5;
    zoom_->setHomeX(lowHz_, highHz_);
    zoom_->y().minSpan = 0.05;  // 5 % of the history
    zoom_->setHomeY(0.0, 1.0);  // age: 0 = now (bottom), 1 = the oldest line (top)
    connect(zoom_, &GraphZoom::changed, this, qOverload<>(&QWidget::update));
}

void SpectrogramView::setTitle(const QString &title)
{
    title_ = title;
    placeCorner();
    update();
}

void SpectrogramView::setCornerWidget(QWidget *corner)
{
    corner_ = corner;
    corner_->setParent(this);
    corner_->show();
    placeCorner();
}

namespace {
// Columns of the stored picture: more than the screen, so zooming into the
// frequencies still shows detail.
constexpr int kCols = 1024;
}  // namespace

void SpectrogramView::wheelEvent(QWheelEvent *event)
{
    if (!zoom_->wheel(event, plotRect()))
        QWidget::wheelEvent(event);
}

void SpectrogramView::mousePressEvent(QMouseEvent *event)
{
    if (!zoom_->press(event, plotRect()))
        QWidget::mousePressEvent(event);
}

void SpectrogramView::mouseMoveEvent(QMouseEvent *event)
{
    if (!zoom_->move(event, plotRect()))
        QWidget::mouseMoveEvent(event);
}

void SpectrogramView::mouseReleaseEvent(QMouseEvent *event)
{
    if (!zoom_->release(event, plotRect()))
        QWidget::mouseReleaseEvent(event);
}

void SpectrogramView::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (!zoom_->doubleClick(event, plotRect()))
        QWidget::mouseDoubleClickEvent(event);
}

void SpectrogramView::placeCorner()
{
    if (!corner_)
        return;
    QFont bf = font();
    bf.setBold(true);
    corner_->move(4 + QFontMetrics(bf).horizontalAdvance(title_) + 8, (titleRowHeight() - corner_->height()) / 2);
}

int SpectrogramView::titleRowHeight() const
{
    return std::max(fontMetrics().height() + 4, corner_ ? corner_->sizeHint().height() + 4 : 0);
}

QRect SpectrogramView::plotRect() const
{
    // The same left and right edges as the spectrum, so the frequencies line up.
    const int top = std::max({fontMetrics().height() + 10, titleRowHeight() + 4, legendBottom() + 4});
    return QRect(QPoint(48, top), QPoint(width() - 13, height() - fontMetrics().height() - 9));
}

QRect SpectrogramView::legendBar() const
{
    const int w = std::clamp(width() / 4, 120, 320);
    return QRect(width() - 13 - w, 4, w, 8);
}

int SpectrogramView::legendBottom() const
{
    QFont small = font();
    small.setPointSizeF(font().pointSizeF() * 0.85);
    return legendBar().bottom() + 2 + QFontMetrics(small).height();
}

void SpectrogramView::setUnit(const QString &unit)
{
    if (unit != unit_) {
        unit_ = unit;
        update();
    }
}

void SpectrogramView::drawLegend(QPainter &p) const
{
    const QRect bar = legendBar();
    QLinearGradient g(bar.topLeft(), bar.topRight());
    for (int i = 0; i <= 16; ++i)
        g.setColorAt(i / 16.0, QColor(lut_[std::min(255, i * 16)]));
    p.save();
    p.setPen(QPen(QColor(255, 255, 255, 60), 1));
    p.setBrush(g);
    p.drawRect(bar.adjusted(0, 0, -1, -1));
    // Levels under the bar: every 20 dB (10 dB for a short range).
    QFont small = font();
    small.setPointSizeF(font().pointSizeF() * 0.85);
    p.setFont(small);
    const QFontMetrics fm(small);
    p.setPen(theme::color::muted);
    const float span = topDb_ - bottomDb_;
    const float step = span <= 60.0f ? 10.0f : 20.0f;
    int lastRight = -(1 << 30);
    for (float db = std::ceil(bottomDb_ / step) * step; db <= topDb_ + 0.01f; db += step) {
        const int x = bar.left() + static_cast<int>((db - bottomDb_) / span * bar.width());
        const QString t = QString::number(db, 'f', 0);
        const int w = fm.horizontalAdvance(t);
        const int left = std::clamp(x - w / 2, bar.left() - w / 2, bar.right() - w / 2 + 2);
        if (left < lastRight + 6)
            continue;
        lastRight = left + w;
        p.drawLine(x, bar.bottom(), x, bar.bottom() + 2);
        p.drawText(QRect(left, bar.bottom() + 2, w + 2, fm.height()), Qt::AlignLeft | Qt::AlignTop, t);
    }
    // What the colours mean, left of the bar.
    p.setFont(font());
    const QString what = tr("Colour = level (%1)").arg(unit_);
    const int tw = fontMetrics().horizontalAdvance(what);
    QFont bf = font();
    bf.setBold(true);
    const int titleEnd = 4 + QFontMetrics(bf).horizontalAdvance(title_) + (corner_ ? corner_->width() + 12 : 0) + 12;
    if (bar.left() - tw - 10 > titleEnd)
        p.drawText(QRect(bar.left() - tw - 10, 0, tw + 4, legendBottom()), Qt::AlignRight | Qt::AlignVCenter, what);
    p.restore();
}

void SpectrogramView::showFrequencies(double lowHz, double highHz)
{
    zoom_->showX(lowHz, highHz);
}

void SpectrogramView::setLevelRange(float bottomDb, float topDb)
{
    if (topDb - bottomDb >= 10.0f) {
        bottomDb_ = bottomDb;
        topDb_ = topDb;
    }
}

void SpectrogramView::setFrequencyRange(double lowHz, double highHz)
{
    if (lowHz > 0 && highHz > lowHz && (lowHz != lowHz_ || highHz != highHz_)) {
        lowHz_ = lowHz;
        highHz_ = highHz;
        zoom_->setHomeX(lowHz, highHz);
        colsBins_ = 0;
        clear();
    }
}

void SpectrogramView::clear()
{
    if (!image_.isNull())
        image_.fill(lut_[0]);
    update();
}

void SpectrogramView::resizeEvent(QResizeEvent *)
{
    const QRect r = plotRect();
    zoom_->placeButtons(r);
    // One line per pixel of height. The picture only grows: the lines kept
    // stay (the newest at the bottom), also through a picture for a report
    // taken at another size; a lower graph shows the newest lines.
    if (r.width() > 0 && r.height() > image_.height()) {
        QImage grown(kCols, r.height(), QImage::Format_RGB32);
        grown.fill(lut_[0]);
        if (!image_.isNull()) {
            QPainter p(&grown);
            p.drawImage(0, grown.height() - image_.height(), image_);
        }
        image_ = grown;
    }
}

void SpectrogramView::rebuildColumns(std::size_t bins, double binHz)
{
    const int w = image_.width();
    cols_.assign(w, {0, 0});
    for (int x = 0; x < w; ++x) {
        // Column x (0 = left) covers the frequencies between its two edges.
        auto hzAt = [&](double xx) { return lowHz_ * std::pow(highHz_ / lowHz_, xx / w); };
        const double fLo = hzAt(x), fHi = hzAt(x + 1.0);
        std::size_t k0 = static_cast<std::size_t>(std::max(0.0, std::floor(fLo / binHz + 0.5)));
        std::size_t k1 = static_cast<std::size_t>(std::max(0.0, std::floor(fHi / binHz + 0.5)));
        k0 = std::min(k0, bins - 1);
        k1 = std::min(std::max(k1, k0), bins - 1);
        cols_[x] = {k0, k1};
    }
    colsBins_ = bins;
    colsBinHz_ = binHz;
}

void SpectrogramView::addColumn(const std::vector<float> &db, double binHz)
{
    if (image_.isNull() || db.empty())
        return;
    if (colsBins_ != db.size() || colsBinHz_ != binHz)
        rebuildColumns(db.size(), binHz);
    // Everything moves up one line; the new line goes at the bottom.
    const int h = image_.height();
    const qsizetype bpl = image_.bytesPerLine();
    if (h > 1)
        std::memmove(image_.scanLine(0), image_.scanLine(1), static_cast<std::size_t>(bpl * (h - 1)));
    auto *line = reinterpret_cast<QRgb *>(image_.scanLine(h - 1));
    const float span = topDb_ - bottomDb_;
    for (int x = 0; x < image_.width(); ++x) {
        float v = -1e9f;
        for (std::size_t k = cols_[x].first; k <= cols_[x].second; ++k)
            v = std::max(v, db[k]);
        line[x] = lut_[static_cast<int>(std::clamp((v - bottomDb_) / span, 0.0f, 1.0f) * 255.0f)];
    }
    update();
}

void SpectrogramView::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const QRect r = plotRect();
    if (r.width() < 10 || r.height() < 10)
        return;
    {
        p.save();
        p.setRenderHint(QPainter::Antialiasing, true);
        QPainterPath clip;
        clip.addRoundedRect(QRectF(r).adjusted(-1, -1, 1, 1), 8, 8);
        p.setClipPath(clip);
        // The zoomed part of the stored picture: columns by log frequency, lines by age.
        const GraphZoom::Axis &x = zoom_->x(), &y = zoom_->y();
        const double logSpan = std::log(highHz_ / lowHz_);
        const double colLeft = std::log(x.lo / lowHz_) / logSpan * image_.width();
        const double colRight = std::log(x.hi / lowHz_) / logSpan * image_.width();
        const double rows = std::min(r.height(), image_.height());
        const double base = image_.height() - rows;  // the newest `rows` lines are shown
        const double rowTop = base + (1.0 - y.hi) * rows;
        const double rowBottom = base + (1.0 - y.lo) * rows;
        const QRectF source(colLeft, rowTop, colRight - colLeft, rowBottom - rowTop);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawImage(QRectF(r), image_, source);
        p.restore();
    }
    const QColor text = theme::color::muted;
    p.setPen(text);
    {
        QFont bf = font();
        bf.setBold(true);
        p.setFont(bf);
        p.setPen(theme::color::text);
        p.drawText(QRect(4, 0, width() - 8, titleRowHeight()), Qt::AlignLeft | Qt::AlignVCenter, title_);
        p.setFont(font());
        p.setPen(text);
    }
    // Frequencies under the picture, at the same places as in the spectrum.
    const double viewLo = zoom_->x().lo, viewHi = zoom_->x().hi;
    const double marks[] = {20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000};
    int lastX = -(1 << 30);
    for (double f : marks) {
        if (f < viewLo * 0.999 || f > viewHi * 1.001)
            continue;
        const double t = std::log(f / viewLo) / std::log(viewHi / viewLo);
        const int x = r.left() + static_cast<int>(t * r.width());
        const QString label = formatHz(f);
        const int w = fontMetrics().horizontalAdvance(label);
        if (x - lastX < w + 14)
            continue;  // too close to the label on the left
        lastX = x;
        p.drawLine(x, r.bottom(), x, r.bottom() + 3);
        p.drawText(QRect(x - 40, r.bottom() + 3, 80, fontMetrics().height() + 4), Qt::AlignHCenter | Qt::AlignTop, label);
    }
    drawLegend(p);
    // Time: the newest line is at the bottom.
    if (!nowText_.isEmpty())
        p.drawText(QRect(0, r.bottom() - fontMetrics().height(), r.left() - 6, fontMetrics().height()),
                   Qt::AlignRight | Qt::AlignVCenter, nowText_);
    if (!zoom_->band().isEmpty()) {
        QColor fill = theme::color::accent;
        fill.setAlpha(40);
        p.setPen(QPen(theme::color::accent, 1, Qt::DashLine));
        p.setBrush(fill);
        p.drawRect(zoom_->band());
    }
}

}  // namespace ap::app
