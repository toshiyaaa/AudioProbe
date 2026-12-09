// SPDX-License-Identifier: GPL-3.0-only
#include "app/TransferReadout.h"

#include "app/SpectrumView.h"
#include "app/Theme.h"

#include <QEvent>
#include <QLocale>
#include <QPainter>

#include <algorithm>

namespace ap::app {
namespace {
constexpr int kName = 130, kBar = 110, kDelay = 150, kValue = 110, kGap = 14;

QFont scaled(const QFont &f, double k, bool bold)
{
    QFont g = f;
    g.setPointSizeF(f.pointSizeF() * k);
    g.setBold(bold);
    return g;
}
}  // namespace

TransferReadout::TransferReadout(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

int TransferReadout::rowHeight() const
{
    return QFontMetrics(scaled(font(), 1.35, true)).height() + 8;
}

int TransferReadout::headerHeight() const
{
    return QFontMetrics(scaled(font(), 1.5, true)).height() + 6;
}

QSize TransferReadout::sizeHint() const
{
    const int rows = std::max<qsizetype>(1, rows_.size());
    return {kName + 2 * kBar + kDelay + 3 * kValue + 8 * kGap, 10 + headerHeight() + rows * rowHeight() + 8};
}

void TransferReadout::setRows(const QVector<Row> &rows)
{
    const bool resize = rows.size() != rows_.size();
    rows_ = rows;
    if (resize)
        updateGeometry();
    update();
}

void TransferReadout::setFrequency(double hz)
{
    if (hz == hz_ || (std::isnan(hz) && std::isnan(hz_)))
        return;
    hz_ = hz;
    update();
}

void TransferReadout::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange || event->type() == QEvent::FontChange)
        updateGeometry();
    QWidget::changeEvent(event);
}

void TransferReadout::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color::plot);
    p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 10, 10);

    const int x0 = 14;
    const int xBars = x0 + kName + kGap;
    const int xDelay = xBars + 2 * (kBar + kGap);
    const int xValues = xDelay + kDelay + kGap;
    const int top = 6;
    const int hh = headerHeight();

    // Header: captions, and the frequency under the mouse in large numbers.
    p.setFont(scaled(font(), 0.9, false));
    p.setPen(theme::color::muted);
    const QRect head(0, top, width(), hh);
    p.drawText(QRect(xBars, head.top(), kBar, hh), Qt::AlignLeft | Qt::AlignBottom, tr("Mic level"));
    p.drawText(QRect(xBars + kBar + kGap, head.top(), kBar, hh), Qt::AlignLeft | Qt::AlignBottom, tr("Reference level"));
    p.drawText(QRect(xDelay, head.top(), kDelay, hh), Qt::AlignLeft | Qt::AlignBottom, tr("Delay"));
    if (std::isfinite(hz_)) {
        p.setFont(scaled(font(), 1.5, true));
        p.setPen(theme::color::accent);
        const QString f = hz_ >= 1000.0 ? QLocale().toString(hz_ / 1000.0, 'f', hz_ >= 10000.0 ? 1 : 2) + QStringLiteral(" kHz")
                                        : QLocale().toString(hz_, 'f', hz_ >= 100.0 ? 0 : 1) + QStringLiteral(" Hz");
        p.drawText(QRect(xValues, head.top(), 3 * kValue + 2 * kGap, hh), Qt::AlignLeft | Qt::AlignVCenter, f);
    } else {
        p.setFont(scaled(font(), 0.9, false));
        p.setPen(theme::color::muted);
        p.drawText(QRect(xValues, head.top(), width() - xValues - 8, hh), Qt::AlignLeft | Qt::AlignBottom,
                   tr("Point at a graph to read its values here."));
    }

    const QFont nameFont = scaled(font(), 1.0, true);
    const QFont valueFont = scaled(font(), 1.35, true);
    const QFont smallFont = font();
    const int rh = rowHeight();
    for (int i = 0; i < rows_.size(); ++i) {
        const Row &r = rows_[i];
        const int y = top + hh + 4 + i * rh;
        // Name with its color.
        p.setPen(Qt::NoPen);
        p.setBrush(r.color);
        p.drawEllipse(QRectF(x0, y + rh / 2.0 - 5, 10, 10));
        p.setFont(nameFont);
        p.setPen(theme::color::text);
        p.drawText(QRect(x0 + 16, y, kName - 16, rh), Qt::AlignLeft | Qt::AlignVCenter,
                   QFontMetrics(nameFont).elidedText(r.name, Qt::ElideRight, kName - 16));
        // Levels: -60..0 dBFS bars with the number.
        auto bar = [&](int x, double db) {
            const QRectF track(x, y + rh / 2.0 - 4, kBar - 44, 8);
            p.setPen(Qt::NoPen);
            p.setBrush(theme::color::field);
            p.drawRoundedRect(track, 4, 4);
            const double f = std::clamp((db + 60.0) / 60.0, 0.0, 1.0);
            const QColor c = db > -3.0 ? theme::color::meterClip : db > -12.0 ? theme::color::meterHigh : theme::color::meterOk;
            p.setBrush(c);
            if (f > 0)
                p.drawRoundedRect(QRectF(track.left(), track.top(), track.width() * f, track.height()), 4, 4);
            p.setFont(smallFont);
            p.setPen(db < -90.0 ? theme::color::warning : theme::color::text);
            p.drawText(QRect(x + kBar - 42, y, 42, rh), Qt::AlignRight | Qt::AlignVCenter,
                       db < -120.0 ? QStringLiteral("—") : QString::number(db, 'f', 0));
        };
        bar(xBars, r.micDb);
        bar(xBars + kBar + kGap, r.refDb);
        p.setFont(smallFont);
        p.setPen(theme::color::text);
        p.drawText(QRect(xDelay, y, kDelay, rh), Qt::AlignLeft | Qt::AlignVCenter, r.delay);
        // The values at the cursor.
        if (std::isfinite(hz_)) {
            p.setFont(valueFont);
            const bool weak = std::isfinite(r.coherence) && r.coherence < SpectrumView::kReliable;
            auto value = [&](int k, const QString &s, const QColor &c) {
                p.setPen(c);
                p.drawText(QRect(xValues + k * (kValue + kGap), y, kValue, rh), Qt::AlignLeft | Qt::AlignVCenter, s);
            };
            const QColor vc = weak ? theme::color::muted : r.color;
            value(0, std::isfinite(r.magnitudeDb) ? QString::number(r.magnitudeDb, 'f', 1) + QStringLiteral(" dB") : QStringLiteral("—"), vc);
            value(1, std::isfinite(r.phaseDeg) ? QString::number(qRound(r.phaseDeg)) + QStringLiteral("°") : QStringLiteral("—"), vc);
            value(2, std::isfinite(r.coherence) ? QString::number(qRound(r.coherence * 100.0)) + QStringLiteral(" %") : QStringLiteral("—"),
                  weak ? theme::color::warning : theme::color::text);
        }
    }
}

}  // namespace ap::app
