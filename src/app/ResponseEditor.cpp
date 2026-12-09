// SPDX-License-Identifier: GPL-3.0-only
#include "app/ResponseEditor.h"

#include "app/Theme.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace {
constexpr double kLowHz = 20.0;
constexpr double kHighHz = 20000.0;

QString hzLabel(double f)
{
    if (f >= 1000.0)
        return QString::number(f / 1000.0, 'g', 3) + QStringLiteral("k");
    return QString::number(f, 'g', 3);
}
}  // namespace

ResponseEditor::ResponseEditor(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setResolution(6);
}

void ResponseEditor::setMode(Mode mode)
{
    mode_ = mode;
    update();
}

void ResponseEditor::setResolution(int bandsPerOctave)
{
    const auto old = points();
    perOctave_ = std::clamp(bandsPerOctave, 1, 48);
    hz_.clear();
    // Band centres on the base-2 series through 1 kHz, from 20 Hz to 20 kHz.
    const int lo = static_cast<int>(std::floor(std::log2(kLowHz / 1000.0) * perOctave_));
    const int hi = static_cast<int>(std::ceil(std::log2(kHighHz / 1000.0) * perOctave_));
    for (int k = lo; k <= hi; ++k) {
        const double f = 1000.0 * std::pow(2.0, static_cast<double>(k) / perOctave_);
        if (f >= kLowHz * 0.97 && f <= kHighHz * 1.03)
            hz_.push_back(f);
    }
    const dsp::MicCorrection c(old);
    db_.assign(hz_.size(), 0.0);
    for (std::size_t i = 0; i < hz_.size(); ++i)
        db_[i] = c.db(hz_[i]);
    update();
}

void ResponseEditor::setDbRange(double plusMinus)
{
    range_ = std::max(3.0, plusMinus);
    update();
}

void ResponseEditor::setPoints(const std::vector<dsp::CorrectionPoint> &points)
{
    const dsp::MicCorrection c(points);
    for (std::size_t i = 0; i < hz_.size(); ++i)
        db_[i] = c.db(hz_[i]);
    update();
    emit changed();
}

std::vector<dsp::CorrectionPoint> ResponseEditor::points() const
{
    std::vector<dsp::CorrectionPoint> out;
    for (std::size_t i = 0; i < hz_.size(); ++i)
        out.push_back({hz_[i], std::round(db_[i] * 100.0) / 100.0, NAN});
    return out;
}

void ResponseEditor::flatten()
{
    std::fill(db_.begin(), db_.end(), 0.0);
    update();
    emit changed();
}

void ResponseEditor::normalizeAt1k()
{
    const double at1k = dsp::MicCorrection(points()).db(1000.0);
    for (double &v : db_)
        v -= at1k;
    update();
    emit changed();
}

void ResponseEditor::setImage(const QImage &image, const QImage &original)
{
    const bool first = image_.isNull() || image_.size() != image.size();
    image_ = image;
    original_ = original;
    if (first) {
        zoom_ = 1.0;
        pan_ = QPointF();
    }
    if (first && !image_.isNull()) {
        // Start the markers near the corners of the picture.
        markerA_ = QPointF(image_.width() * 0.15, image_.height() * 0.8);
        markerB_ = QPointF(image_.width() * 0.85, image_.height() * 0.2);
        emit markersChanged();
    }
    update();
}

void ResponseEditor::setImageOpacity(double opacity)
{
    opacity_ = std::clamp(opacity, 0.0, 1.0);
    update();
}

void ResponseEditor::setMarkers(QPointF a, QPointF b)
{
    markerA_ = a;
    markerB_ = b;
    update();
}

void ResponseEditor::setMarkerValues(double hzA, double dbA, double hzB, double dbB)
{
    hzA_ = hzA;
    dbA_ = dbA;
    hzB_ = hzB;
    dbB_ = dbB;
    update();
}

bool ResponseEditor::alignmentValid() const
{
    return !image_.isNull() && hzA_ > 0 && hzB_ > 0 && std::abs(std::log10(hzB_ / hzA_)) > 0.1 &&
           std::abs(dbB_ - dbA_) > 0.5 && std::abs(markerB_.x() - markerA_.x()) > 4 &&
           std::abs(markerB_.y() - markerA_.y()) > 4;
}

QRectF ResponseEditor::plotRect() const
{
    const double lineH = fontMetrics().height();
    return QRectF(QPointF(52, 12), QPointF(width() - 16, height() - lineH - 14));
}

