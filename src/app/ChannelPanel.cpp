// SPDX-License-Identifier: GPL-3.0-only
#include "app/ChannelPanel.h"
#include "app/ColorPicker.h"

#include "app/HelpButton.h"

#include "app/Theme.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QTimer>
#include <QPainterPath>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace {
constexpr float kFallDbPerSecond = 26.0f;
constexpr qint64 kHoldMs = 1500;
constexpr qint64 kClipMs = 2000;
constexpr int kValueWidth = 52;

float toDb(float v)
{
    return v > 1e-9f ? 20.0f * std::log10(v) : -200.0f;
}

// Small round colour mark.
class Dot : public QWidget {
public:
    Dot(const QColor &c, QWidget *parent) : QWidget(parent), color_(c) { setFixedSize(14, 14); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(color_);
        p.drawEllipse(rect().adjusted(1, 1, -1, -1));
    }

private:
    QColor color_;
};
}  // namespace

// ---------------------------------------------------------------- HMeter

HMeter::HMeter(QWidget *parent) : QWidget(parent)
{
    clock_.start();
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void HMeter::clear()
{
    shownDb_ = holdDb_ = kFloorDb;
    holdUntil_ = clipUntil_ = 0;
    update();
}

void HMeter::setReading(float peak, float, bool clipped)
{
    const qint64 now = clock_.elapsed();
    const float dt = last_ ? (now - last_) / 1000.0f : 0.0f;
    last_ = now;
    const float db = std::max(toDb(peak), kFloorDb);
    shownDb_ = std::max(db, shownDb_ - kFallDbPerSecond * dt);
    if (db >= holdDb_ || now > holdUntil_) {
        holdDb_ = db;
        holdUntil_ = now + kHoldMs;
    }
    if (clipped)
        clipUntil_ = now + kClipMs;
    update();
}

void HMeter::paintEvent(QPaintEvent *)
{
    using namespace theme::color;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const qint64 now = clock_.elapsed();
    const int h = 10;
    const QRectF track(0, (height() - h) / 2.0, width() - kValueWidth - 18, h);
    auto xFor = [&](float db) {
        return track.left() + (std::clamp(db, kFloorDb, 0.0f) - kFloorDb) / -kFloorDb * track.width();
    };

    QPainterPath clip;
    clip.addRoundedRect(track, h / 2.0, h / 2.0);
    p.fillPath(clip, field);
    p.save();
    p.setClipPath(clip);
    // The good range for measuring (peaks between -20 and -6 dBFS), faintly.
    p.fillRect(QRectF(QPointF(xFor(-20.0f), track.top()), QPointF(xFor(-6.0f), track.bottom())), border);
    auto zone = [&](float from, float to, const QColor &c) {
        const float hi = std::min(shownDb_, to);
        if (hi > from)
            p.fillRect(QRectF(QPointF(xFor(from), track.top()), QPointF(xFor(hi), track.bottom())), c);
    };
    zone(kFloorDb, -12.0f, meterOk);
    zone(-12.0f, -3.0f, meterHigh);
    zone(-3.0f, 0.0f, meterClip);
    // Thin gaps in the lit part every 12 dB (segments, like a real meter).
    p.setPen(QPen(field, 1.5));
    for (float t : {-48.0f, -36.0f, -24.0f, -12.0f})
        if (t < shownDb_)
            p.drawLine(QPointF(xFor(t), track.top()), QPointF(xFor(t), track.bottom()));
    if (holdDb_ > kFloorDb) {
        p.setPen(QPen(Qt::white, 2));
        p.drawLine(QPointF(xFor(holdDb_), track.top()), QPointF(xFor(holdDb_), track.bottom()));
    }
    p.restore();

    // Clip dot.
    const QRectF dot(track.right() + 6, height() / 2.0 - 4, 8, 8);
    p.setPen(Qt::NoPen);
    p.setBrush(now < clipUntil_ ? meterClip : field);
    p.drawEllipse(dot);

    // Value.
    p.setPen(muted);
    const QString v = holdDb_ > kFloorDb ? QString::number(holdDb_, 'f', 1) : QStringLiteral("−∞");
    p.drawText(QRectF(width() - kValueWidth, 0, kValueWidth, height()), Qt::AlignRight | Qt::AlignVCenter,
               v + QStringLiteral(" dB"));
}

// ---------------------------------------------------------- ChannelPanel

ChannelPanel::ChannelPanel(QWidget *parent) : QWidget(parent)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(8);
    list_ = new QVBoxLayout;
    list_->setSpacing(8);
    outer->addLayout(list_);
    empty_ = new QLabel(this);
    empty_->setWordWrap(true);
    theme::caption(empty_);
    outer->addWidget(empty_);
    outer->addStretch(1);
    empty_->hide();
}

