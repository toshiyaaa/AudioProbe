// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - choosing the colour of an input or a stored trace: a round
// button showing the colour; clicking it opens a small palette, "Automatic"
// (where there is one) and "Other colour…".
#pragma once

#include <QColor>
#include <QList>
#include <QToolButton>

namespace ap::app {

// The colours offered first (the input colours, then a few more).
QList<QColor> colorPalette();

class ColorButton : public QToolButton {
    Q_OBJECT
public:
    // withAuto: offer "Automatic" (the colour then follows the input number).
    ColorButton(const QColor &color, bool isAuto, bool withAuto, QWidget *parent = nullptr);
    QSize sizeHint() const override { return {22, 22}; }

signals:
    // An invalid colour means "Automatic".
    void colorChosen(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void choose();
    QColor color_;
    bool auto_;
    bool withAuto_;
};

}  // namespace ap::app