double ResponseEditor::xOf(double hz) const
{
    const QRectF r = plotRect();
    return r.left() + std::log(hz / kLowHz) / std::log(kHighHz / kLowHz) * r.width();
}

double ResponseEditor::hzOf(double x) const
{
    const QRectF r = plotRect();
    return kLowHz * std::pow(kHighHz / kLowHz, (x - r.left()) / r.width());
}

double ResponseEditor::yOf(double db) const
{
    const QRectF r = plotRect();
    return r.top() + (range_ - db) / (2.0 * range_) * r.height();
}

double ResponseEditor::dbOf(double y) const
{
    const QRectF r = plotRect();
    return range_ - (y - r.top()) / r.height() * 2.0 * range_;
}

QTransform ResponseEditor::imageToWidget() const
{
    // Picture pixel -> (log10 Hz, dB): a scale and an offset on each axis,
    // fixed by the two markers. Then (log10 Hz, dB) -> widget.
    const double uA = std::log10(hzA_), uB = std::log10(hzB_);
    const double su = (uB - uA) / (markerB_.x() - markerA_.x());
    const double sv = (dbB_ - dbA_) / (markerB_.y() - markerA_.y());
    const QTransform toAxis(su, 0, 0, sv, uA - markerA_.x() * su, dbA_ - markerA_.y() * sv);
    const QRectF r = plotRect();
    const double u0 = std::log10(kLowHz), u1 = std::log10(kHighHz);
    const double kx = r.width() / (u1 - u0);
    const double ky = -r.height() / (2.0 * range_);
    const QTransform toWidget(kx, 0, 0, ky, r.left() - u0 * kx, r.top() + range_ * r.height() / (2.0 * range_));
    return toAxis * toWidget;
}

QTransform ResponseEditor::alignImageToWidget() const
{
    if (image_.isNull())
        return {};
    const QRectF area = QRectF(rect()).adjusted(8, 8, -8, -8);
    const double s = std::min(area.width() / image_.width(), area.height() / image_.height()) * zoom_;
    const double ox = area.left() + (area.width() - image_.width() * s) / 2.0 + pan_.x();
    const double oy = area.top() + (area.height() - image_.height() * s) / 2.0 + pan_.y();
    return QTransform(s, 0, 0, s, ox, oy);
}

void ResponseEditor::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), theme::color::plot);
    if (mode_ == Mode::Align)
        paintAlign(p);
    else
        paintTrace(p);
}

void ResponseEditor::paintAlign(QPainter &p)
{
    if (image_.isNull()) {
        p.setPen(theme::color::text);
        p.drawText(rect(), Qt::AlignCenter, tr("Open a picture of the response graph first."));
        return;
    }
    const QTransform t = alignImageToWidget();
    p.save();
    p.setTransform(t);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawImage(QPointF(0, 0), image_);
    p.restore();
    auto marker = [&](QPointF imgPos, const QString &label, const QColor &color) {
        const QPointF w = t.map(imgPos);
        p.setPen(QPen(color, 1.5));
        p.drawLine(QPointF(w.x(), 0), QPointF(w.x(), height()));
        p.drawLine(QPointF(0, w.y()), QPointF(width(), w.y()));
        p.setBrush(color);
        p.drawEllipse(w, 6, 6);
        QFont f = font();
        f.setBold(true);
        p.setFont(f);
        const QRectF box(w + QPointF(10, -26), QSizeF(fontMetrics().horizontalAdvance(label) + 20, 22));
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(box, 8, 8);
        p.setPen(theme::color::window);
        p.drawText(box, Qt::AlignCenter, label);
        p.setFont(font());
    };
    marker(markerA_, QStringLiteral("A  %1 Hz, %2 dB").arg(hzLabel(hzA_)).arg(dbA_), theme::color::stop);
    marker(markerB_, QStringLiteral("B  %1 Hz, %2 dB").arg(hzLabel(hzB_)).arg(dbB_), theme::color::accent);

    // Magnifier while a marker is moved: 4x around the marker.
    if (dragMarker_ != 0) {
        const QPointF m = dragMarker_ == 1 ? markerA_ : markerB_;
        const QPointF w = t.map(m);
        const double radius = 70.0, mag = 4.0 * t.m11();
        QPointF centre = w + QPointF(radius + 30, radius + 30);
        if (centre.x() + radius > width())
            centre.setX(w.x() - radius - 30);
        if (centre.y() + radius > height())
            centre.setY(w.y() - radius - 30);
        p.save();
        QPainterPath circle;
        circle.addEllipse(centre, radius, radius);
        p.setClipPath(circle);
        p.fillRect(QRectF(centre.x() - radius, centre.y() - radius, 2 * radius, 2 * radius), Qt::white);
        p.setTransform(QTransform(mag, 0, 0, mag, centre.x() - m.x() * mag, centre.y() - m.y() * mag));
        p.drawImage(QPointF(0, 0), image_);
        p.resetTransform();
        p.setPen(QPen(dragMarker_ == 1 ? theme::color::stop : theme::color::accent, 1));
        p.drawLine(QPointF(centre.x() - radius, centre.y()), QPointF(centre.x() + radius, centre.y()));
        p.drawLine(QPointF(centre.x(), centre.y() - radius), QPointF(centre.x(), centre.y() + radius));
        p.restore();
        p.setPen(QPen(theme::color::border, 2));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(centre, radius, radius);
    }
}