QWidget *ChannelPanel::makeCard(const QString &name, const QString &role, const QColor &color, bool showToggle,
                                bool visible, bool withMeter, Card *out, const QString &warning, QWidget *colorWidget)
{
    auto *frame = new QWidget(this);
    frame->setObjectName(QStringLiteral("channelCard"));
    frame->setAttribute(Qt::WA_StyledBackground, true);
    frame->setStyleSheet(QStringLiteral("#channelCard { background: %1; border-radius: 12px; }")
                             .arg(theme::color::field.name()));
    auto *v = new QVBoxLayout(frame);
    v->setContentsMargins(12, 10, 12, 10);
    v->setSpacing(6);
    auto *top = new QHBoxLayout;
    top->setSpacing(8);
    if (colorWidget) {
        colorWidget->setParent(frame);
        top->addWidget(colorWidget, 0, Qt::AlignVCenter);
    } else {
        top->addWidget(new Dot(color, frame), 0, Qt::AlignVCenter);
    }
    auto *names = new QVBoxLayout;
    names->setSpacing(0);
    auto *nameLabel = new QLabel(name, frame);
    QFont bf = nameLabel->font();
    bf.setBold(true);
    nameLabel->setFont(bf);
    nameLabel->setWordWrap(true);
    names->addWidget(nameLabel);
    if (!role.isEmpty()) {
        auto *roleLabel = new QLabel(role, frame);
        theme::caption(roleLabel);
        roleLabel->setWordWrap(true);
        names->addWidget(roleLabel);
    }
    if (!warning.isEmpty()) {
        auto *warn = new QLabel(warning, frame);
        theme::caption(warn);
        theme::alert(warn);
        warn->setWordWrap(true);
        names->addWidget(warn);
    }
    top->addLayout(names, 1);
    QPushButton *show = nullptr;
    if (showToggle) {
        show = new QPushButton(frame);
        theme::pill(show);
        show->setChecked(visible);
        show->setFocusPolicy(Qt::TabFocus);
        top->addWidget(show, 0, Qt::AlignVCenter);
        top->addWidget(new HelpButton(HelpTopic::InputShow, frame), 0, Qt::AlignVCenter);
    }
    v->addLayout(top);
    HMeter *meter = nullptr;
    if (withMeter) {
        meter = new HMeter(frame);
        v->addWidget(meter);
    }
    out->frame = frame;
    out->show = show;
    out->meter = meter;
    return frame;
}

void ChannelPanel::setEntries(const QList<ChannelEntry> &entries)
{
    for (const Card &c : cards_)
        delete c.frame;
    cards_.clear();
    for (const ChannelEntry &e : entries) {
        Card c;
        ColorButton *colorButton = nullptr;
        if (e.colorEditable) {
            colorButton = new ColorButton(e.color, e.autoColor, true);
            const int input = e.input;
            connect(colorButton, &ColorButton::colorChosen, this,
                    [this, input](const QColor &c) { QTimer::singleShot(0, this, [this, input, c] { emit colorChosen(input, c); }); });
        }
        list_->addWidget(makeCard(e.name, e.role, e.color, e.showToggle, e.visible, true, &c, e.warning, colorButton));
        if (c.show) {
            const int input = e.input;
            connect(c.show, &QPushButton::toggled, this, [this, input](bool on) {
                emit visibilityChanged(input, on);
            });
        }
        cards_.append(c);
    }
    empty_->setVisible(cards_.isEmpty() && !empty_->text().isEmpty());
    retranslateUi();
}

void ChannelPanel::setAverageCard(bool exists, bool visible, const QColor &color)
{
    delete average_.frame;
    average_ = {};
    if (!exists)
        return;
    list_->addWidget(makeCard(tr("Mic average"), tr("Average of all measurement mics"), color, true, visible,
                              false, &average_));
    connect(average_.show, &QPushButton::toggled, this, &ChannelPanel::averageVisibilityChanged);
    retranslateUi();
}

void ChannelPanel::setReading(int index, float peak, float rms, bool clipped)
{
    if (index >= 0 && index < cards_.size() && cards_[index].meter)
        cards_[index].meter->setReading(peak, rms, clipped);
}

void ChannelPanel::clearReadings()
{
    for (const Card &c : cards_)
        if (c.meter)
            c.meter->clear();
}

void ChannelPanel::setEmptyText(const QString &text)
{
    empty_->setText(text);
    empty_->setVisible(cards_.isEmpty() && !text.isEmpty());
}

void ChannelPanel::retranslateUi()
{
    auto label = [this](QPushButton *b) {
        if (!b)
            return;
        b->setText(tr("Show"));
        b->setToolTip(tr("Show this input in the graphs."));
    };
    for (const Card &c : cards_)
        label(c.show);
    label(average_.show);
}

void ChannelPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

}  // namespace ap::app
