// SPDX-License-Identifier: GPL-3.0-only
#include "app/GraphZoom.h"

#include "app/GraphIcons.h"
#include "app/Theme.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QToolButton>
#include <QWheelEvent>
#include <QWidget>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace {
constexpr double kStep = 0.8;     // one wheel notch / one button press: 80 % of the span
constexpr double kMinBandPx = 6;  // a smaller rectangle is a click

double toT(const GraphZoom::Axis &a, double v)
{
    return a.log ? std::log10(std::max(v, 1e-12)) : v;
}
double fromT(const GraphZoom::Axis &a, double t)
{
    return a.log ? std::pow(10.0, t) : t;
}
double minSpanT(const GraphZoom::Axis &a)
{
    return a.log ? std::log10(std::max(a.minSpan, 1.0001)) : a.minSpan;
}
}  // namespace

GraphZoom::GraphZoom(QWidget *graph) : QObject(graph), graph_(graph)
{
    buttons_ = new QWidget(graph);
    auto *h = new QHBoxLayout(buttons_);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(4);
    auto make = [&](auto slot) {
        auto *b = new QToolButton(buttons_);
        theme::iconButton(b);
        h->addWidget(b);
        connect(b, &QToolButton::clicked, this, slot);
        return b;
    };
    xOut_ = make([this] { zoomAxis(x_, 1.0 / kStep, 0.5); emitChanged(true); });
    xIn_ = make([this] { zoomAxis(x_, kStep, 0.5); emitChanged(true); });
    yOut_ = make([this] { zoomAxis(y_, 1.0 / kStep, 0.5); emitChanged(false); });
    yIn_ = make([this] { zoomAxis(y_, kStep, 0.5); emitChanged(false); });
    home_ = make([this] { reset(); });
    buttons_->hide();
    retranslate();
    graph->installEventFilter(this);
}

void GraphZoom::retranslate()
{
    xOut_->setIcon(graphIcon(GraphIcon::ZoomOutX));
    xIn_->setIcon(graphIcon(GraphIcon::ZoomInX));
    yOut_->setIcon(graphIcon(GraphIcon::ZoomOutY));
    yIn_->setIcon(graphIcon(GraphIcon::ZoomInY));
    home_->setIcon(graphIcon(GraphIcon::Whole));
    if (fit_) {
        fit_->setIcon(graphIcon(GraphIcon::FitY));
        fit_->setToolTip(tr("Vertical: fit to the lines shown now"));
    }
    xOut_->setToolTip(tr("Horizontal: zoom out"));
    xIn_->setToolTip(tr("Horizontal: zoom in"));
    yOut_->setToolTip(tr("Vertical: zoom out"));
    yIn_->setToolTip(tr("Vertical: zoom in"));
    home_->setToolTip(tr("Show the whole range again (or double-click the graph)"));
    buttons_->adjustSize();
}

void GraphZoom::setEnabledAxes(bool horizontal, bool vertical)
{
    xOn_ = horizontal;
    yOn_ = vertical;
    xOut_->setVisible(horizontal);
    xIn_->setVisible(horizontal);
    yOut_->setVisible(vertical);
    yIn_->setVisible(vertical);
    buttons_->adjustSize();
}

void GraphZoom::setHomeX(double lo, double hi)
{
    const bool was = x_.zoomed();
    x_.homeLo = lo;
    x_.homeHi = hi;
    if (!was) {
        x_.lo = lo;
        x_.hi = hi;
    }
    clampAxis(x_);
}

void GraphZoom::setHomeY(double lo, double hi)
{
    const bool was = y_.zoomed();
    y_.homeLo = lo;
    y_.homeHi = hi;
    if (!was) {
        y_.lo = lo;
        y_.hi = hi;
    }
    clampAxis(y_);
}

void GraphZoom::showX(double lo, double hi)
{
    x_.lo = lo;
    x_.hi = hi;
    clampAxis(x_);
    emit changed();
}

void GraphZoom::showY(double lo, double hi)
{
    y_.lo = lo;
    y_.hi = hi;
    clampAxis(y_);
    emit changed();
}