void ResponseEditor::wheelEvent(QWheelEvent *e)
{
    if (mode_ != Mode::Align || image_.isNull())
        return;
    // Zoom around the pointer.
    const QPointF before = alignImageToWidget().inverted().map(e->position());
    zoom_ = std::clamp(zoom_ * std::pow(1.0015, e->angleDelta().y()), 1.0, 12.0);
    const QPointF after = alignImageToWidget().map(before);
    pan_ += e->position() - after;
    if (zoom_ <= 1.0001)
        pan_ = QPointF();
    update();
}

int ResponseEditor::autoTrace()
{
    if (original_.isNull() || !alignmentValid() || hz_.empty())
        return 0;
    const QImage img = original_.convertToFormat(QImage::Format_RGB32);
    const int W = img.width(), H = img.height();
    // "Ink" of a pixel: dark or strongly coloured.
    auto ink = [&](int x, int y) {
        const QRgb c = reinterpret_cast<const QRgb *>(img.constScanLine(y))[x];
        const int r = qRed(c), g = qGreen(c), b = qBlue(c);
        const int lum = (r * 299 + g * 587 + b * 114) / 1000;
        const int sat = std::max({r, g, b}) - std::min({r, g, b});
        return std::max(255 - lum, sat);
    };
    // Picture pixel <-> (Hz, dB) from the markers.
    const double uA = std::log10(hzA_), uB = std::log10(hzB_);
    auto xOfHz = [&](double f) { return markerA_.x() + (std::log10(f) - uA) / (uB - uA) * (markerB_.x() - markerA_.x()); };
    auto yOfDb = [&](double d) { return markerA_.y() + (d - dbA_) / (dbB_ - dbA_) * (markerB_.y() - markerA_.y()); };
    auto dbOfY = [&](double y) { return dbA_ + (y - markerA_.y()) / (markerB_.y() - markerA_.y()) * (dbB_ - dbA_); };
    const int yTop = std::clamp(static_cast<int>(std::min(yOfDb(range_), yOfDb(-range_))), 0, H - 1);
    const int yBottom = std::clamp(static_cast<int>(std::max(yOfDb(range_), yOfDb(-range_))), 0, H - 1);
    const int xLeft = std::clamp(static_cast<int>(std::min(xOfHz(kLowHz), xOfHz(kHighHz))), 0, W - 1);
    const int xRight = std::clamp(static_cast<int>(std::max(xOfHz(kLowHz), xOfHz(kHighHz))), 0, W - 1);
    if (yBottom - yTop < 10 || xRight - xLeft < 10)
        return 0;
    constexpr int kInk = 110;
    // Horizontal grid lines: rows that are inked across most of the graph.
    std::vector<char> gridRow(static_cast<std::size_t>(H), 0);
    for (int y = yTop; y <= yBottom; ++y) {
        int n = 0;
        for (int x = xLeft; x <= xRight; ++x)
            n += ink(x, y) > kInk;
        gridRow[y] = n > (xRight - xLeft) * 6 / 10;
    }
    // Vertical grid lines: columns inked over most of the height.
    auto gridColumn = [&](int x) {
        int n = 0;
        for (int y = yTop; y <= yBottom; ++y)
            n += ink(x, y) > kInk;
        return n > (yBottom - yTop) * 6 / 10;
    };

    std::vector<double> found(hz_.size(), NAN);
    double previousY = NAN;
    for (std::size_t i = 0; i < hz_.size(); ++i) {
        const int xc = static_cast<int>(std::lround(xOfHz(hz_[i])));
        if (xc < 0 || xc >= W)
            continue;
        // Look at a few columns around the band, skipping vertical grid lines.
        std::vector<int> columns;
        for (int dx = -3; dx <= 3; ++dx) {
            const int x = xc + dx;
            if (x >= 0 && x < W && !gridColumn(x))
                columns.push_back(x);
        }
        if (columns.empty())
            continue;
        // Runs of inked rows (not grid rows); the line is the thickest run,
        // or the one nearest the previous band when several are alike.
        struct Run { int a, b; double weight; };
        std::vector<Run> runs;
        int start = -1;
        double weight = 0.0;
        for (int y = yTop; y <= yBottom + 1; ++y) {
            double v = 0.0;
            if (y <= yBottom && !gridRow[y])
                for (int x : columns)
                    v += ink(x, y) > kInk ? 1.0 : 0.0;
            const bool on = v >= std::max<double>(1.0, columns.size() * 0.5);
            if (on && start < 0) {
                start = y;
                weight = 0.0;
            }
            if (on)
                weight += v;
            if (!on && start >= 0) {
                runs.push_back({start, y - 1, weight});
                start = -1;
            }
        }
        if (runs.empty())
            continue;
        const Run *best = nullptr;
        double bestScore = -1e9;
        for (const Run &r : runs) {
            const double centre = (r.a + r.b) / 2.0;
            double score = r.weight;
            if (std::isfinite(previousY))
                score -= std::abs(centre - previousY) * 0.5;
            if (score > bestScore) {
                bestScore = score;
                best = &r;
            }
        }
        const double y = (best->a + best->b) / 2.0;
        previousY = y;
        found[i] = std::clamp(dbOfY(y), -range_, range_);
    }
    // Bands without a line keep the nearest found value.
    int count = 0;
    for (double v : found)
        count += std::isfinite(v);
    if (count == 0)
        return 0;
    for (std::size_t i = 0; i < hz_.size(); ++i) {
        if (std::isfinite(found[i])) {
            db_[i] = std::round(found[i] * 10.0) / 10.0;
            continue;
        }
        double nearest = 0.0;
        for (std::size_t d = 1; d < hz_.size(); ++d) {
            if (i >= d && std::isfinite(found[i - d])) {
                nearest = found[i - d];
                break;
            }
            if (i + d < hz_.size() && std::isfinite(found[i + d])) {
                nearest = found[i + d];
                break;
            }
        }
        db_[i] = std::round(nearest * 10.0) / 10.0;
    }
    update();
    emit changed();
    return count;
}

