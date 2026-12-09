// SPDX-License-Identifier: GPL-3.0-only
#include "app/GraphIcons.h"

#include "app/Theme.h"

#include <QPainter>
#include <cmath>
#include <QPainterPath>
#include <QPixmap>

namespace ap::app {
namespace {
constexpr int kW = 22, kH = 18;  // logical size (Theme::iconButton)

void arrowLine(QPainter &p, QPointF a, QPointF b)
{
    p.drawLine(a, b);
    const QPointF d = (b - a) / std::hypot(b.x() - a.x(), b.y() - a.y());
    const QPointF n(-d.y(), d.x());
    for (QPointF end : {a, b}) {
        const QPointF dir = end == a ? -d : d;
        p.drawLine(end, end - dir * 2.6 + n * 2.2);
        p.drawLine(end, end - dir * 2.6 - n * 2.2);
    }
}

void magnifier(QPainter &p, QPointF c, double r, int sign)
{
    p.drawEllipse(c, r, r);
    const double k = r * 0.7071;
    p.drawLine(c + QPointF(k, k), c + QPointF(k + 4.2, k + 4.2));
    if (sign != 0) {
        p.drawLine(c - QPointF(r * 0.5, 0), c + QPointF(r * 0.5, 0));
        if (sign > 0)
            p.drawLine(c - QPointF(0, r * 0.5), c + QPointF(0, r * 0.5));
    }
}

QPixmap draw(GraphIcon kind, const QColor &color, double dpr)
{
    QPixmap pm(static_cast<int>(kW * dpr), static_cast<int>(kH * dpr));
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(color, 1.6);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    switch (kind) {
    case GraphIcon::ZoomInX:
    case GraphIcon::ZoomOutX:
        magnifier(p, {7.0, 7.0}, 5.0, kind == GraphIcon::ZoomInX ? 1 : -1);
        arrowLine(p, {14.0, 3.0}, {21.0, 3.0});
        break;
    case GraphIcon::ZoomInY:
    case GraphIcon::ZoomOutY:
        magnifier(p, {7.0, 7.0}, 5.0, kind == GraphIcon::ZoomInY ? 1 : -1);
        arrowLine(p, {19.0, 2.0}, {19.0, 11.0});
        break;
    case GraphIcon::Whole: {
        magnifier(p, {10.0, 8.0}, 3.6, 0);
        // Four corners around it.
        const QRectF r(2.0, 1.0, 18.0, 16.0);
        const double l = 4.0;
        p.drawPolyline(QPolygonF{{r.left(), r.top() + l}, r.topLeft(), {r.left() + l, r.top()}});
        p.drawPolyline(QPolygonF{{r.right() - l, r.top()}, r.topRight(), {r.right(), r.top() + l}});
        p.drawPolyline(QPolygonF{{r.left(), r.bottom() - l}, r.bottomLeft(), {r.left() + l, r.bottom()}});
        p.drawPolyline(QPolygonF{{r.right() - l, r.bottom()}, r.bottomRight(), {r.right(), r.bottom() - l}});
        break;
    }
    case GraphIcon::FitY: {
        // Two bars (the new top and bottom), a wavy line between them, arrows towards it.
        p.drawLine(QPointF(2.0, 1.5), QPointF(20.0, 1.5));
        p.drawLine(QPointF(2.0, 16.5), QPointF(20.0, 16.5));
        QPainterPath wave;
        wave.moveTo(3.0, 10.0);
        wave.cubicTo(6.0, 4.0, 9.0, 4.0, 11.0, 9.0);
        wave.cubicTo(13.0, 14.0, 16.0, 14.0, 19.0, 7.0);
        p.drawPath(wave);
        break;
    }
    case GraphIcon::Window: {
        // A window, and an arrow leaving it at the top right.
        QPainterPath frame;
        frame.moveTo(11.0, 4.0);
        frame.lineTo(3.0, 4.0);
        frame.lineTo(3.0, 16.0);
        frame.lineTo(15.0, 16.0);
        frame.lineTo(15.0, 9.0);
        p.drawPath(frame);
        p.drawLine(QPointF(9.0, 10.0), QPointF(19.0, 1.5));
        p.drawLine(QPointF(19.0, 1.5), QPointF(13.5, 1.5));
        p.drawLine(QPointF(19.0, 1.5), QPointF(19.0, 7.0));
        break;
    }
    case GraphIcon::Pause: {
        p.setBrush(p.pen().color());
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(QRectF(6.0, 3.0, 3.6, 13.0), 1.0, 1.0);
        p.drawRoundedRect(QRectF(12.4, 3.0, 3.6, 13.0), 1.0, 1.0);
        break;
    }
    case GraphIcon::Play: {
        p.setBrush(p.pen().color());
        QPainterPath tri;
        tri.moveTo(7.0, 3.0);
        tri.lineTo(17.0, 9.5);
        tri.lineTo(7.0, 16.0);
        tri.closeSubpath();
        p.drawPath(tri);
        break;
    }
    case GraphIcon::FullScreen: {
        // Four corners of a screen.
        const double l = 3.0, r = 19.0, t = 2.0, b = 16.0, k = 5.0;
        for (const auto &c : {QPointF(l, t), QPointF(r, t), QPointF(l, b), QPointF(r, b)}) {
            const double sx = c.x() == l ? 1.0 : -1.0, sy = c.y() == t ? 1.0 : -1.0;
            QPainterPath path;
            path.moveTo(c.x() + sx * k, c.y());
            path.lineTo(c);
            path.lineTo(c.x(), c.y() + sy * k);
            p.drawPath(path);
        }
        break;
    }
    }
    return pm;
}
}  // namespace

QIcon graphIcon(GraphIcon kind)
{
    QIcon icon;
    for (double dpr : {1.0, 1.25, 1.5, 2.0, 3.0}) {
        icon.addPixmap(draw(kind, theme::color::text, dpr), QIcon::Normal);
        icon.addPixmap(draw(kind, QColor(0x5b, 0x62, 0x75), dpr), QIcon::Disabled);
    }
    return icon;
}

}  // namespace ap::app