void GraphZoom::setFitHandler(std::function<void()> fit)
{
    fitHandler_ = std::move(fit);
    if (!fit_) {
        fit_ = new QToolButton(buttons_);
        theme::iconButton(fit_);
        // Before "whole range" (the last button).
        static_cast<QHBoxLayout *>(buttons_->layout())->insertWidget(buttons_->layout()->indexOf(home_), fit_);
        connect(fit_, &QToolButton::clicked, this, [this] {
            if (fitHandler_)
                fitHandler_();
        });
        retranslate();
    }
}

void GraphZoom::reset()
{
    const bool xMoved = x_.zoomed();
    x_.lo = x_.homeLo;
    x_.hi = x_.homeHi;
    y_.lo = y_.homeLo;
    y_.hi = y_.homeHi;
    emitChanged(xMoved);
}

void GraphZoom::emitChanged(bool xMoved)
{
    emit changed();
    if (xMoved)
        emit xChanged(x_.lo, x_.hi);
}

void GraphZoom::clampAxis(Axis &a) const
{
    const double h0 = toT(a, a.homeLo), h1 = toT(a, a.homeHi);
    double t0 = toT(a, a.lo), t1 = toT(a, a.hi);
    if (!(t1 > t0) || t1 - t0 >= h1 - h0) {
        a.lo = a.homeLo;
        a.hi = a.homeHi;
        return;
    }
    const double minSpan = std::min(minSpanT(a), h1 - h0);
    if (t1 - t0 < minSpan) {
        const double c = (t0 + t1) / 2;
        t0 = c - minSpan / 2;
        t1 = c + minSpan / 2;
    }
    if (t0 < h0) {
        t1 += h0 - t0;
        t0 = h0;
    }
    if (t1 > h1) {
        t0 -= t1 - h1;
        t1 = h1;
    }
    a.lo = t0 <= h0 ? a.homeLo : fromT(a, t0);
    a.hi = t1 >= h1 ? a.homeHi : fromT(a, t1);
}

void GraphZoom::zoomAxis(Axis &a, double factor, double at)
{
    const double t0 = toT(a, a.lo), t1 = toT(a, a.hi);
    const double c = t0 + at * (t1 - t0);
    const double span = (t1 - t0) * factor;
    a.lo = fromT(a, c - at * span);
    a.hi = fromT(a, c - at * span + span);
    clampAxis(a);
}

void GraphZoom::moveAxis(Axis &a, double by)
{
    const double t0 = toT(a, a.lo), t1 = toT(a, a.hi);
    const double d = by * (t1 - t0);
    const double h0 = toT(a, a.homeLo), h1 = toT(a, a.homeHi);
    const double shift = std::clamp(d, h0 - t0, h1 - t1);
    a.lo = fromT(a, t0 + shift);
    a.hi = fromT(a, t1 + shift);
    clampAxis(a);
}

bool GraphZoom::wheel(QWheelEvent *event, const QRectF &plot)
{
    const QPointF pos = event->position();
    const QPoint d = event->angleDelta();
    const int delta = d.y() != 0 ? d.y() : d.x();  // Shift turns the wheel sideways on some systems
    if (delta == 0)
        return false;
    const double factor = std::pow(kStep, delta / 120.0);
    const bool overYNumbers = pos.x() < plot.left() && pos.y() >= plot.top() && pos.y() <= plot.bottom();
    const bool overXNumbers = pos.y() > plot.bottom() && pos.x() >= plot.left() && pos.x() <= plot.right();
    const bool vertical = overYNumbers || (!overXNumbers && (event->modifiers() & Qt::ShiftModifier));
    if (!overYNumbers && !overXNumbers && !plot.contains(pos))
        return false;
    if (vertical) {
        if (!yOn_)
            return false;
        zoomAxis(y_, factor, std::clamp((plot.bottom() - pos.y()) / plot.height(), 0.0, 1.0));
        emitChanged(false);
    } else {
        if (!xOn_)
            return false;
        zoomAxis(x_, factor, std::clamp((pos.x() - plot.left()) / plot.width(), 0.0, 1.0));
        emitChanged(true);
    }
    event->accept();
    return true;
}