void ResponseEditor::paintTrace(QPainter &p)
{
    const QRectF r = plotRect();
    p.save();
    QPainterPath clip;
    clip.addRoundedRect(r, 10, 10);
    p.setClipPath(clip);
    p.fillRect(r, theme::color::field);
    if (!image_.isNull() && alignmentValid()) {
        p.save();
        p.setOpacity(opacity_);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.setTransform(imageToWidget(), true);
        p.drawImage(QPointF(0, 0), image_);
        p.restore();
    }
    // Grid.
    const QColor grid(255, 255, 255, 40);
    const QColor gridStrong(255, 255, 255, 80);
    for (double decade : {10.0, 100.0, 1000.0, 10000.0})
        for (int m = 1; m < 10; ++m) {
            const double f = decade * m;
            if (f < kLowHz || f > kHighHz)
                continue;
            p.setPen(QPen(m == 1 ? gridStrong : grid, 1));
            p.drawLine(QPointF(xOf(f), r.top()), QPointF(xOf(f), r.bottom()));
        }
    const double step = range_ <= 10 ? 2.0 : (range_ <= 20 ? 5.0 : 10.0);
    for (double v = -range_; v <= range_ + 1e-9; v += step) {
        p.setPen(QPen(std::abs(v) < 1e-9 ? gridStrong : grid, std::abs(v) < 1e-9 ? 1.5 : 1));
        p.drawLine(QPointF(r.left(), yOf(v)), QPointF(r.right(), yOf(v)));
    }
    // Equalizer tracks.
    p.setPen(QPen(QColor(255, 255, 255, 22), 3, Qt::SolidLine, Qt::RoundCap));
    for (double f : hz_)
        p.drawLine(QPointF(xOf(f), r.top() + 6), QPointF(xOf(f), r.bottom() - 6));
    // Curve and handles.
    QPainterPath path;
    for (std::size_t i = 0; i < hz_.size(); ++i) {
        const QPointF pt(xOf(hz_[i]), yOf(db_[i]));
        if (i == 0)
            path.moveTo(pt);
        else
            path.lineTo(pt);
    }
    p.setPen(QPen(theme::color::accent, 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    const double radius = perOctave_ <= 6 ? 5.0 : (perOctave_ <= 12 ? 3.5 : 2.5);
    p.setPen(QPen(theme::color::window, 1.5));
    p.setBrush(theme::color::accent);
    for (std::size_t i = 0; i < hz_.size(); ++i)
        p.drawEllipse(QPointF(xOf(hz_[i]), yOf(db_[i])), radius, radius);
    p.restore();

    // Labels.
    p.setPen(theme::color::text);
    for (double f : {20.0, 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0, 20000.0})
        p.drawText(QRectF(xOf(f) - 30, r.bottom() + 4, 60, fontMetrics().height()), Qt::AlignHCenter | Qt::AlignTop,
                   hzLabel(f));
    for (double v = -range_; v <= range_ + 1e-9; v += step)
        p.drawText(QRectF(0, yOf(v) - 10, r.left() - 8, 20), Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(v, 'g', 3));
    if (hz_.empty())
        return;
    // Value under the pointer.
    const QPointF m = mapFromGlobal(QCursor::pos());
    if (r.contains(m) && underMouse()) {
        const QString text = QStringLiteral("%1 Hz   %2 dB").arg(hzLabel(hzOf(m.x()))).arg(dbOf(m.y()), 0, 'f', 1);
        const QRectF box(r.right() - 170, r.top() + 8, 160, fontMetrics().height() + 8);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 150));
        p.drawRoundedRect(box, 8, 8);
        p.setPen(theme::color::text);
        p.drawText(box, Qt::AlignCenter, text);
    }
}

