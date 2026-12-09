// SPDX-License-Identifier: GPL-3.0-only
#include "ColorPicker.h"

#include "Theme.h"

#include <QColorDialog>
#include <QGridLayout>
#include <QMenu>
#include <QPainter>
#include <QWidgetAction>

#include <algorithm>

namespace ap::app {

QList<QColor> colorPalette()
{
    QList<QColor> list;
    for (int i = 0; i < 8; ++i)
        list << theme::channelColor(i);
    list << QColor(0xe2, 0xe6, 0xee) << QColor(0xff, 0x5f, 0x5f) << QColor(0xf2, 0xe8, 0x5c) << QColor(0x4f, 0x7d, 0xff)
         << QColor(0xd0, 0x6b, 0xff) << QColor(0x3d, 0xd6, 0x7a) << QColor(0xc8, 0xa0, 0x78) << QColor(0x8f, 0x98, 0xa8);
    return list;
}

namespace {
// One round colour in the palette.
class Swatch : public QToolButton {
public:
    Swatch(const QColor &c, bool current, QWidget *parent) : QToolButton(parent), color_(c), current_(current)
    {
        setFixedSize(26, 26);
        setCursor(Qt::PointingHandCursor);
        setAutoRaise(true);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(rect()).adjusted(3, 3, -3, -3);
        p.setPen(current_ || underMouse() ? QPen(theme::color::text, 2) : Qt::NoPen);
        p.setBrush(color_);
        p.drawEllipse(r);
    }

private:
    QColor color_;
    bool current_;
};
}  // namespace

ColorButton::ColorButton(const QColor &color, bool isAuto, bool withAuto, QWidget *parent)
    : QToolButton(parent), color_(color), auto_(isAuto), withAuto_(withAuto)
{
    setFixedSize(22, 22);
    setCursor(Qt::PointingHandCursor);
    setAutoRaise(true);
    setStyleSheet(QStringLiteral("QToolButton { border: none; padding: 0px; margin: 0px; min-width: 22px; max-width: 22px; "
                                 "min-height: 22px; max-height: 22px; background: transparent; }"));
    setToolTip(tr("Click to change the colour."));
    connect(this, &QToolButton::clicked, this, &ColorButton::choose);
}

void ColorButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    // A circle in the middle, whatever size the style gives the button.
    const double side = std::min(width(), height());
    const QRectF box((width() - side) / 2.0, (height() - side) / 2.0, side, side);
    const QRectF r = box.adjusted(4, 4, -4, -4);
    if (underMouse()) {
        p.setPen(QPen(theme::color::muted, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(box.adjusted(1, 1, -1, -1));
    }
    p.setPen(Qt::NoPen);
    p.setBrush(color_);
    p.drawEllipse(r);
}

void ColorButton::choose()
{
    QMenu menu(this);
    auto *grid = new QWidget(&menu);
    auto *g = new QGridLayout(grid);
    g->setContentsMargins(8, 6, 8, 6);
    g->setSpacing(2);
    const QList<QColor> palette = colorPalette();
    QColor picked;
    bool chosen = false;
    for (int i = 0; i < palette.size(); ++i) {
        auto *s = new Swatch(palette[i], !auto_ && palette[i] == color_, grid);
        connect(s, &QToolButton::clicked, &menu, [&, c = palette[i]] {
            picked = c;
            chosen = true;
            menu.close();
        });
        g->addWidget(s, i / 8, i % 8);
    }
    auto *wa = new QWidgetAction(&menu);
    wa->setDefaultWidget(grid);
    menu.addAction(wa);
    menu.addSeparator();
    QAction *autoAction = nullptr;
    if (withAuto_) {
        autoAction = menu.addAction(tr("Automatic (by input number)"));
        autoAction->setCheckable(true);
        autoAction->setChecked(auto_);
    }
    QAction *other = menu.addAction(tr("Other colour…"));
    QAction *a = menu.exec(mapToGlobal(QPoint(0, height())));
    if (chosen) {
        emit colorChosen(picked);
    } else if (a && a == autoAction) {
        emit colorChosen(QColor());
    } else if (a == other) {
        const QColor c = QColorDialog::getColor(color_, window(), tr("Choose a colour"));
        if (c.isValid())
            emit colorChosen(c);
    }
}

}  // namespace ap::app