bool GraphZoom::press(QMouseEvent *event, const QRectF &plot)
{
    if (!plot.contains(event->position()))
        return false;
    if (event->button() == Qt::LeftButton)
        mode_ = Mode::Band;
    else if (event->button() == Qt::RightButton || event->button() == Qt::MiddleButton)
        mode_ = Mode::Move;
    else
        return false;
    start_ = last_ = event->position();
    band_ = QRectF();
    return true;
}

bool GraphZoom::move(QMouseEvent *event, const QRectF &plot)
{
    if (mode_ == Mode::None)
        return false;
    const QPointF pos = event->position();
    if (mode_ == Mode::Band) {
        band_ = QRectF(start_, pos).normalized().intersected(plot);
        emit changed();
    } else {
        const double dx = (pos.x() - last_.x()) / plot.width();
        const double dy = (pos.y() - last_.y()) / plot.height();
        if (xOn_)
            moveAxis(x_, -dx);
        if (yOn_)
            moveAxis(y_, dy);
        emitChanged(xOn_ && dx != 0.0);
    }
    last_ = pos;
    return true;
}

bool GraphZoom::release(QMouseEvent *event, const QRectF &plot)
{
    if (mode_ == Mode::None)
        return false;
    const Mode was = mode_;
    mode_ = Mode::None;
    if (was == Mode::Band) {
        const QRectF b = QRectF(start_, event->position()).normalized().intersected(plot);
        band_ = QRectF();
        bool xMoved = false;
        if (xOn_ && b.width() >= kMinBandPx) {
            const double t0 = toT(x_, x_.lo), t1 = toT(x_, x_.hi);
            const double a = t0 + (b.left() - plot.left()) / plot.width() * (t1 - t0);
            const double c = t0 + (b.right() - plot.left()) / plot.width() * (t1 - t0);
            x_.lo = fromT(x_, a);
            x_.hi = fromT(x_, c);
            clampAxis(x_);
            xMoved = true;
        }
        if (yOn_ && b.height() >= kMinBandPx) {
            const double t0 = toT(y_, y_.lo), t1 = toT(y_, y_.hi);
            const double a = t0 + (plot.bottom() - b.bottom()) / plot.height() * (t1 - t0);
            const double c = t0 + (plot.bottom() - b.top()) / plot.height() * (t1 - t0);
            y_.lo = fromT(y_, a);
            y_.hi = fromT(y_, c);
            clampAxis(y_);
        }
        emitChanged(xMoved);
    }
    return true;
}

bool GraphZoom::doubleClick(QMouseEvent *event, const QRectF &plot)
{
    if (event->button() != Qt::LeftButton || !plot.contains(event->position()))
        return false;
    mode_ = Mode::None;
    band_ = QRectF();
    reset();
    return true;
}

QWidget *GraphZoom::buttons()
{
    docked_ = true;
    buttons_->setVisible(xOn_ || yOn_);
    return buttons_;
}

void GraphZoom::placeButtons(const QRectF &plot)
{
    if (docked_)
        return;
    buttons_->adjustSize();
    buttons_->move(static_cast<int>(plot.right()) - buttons_->width() - 6,
                   static_cast<int>(plot.bottom()) - buttons_->height() - 6);
    buttons_->raise();
}

void GraphZoom::setButtonsVisible(bool on)
{
    if (docked_)
        return;
    buttons_->setVisible(on && (xOn_ || yOn_));
}

bool GraphZoom::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == graph_) {
        switch (event->type()) {
        case QEvent::Enter:
            setButtonsVisible(true);
            break;
        case QEvent::Leave:
            if (!buttons_->underMouse())
                setButtonsVisible(false);
            break;
        case QEvent::LanguageChange:
            retranslate();
            break;
        default:
            break;
        }
    }
    return QObject::eventFilter(watched, event);
}

}  // namespace ap::app