void ResponseEditor::setFromStroke(QPointF from, QPointF to)
{
    const double x0 = std::min(from.x(), to.x()), x1 = std::max(from.x(), to.x());
    const double half = (hz_.size() > 1 ? (xOf(hz_[1]) - xOf(hz_[0])) / 2.0 : 4.0);
    bool any = false;
    for (std::size_t i = 0; i < hz_.size(); ++i) {
        const double x = xOf(hz_[i]);
        if (x < x0 - half || x > x1 + half)
            continue;
        double y = to.y();
        if (x1 - x0 > 1.0) {
            const double t = std::clamp((x - from.x()) / (to.x() - from.x()), 0.0, 1.0);
            y = from.y() + t * (to.y() - from.y());
        }
        db_[i] = std::clamp(std::round(dbOf(y) * 10.0) / 10.0, -range_, range_);
        any = true;
    }
    if (any) {
        update();
        emit changed();
    }
}

void ResponseEditor::mousePressEvent(QMouseEvent *e)
{
    if (mode_ == Mode::Align && (e->button() == Qt::RightButton || e->button() == Qt::MiddleButton)) {
        panning_ = true;
        panStart_ = e->position() - pan_;
        return;
    }
    if (e->button() != Qt::LeftButton)
        return;
    if (mode_ == Mode::Align) {
        if (image_.isNull())
            return;
        const QTransform t = alignImageToWidget();
        const double da = QLineF(t.map(markerA_), e->position()).length();
        const double db = QLineF(t.map(markerB_), e->position()).length();
        dragMarker_ = da <= db ? 1 : 2;  // the nearer marker jumps to the click
        mouseMoveEvent(e);
        return;
    }
    stroking_ = true;
    lastPos_ = e->position();
    setFromStroke(lastPos_, lastPos_);
}

void ResponseEditor::mouseMoveEvent(QMouseEvent *e)
{
    if (mode_ == Mode::Align) {
        if (panning_) {
            pan_ = e->position() - panStart_;
            update();
            return;
        }
        if (dragMarker_ == 0 || !(e->buttons() & Qt::LeftButton))
            return;
        const QPointF img = alignImageToWidget().inverted().map(e->position());
        const QPointF clamped(std::clamp(img.x(), 0.0, double(image_.width())),
                              std::clamp(img.y(), 0.0, double(image_.height())));
        (dragMarker_ == 1 ? markerA_ : markerB_) = clamped;
        update();
        emit markersChanged();
        return;
    }
    if (stroking_ && (e->buttons() & Qt::LeftButton)) {
        setFromStroke(lastPos_, e->position());
        lastPos_ = e->position();
    }
    update();  // value readout
}

void ResponseEditor::mouseReleaseEvent(QMouseEvent *)
{
    stroking_ = false;
    dragMarker_ = 0;
    panning_ = false;
    update();
}

}  // namespace ap::app
