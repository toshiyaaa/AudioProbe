// SPDX-License-Identifier: GPL-3.0-only
#include "app/CustomPanel.h"
#include "app/GraphArranger.h"
#include "app/SplPanel.h"

#include "app/FlowLayout.h"
#include "app/GraphWindow.h"
#include "app/GraphZoom.h"
#include "app/HelpButton.h"
#include "app/Report.h"
#include "dsp/OctaveBands.h"
#include "app/SplLogDialog.h"
#include "app/SplLogFile.h"
#include "app/SpectrumView.h"
#include "app/Theme.h"
#include "dsp/Weighting.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>
#include <QPainterPath>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QTimer>
#include <QSplitter>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {

using analysis::LevelKind;
using analysis::LevelSpec;

namespace {

QString key(const char *name)
{
    return QStringLiteral("spl/") + QLatin1String(name);
}

const int kLeqSeconds[] = {0, 1, 10, 60, 300, 600, 900, 1800, 3600};
const int kSpanSeconds[] = {60, 300, 900, 3600};
constexpr int kOverloadBlocks = 30;  // "overload" stays on a meter for 3 s

QChar weightingLetter(dsp::Weighting w)
{
    switch (w) {
    case dsp::Weighting::A:
        return QLatin1Char('A');
    case dsp::Weighting::C:
        return QLatin1Char('C');
    case dsp::Weighting::Z:
        break;
    }
    return QLatin1Char('Z');
}

QString durationShort(int seconds)
{
    if (seconds >= 3600 && seconds % 3600 == 0)
        return QCoreApplication::translate("ap::app::SplPanel", "%1 h").arg(seconds / 3600);
    if (seconds >= 60 && seconds % 60 == 0)
        return QCoreApplication::translate("ap::app::SplPanel", "%1 min").arg(seconds / 60);
    return QCoreApplication::translate("ap::app::SplPanel", "%1 s").arg(seconds);
}

QString formatDb(double v)
{
    return std::isfinite(v) && v > -150 ? QLocale().toString(v, 'f', 1) : QStringLiteral("—");
}

QString formatElapsed(double seconds)
{
    const auto s = static_cast<long long>(seconds);
    return QStringLiteral("%1:%2:%3")
        .arg(s / 3600)
        .arg((s / 60) % 60, 2, 10, QLatin1Char('0'))
        .arg(s % 60, 2, 10, QLatin1Char('0'));
}

QString encode(const MeterDef &m)
{
    return QStringLiteral("%1,%2,%3,%4,%5")
        .arg(m.input)
        .arg(static_cast<int>(m.spec.kind))
        .arg(static_cast<int>(m.spec.weighting))
        .arg(m.spec.seconds)
        .arg(m.big ? 1 : 0);
}

bool decode(const QString &text, MeterDef &m)
{
    const QStringList p = text.split(QLatin1Char(','));
    if (p.size() < 5)
        return false;
    bool ok[5];
    m.input = p[0].toInt(&ok[0]);
    const int kind = p[1].toInt(&ok[1]);
    const int w = p[2].toInt(&ok[2]);
    m.spec.seconds = p[3].toInt(&ok[3]);
    m.big = p[4].toInt(&ok[4]) != 0;
    if (!(ok[0] && ok[1] && ok[2] && ok[3] && ok[4]) || m.input < 0 || kind < 0 || kind >= analysis::kLevelKinds ||
        w < 0 || w > 2)
        return false;
    m.spec.kind = static_cast<LevelKind>(kind);
    m.spec.weighting = static_cast<dsp::Weighting>(w);
    m.spec.seconds = std::clamp(m.spec.seconds, 0, analysis::SoundLevels::kMaxWindowSeconds);
    return true;
}

}  // namespace

QString leqDurationText(int seconds)
{
    return seconds <= 0 ? QCoreApplication::translate("ap::app::SplPanel", "Since the start") : QCoreApplication::translate("ap::app::SplPanel", "Last %1").arg(durationShort(seconds));
}

QString levelIndex(const LevelSpec &spec)
{
    const QString w = weightingLetter(spec.weighting);
    QString sub;
    switch (spec.kind) {
    case LevelKind::Fast:
        sub = w + QLatin1Char('F');
        break;
    case LevelKind::Slow:
        sub = w + QLatin1Char('S');
        break;
    case LevelKind::Peak:
        sub = w + QStringLiteral("peak");
        break;
    case LevelKind::Leq:
        sub = w + QStringLiteral("eq");
        if (spec.seconds > 0)
            sub += QStringLiteral(",") + durationShort(spec.seconds);
        break;
    case LevelKind::FastMax:
        sub = w + QStringLiteral("Fmax");
        break;
    case LevelKind::FastMin:
        sub = w + QStringLiteral("Fmin");
        break;
    }
    return sub;
}

QString levelSymbol(const LevelSpec &spec, double pointSize, const QColor &color)
{
    const QString sub = levelIndex(spec);
    // "L" in white, the index in the input's (or the accent) colour, a little apart: L AF.
    return QStringLiteral("<span style=\"font-size:%1pt; font-weight:700;\">L</span>"
                          "<span style=\"font-size:%2pt;\">&#8202;</span>"
                          "<span style=\"font-size:%2pt; font-weight:600; color:%3;\">%4</span>")
        .arg(pointSize, 0, 'f', 1)
        .arg(pointSize * 0.78, 0, 'f', 1)
        .arg((color.isValid() ? color : theme::color::accent).name(), sub.toHtmlEscaped());
}

HelpTopic levelHelpTopic(const LevelSpec &spec)
{
    switch (spec.kind) {
    case LevelKind::Fast:
        return HelpTopic::SplFast;
    case LevelKind::Slow:
        return HelpTopic::SplSlow;
    case LevelKind::Peak:
        return HelpTopic::SplPeak;
    case LevelKind::Leq:
        return spec.seconds > 0 ? HelpTopic::SplLeqMoving : HelpTopic::SplLeq;
    case LevelKind::FastMax:
    case LevelKind::FastMin:
        break;
    }
    return HelpTopic::SplMaxMin;
}

QString levelDescription(const LevelSpec &spec)
{
    const QString w = QCoreApplication::translate("ap::app::SplPanel", "%1-weighted").arg(weightingLetter(spec.weighting));
    switch (spec.kind) {
    case LevelKind::Fast:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Fast").arg(w);
    case LevelKind::Slow:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Slow").arg(w);
    case LevelKind::Peak:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Peak (highest)").arg(w);
    case LevelKind::Leq:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Leq · %2").arg(w, leqDurationText(spec.seconds));
    case LevelKind::FastMax:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Maximum (Fast)").arg(w);
    case LevelKind::FastMin:
        return QCoreApplication::translate("ap::app::SplPanel", "%1 · Minimum (Fast)").arg(w);
    }
    return w;
}

// ---------------------------------------------------------------- level over time

class LevelHistoryView : public QWidget {
public:
    struct Series {
        QColor color;
        std::vector<float> db;  // oldest first, the newest now
        double stepSeconds = analysis::SoundLevels::kBlockSeconds;  // time between two values
    };
    // The horizontal axis is the time before now, in seconds (-span .. 0), so
    // that a zoom stays at the same distance from "now" while the graph runs.
    explicit LevelHistoryView(QWidget *parent) : QWidget(parent)
    {
        setMinimumHeight(130);
        setMouseTracking(true);
        zoom_ = new GraphZoom(this);
        zoom_->x().minSpan = 5.0;
        zoom_->y().minSpan = 3.0;
        zoom_->setHomeX(-span_, 0.0);
        zoom_->setHomeY(bottom_, top_);
        connect(zoom_, &GraphZoom::changed, this, qOverload<>(&QWidget::update));
    }
    GraphZoom *zoom() const { return zoom_; }
    void setSeries(const QList<Series> &series)
    {
        series_ = series;
        update();
    }
    void setSpan(int seconds)
    {
        if (seconds != span_ && (zoom_->x().zoomed() || zoom_->y().zoomed()))
            zoom_->reset();  // another time span: start from the whole of it
        span_ = seconds;
        zoom_->setHomeX(-span_, 0.0);
        update();
    }
    void setRange(float bottom, float top)
    {
        bottom_ = bottom;
        top_ = top;
        zoom_->setHomeY(bottom, top);
        update();
    }
    void setTitle(const QString &title, QWidget *corner = nullptr)
    {
        title_ = title;
        if (corner) {
            corner_ = corner;
            corner_->setParent(this);
            corner_->show();
        }
        if (corner_) {
            QFont bf = font();
            bf.setBold(true);
            corner_->adjustSize();
            corner_->move(4 + QFontMetrics(bf).horizontalAdvance(title_) + 8, 2 + (titleRowHeight() - corner_->height()) / 2);
        }
        zoom_->placeButtons(plotRect());
        update();
    }
    void setEmptyText(const QString &text)
    {
        empty_ = text;
        update();
    }

protected:
    int titleRowHeight() const
    {
        return std::max(fontMetrics().height() + 4, corner_ ? corner_->height() : 0);
    }
    QRectF plotRect() const
    {
        const int lineH = fontMetrics().height();
        return QRectF(QPointF(48, std::max(lineH + 12, titleRowHeight() + 8)), QPointF(width() - 12, height() - lineH - 8));
    }
    void resizeEvent(QResizeEvent *event) override
    {
        zoom_->placeButtons(plotRect());
        QWidget::resizeEvent(event);
    }
    void wheelEvent(QWheelEvent *event) override
    {
        if (!zoom_->wheel(event, plotRect()))
            QWidget::wheelEvent(event);
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        if (!zoom_->press(event, plotRect()))
            QWidget::mousePressEvent(event);
    }
    void mouseMoveEvent(QMouseEvent *event) override
    {
        zoom_->move(event, plotRect());
        QWidget::mouseMoveEvent(event);
    }
    void mouseReleaseEvent(QMouseEvent *event) override
    {
        if (!zoom_->release(event, plotRect()))
            QWidget::mouseReleaseEvent(event);
    }
    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (!zoom_->doubleClick(event, plotRect()))
            QWidget::mouseDoubleClickEvent(event);
    }
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        const int lineH = fontMetrics().height();
        const QRectF r = plotRect();
        if (r.width() < 50 || r.height() < 24)
            return;
        const double lo = zoom_->x().lo, hi = zoom_->x().hi;  // seconds before now (negative)
        const float bottom = static_cast<float>(zoom_->y().lo), top = static_cast<float>(zoom_->y().hi);
        const QColor grid(255, 255, 255, 22);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(Qt::NoPen);
        p.setBrush(theme::color::plot);
        p.drawRoundedRect(r.adjusted(-1, -1, 1, 1), 8, 8);
        p.setRenderHint(QPainter::Antialiasing, false);

        auto yFor = [&](float db) { return r.bottom() - (db - bottom) / (top - bottom) * r.height(); };
        auto xFor = [&](double ago) { return r.left() + (-ago - lo) / (hi - lo) * r.width(); };
        float step = 10.0f;
        while (r.height() * step / (top - bottom) < lineH * 1.5f && step < top - bottom)
            step *= 2.0f;
        while ((top - bottom) / step < 2.0f && step > 0.5f)  // zoomed in: a finer grid
            step /= 2.0f;
        for (float db = std::floor(top / step) * step; db >= bottom - 0.01f; db -= step) {
            const double y = yFor(db);
            p.setPen(QPen(grid, 1));
            p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
            p.setPen(theme::color::muted);
            p.drawText(QRectF(0, y - 10, r.left() - 6, 20), Qt::AlignRight | Qt::AlignVCenter,
                       QString::number(db, 'g', 4));
        }
        // Time labels: the time of day, at round times.
        const double shown = hi - lo;
        const int tick = shown <= 20 ? 2 : shown <= 60 ? 10 : shown <= 300 ? 60 : shown <= 900 ? 180
                       : shown <= 3600 ? 600 : shown <= 4 * 3600 ? 1800 : shown <= 12 * 3600 ? 7200 : 4 * 3600;
        const qint64 now = QDateTime::currentSecsSinceEpoch();
        const qint64 offset = QDateTime::currentDateTime().offsetFromUtc();  // round in local time
        const QString fmt = tick < 60 ? QStringLiteral("HH:mm:ss") : QStringLiteral("HH:mm");
        const double labelW = fontMetrics().horizontalAdvance(QStringLiteral("00:00:00")) + 12;
        double lastX = -1e9;
        const qint64 newest = now + static_cast<qint64>(std::floor(hi));
        const qint64 oldest = now + static_cast<qint64>(std::ceil(lo));
        for (qint64 t = ((newest + offset) / tick) * tick - offset; t >= oldest; t -= tick) {
            const double x = xFor(static_cast<double>(now - t));
            p.setPen(QPen(grid, 1));
            p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
            if (std::fabs(x - lastX) < labelW)
                continue;
            lastX = x;
            p.setPen(theme::color::muted);
            p.drawText(QRectF(x - 40, r.bottom() + 2, 80, lineH), Qt::AlignHCenter | Qt::AlignTop,
                       QDateTime::fromSecsSinceEpoch(t).toString(fmt));
        }
        QFont bf = font();
        bf.setBold(true);
        p.setFont(bf);
        p.setPen(theme::color::text);
        p.drawText(QRectF(4, 2, width() - 8, titleRowHeight()), Qt::AlignLeft | Qt::AlignVCenter, title_);
        p.setFont(font());

        bool any = false;
        p.setClipRect(r);
        p.setRenderHint(QPainter::Antialiasing, true);
        for (const auto &s : series_) {
            QPainterPath path;
            bool pen = false;
            const std::size_t n = s.db.size();
            for (std::size_t i = 0; i < n; ++i) {
                const float v = s.db[i];
                const double ago = static_cast<double>(n - 1 - i) * s.stepSeconds;
                if (!std::isfinite(v) || -ago < lo - s.stepSeconds || -ago > hi + s.stepSeconds) {
                    pen = false;
                    continue;
                }
                const QPointF pt(xFor(ago), yFor(std::clamp(v, bottom - (top - bottom), top + (top - bottom))));
                if (pen)
                    path.lineTo(pt);
                else
                    path.moveTo(pt);
                pen = true;
                any = true;
            }
            p.setPen(QPen(s.color, 2.0));
            p.setBrush(Qt::NoBrush);
            p.drawPath(path);
        }
        p.setClipping(false);
        if (!zoom_->band().isEmpty()) {
            QColor fill = theme::color::accent;
            fill.setAlpha(40);
            p.setRenderHint(QPainter::Antialiasing, false);
            p.setPen(QPen(theme::color::accent, 1, Qt::DashLine));
            p.setBrush(fill);
            p.drawRect(zoom_->band());
        }
        if (!any && !empty_.isEmpty()) {
            p.setPen(theme::color::muted);
            p.drawText(r.adjusted(20, 20, -20, -20), Qt::AlignCenter | Qt::TextWordWrap, empty_);
        }
    }

private:
    QList<Series> series_;
    int span_ = 300;
    float bottom_ = 30, top_ = 130;
    QString title_, empty_;
    QWidget *corner_ = nullptr;
    GraphZoom *zoom_ = nullptr;
};

// ---------------------------------------------------------------- one meter

// A horizontal bar for a meter: the level between bottom and top.
class LevelBar : public QWidget {
public:
    explicit LevelBar(QWidget *parent) : QWidget(parent) { setFixedHeight(10); }
    void set(double db, double bottom, double top, const QColor &color)
    {
        db_ = db;
        bottom_ = bottom;
        top_ = top;
        color_ = color;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(Qt::NoPen);
        p.setBrush(theme::color::field);
        const QRectF r = QRectF(rect()).adjusted(0, 1, 0, -1);
        p.drawRoundedRect(r, r.height() / 2, r.height() / 2);
        if (!std::isfinite(db_))
            return;
        const double f = std::clamp((db_ - bottom_) / (top_ - bottom_), 0.0, 1.0);
        if (f <= 0)
            return;
        p.setBrush(color_);
        p.drawRoundedRect(QRectF(r.left(), r.top(), std::max(r.height(), r.width() * f), r.height()), r.height() / 2,
                          r.height() / 2);
    }

private:
    double db_ = NAN, bottom_ = 30.0, top_ = 130.0;
    QColor color_;
};

class MeterTile : public QFrame {
public:
    explicit MeterTile(QWidget *parent) : QFrame(parent)
    {
        theme::card(this);
        // Two forms: the whole tile, or folded to one line (the numbers only).
        auto *outer = new QVBoxLayout(this);
        outer->setContentsMargins(0, 0, 0, 0);
        outer->setSpacing(0);
        full_ = new QWidget(this);
        outer->addWidget(full_);
        compact_ = new QLabel(this);
        compact_->setTextFormat(Qt::RichText);
        compact_->setContentsMargins(12, 6, 12, 6);
        compact_->hide();
        outer->addWidget(compact_);
        auto *v = new QVBoxLayout(full_);
        v->setContentsMargins(14, 8, 10, 8);
        v->setSpacing(0);
        auto *top = new QHBoxLayout;
        name_ = new QLabel(this);
        name_->setTextFormat(Qt::RichText);
        edit_ = new QPushButton(this);
        theme::secondary(edit_);
        top->addWidget(name_, 1);
        top->addWidget(edit_);
        top->addWidget(new HelpButton(HelpTopic::SplEdit, this), 0, Qt::AlignVCenter);
        v->addLayout(top);
        auto *sym = new QHBoxLayout;
        symbol_ = new QLabel(this);
        symbol_->setTextFormat(Qt::RichText);
        desc_ = new QLabel(this);
        desc_->setWordWrap(true);
        help_ = new HelpButton(HelpTopic::SplFast, this);
        theme::caption(desc_);
        sym->addWidget(symbol_, 0, Qt::AlignVCenter);
        sym->addSpacing(6);
        sym->addWidget(help_, 0, Qt::AlignVCenter);
        sym->addStretch(1);
        v->addSpacing(4);
        v->addLayout(sym);
        v->addWidget(desc_);
        auto *val = new QHBoxLayout;
        value_ = new QLabel(QStringLiteral("—"), this);
        unit_ = new QLabel(this);
        theme::caption(unit_);
        val->addWidget(value_);
        val->addSpacing(6);
        val->addWidget(unit_, 0, Qt::AlignBottom);
        val->addStretch(1);
        max_ = new QLabel(this);
        QFont mf = max_->font();
        mf.setPointSizeF(mf.pointSizeF() * 1.15);
        mf.setBold(true);
        max_->setFont(mf);
        val->addWidget(max_, 0, Qt::AlignBottom);
        v->addLayout(val);
        // While comparing with a snapshot: its value, or the difference.
        compare_ = new QLabel(this);
        compare_->setTextFormat(Qt::RichText);
        compare_->hide();
        v->addWidget(compare_);
        bar_ = new LevelBar(this);
        v->addSpacing(2);
        v->addWidget(bar_);
        v->addSpacing(6);
        // Quick switches: weighting and time weighting, without the dialog.
        auto *quick = new QHBoxLayout;
        quick->setSpacing(4);
        for (const char *t : {"A", "C", "Z"}) {
            auto *b = new QPushButton(QString::fromLatin1(t), this);
            theme::pill(b);
            b->setProperty("compact", true);
            b->setFocusPolicy(Qt::NoFocus);
            weighting_ << b;
            quick->addWidget(b);
        }
        quick->addSpacing(10);
        for (int k = 0; k < 3; ++k) {
            auto *b = new QPushButton(this);
            theme::pill(b);
            b->setProperty("compact", true);
            b->setFocusPolicy(Qt::NoFocus);
            kind_ << b;
            quick->addWidget(b);
        }
        quick->addStretch(1);
        v->addLayout(quick);
        note_ = new QLabel(this);
        theme::caption(note_);
        alert_ = new QLabel(this);
        theme::alert(alert_);
        auto *bottom = new QHBoxLayout;
        bottom->addWidget(note_, 1);
        bottom->addWidget(alert_);
        v->addLayout(bottom);
    }
    QPushButton *editButton() const { return edit_; }
    void setDef(const MeterDef &def, const QString &name, const QColor &color)
    {
        name_->setText(QStringLiteral("<span style=\"color:%1\">●</span>&nbsp;%2")
                           .arg(color.name(), name.toHtmlEscaped()));
        plainName_ = name;
        spec_ = def.spec;
        symbol_->setText(levelSymbol(def.spec, font().pointSizeF() * (def.big ? 1.9 : 1.6), color));
        desc_->setText(levelDescription(def.spec));
        help_->setTopic(levelHelpTopic(def.spec));
        QFont f = font();
        f.setPointSizeF(f.pointSizeF() * (def.big ? 3.2 : 2.3));
        f.setBold(true);
        value_->setFont(f);
        fullMinWidth_ = def.big ? 440 : 220;
        setMinimumWidth(compact_->isVisible() ? 0 : fullMinWidth_);
        const dsp::Weighting ws[] = {dsp::Weighting::A, dsp::Weighting::C, dsp::Weighting::Z};
        for (int i = 0; i < 3; ++i)
            weighting_[i]->setChecked(def.spec.weighting == ws[i]);
        const LevelKind ks[] = {LevelKind::Fast, LevelKind::Slow, LevelKind::Leq};
        for (int i = 0; i < 3; ++i)
            kind_[i]->setChecked(def.spec.kind == ks[i]);
        color_ = color;
        updateCompact();
    }
    // Folded: one line with the input, the symbol, the value and the maximum.
    void setCompact(bool on)
    {
        full_->setVisible(!on);
        compact_->setVisible(on);
        setMinimumWidth(on ? 0 : fullMinWidth_);
        updateCompact();
    }
    bool isCompact() const { return compact_->isVisible(); }
    QList<QPushButton *> weightingButtons() const { return weighting_; }
    QList<QPushButton *> kindButtons() const { return kind_; }
    void retranslate()
    {
        kind_[0]->setText(QCoreApplication::translate("ap::app::SplPanel", "Fast"));
        kind_[1]->setText(QCoreApplication::translate("ap::app::SplPanel", "Slow"));
        kind_[2]->setText(QStringLiteral("Leq"));
        for (QPushButton *b : weighting_)
            b->setToolTip(QCoreApplication::translate("ap::app::SplPanel", "Frequency weighting of this meter"));
        for (QPushButton *b : weighting_ + kind_)
            theme::fitText(b, 24);
        for (QPushButton *b : kind_)
            b->setToolTip(QCoreApplication::translate("ap::app::SplPanel", "What this meter shows: Fast or Slow time weighting, or Leq"));
    }
    void setLevel(double db, double bottom, double top, const QString &maxText)
    {
        bar_->set(db, bottom, top, color_);
        max_->setText(maxText);
        updateCompact();
    }
    // Rich text under the value (empty: hidden).
    void setCompareText(const QString &text)
    {
        if (compare_->text() != text)
            compare_->setText(text);
        compare_->setVisible(!text.isEmpty());
        updateCompact();
    }
    void setReading(const QString &value, const QString &unit, const QString &note, const QString &alert)
    {
        value_->setText(value);
        unit_->setText(unit);
        note_->setText(note);
        alert_->setText(alert);
        note_->setVisible(!note.isEmpty() || !alert.isEmpty());
        alert_->setVisible(!alert.isEmpty());
        updateCompact();
    }

private:
    void updateCompact()
    {
        if (!compact_->isVisible())
            return;
        const double pt = font().pointSizeF();
        QString t = QStringLiteral("<span style=\"color:%1\">●</span>&nbsp;%2&nbsp;&nbsp; %3&nbsp;&nbsp;"
                                   "<span style=\"font-size:%4pt; font-weight:700;\">%5</span>&nbsp;"
                                   "<span style=\"color:%6;\">%7</span>")
                        .arg(color_.name(), plainName_.toHtmlEscaped(), levelSymbol(spec_, pt * 1.25, color_))
                        .arg(pt * 1.9, 0, 'f', 1)
                        .arg(value_->text().toHtmlEscaped(), theme::color::muted.name(), unit_->text().toHtmlEscaped());
        if (!max_->text().isEmpty())
            t += QStringLiteral("&nbsp;&nbsp;&nbsp;<span style=\"color:%1;\">%2</span>")
                     .arg(theme::color::muted.name(), max_->text().toHtmlEscaped());
        if (!compare_->text().isEmpty())
            t += QStringLiteral("&nbsp;&nbsp;&nbsp;") + compare_->text();
        if (!alert_->text().isEmpty())
            t += QStringLiteral("&nbsp;&nbsp;<span style=\"color:%1; font-weight:600;\">%2</span>")
                     .arg(theme::color::error.name(), alert_->text().toHtmlEscaped());
        if (compact_->text() != t)
            compact_->setText(t);
    }
    QWidget *full_;
    QLabel *compact_;
    int fullMinWidth_ = 220;
    QString plainName_;
    analysis::LevelSpec spec_;
    QLabel *name_, *symbol_, *desc_, *value_, *unit_, *note_, *alert_, *max_, *compare_;
    QPushButton *edit_;
    HelpButton *help_;
    LevelBar *bar_;
    QList<QPushButton *> weighting_, kind_;
    QColor color_;
};

// ---------------------------------------------------------------- add / change a meter

namespace {

struct MicChoice {
    int input;
    QString name;
};

bool meterDialog(QWidget *parent, const QList<MicChoice> &mics, MeterDef &def, bool adding)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(adding ? QCoreApplication::translate("ap::app::SplPanel", "Add a meter") : QCoreApplication::translate("ap::app::SplPanel", "Change the meter"));
    auto *v = new QVBoxLayout(&dlg);
    v->setContentsMargins(20, 18, 20, 16);
    v->setSpacing(12);
    auto *g = new QGridLayout;
    g->setHorizontalSpacing(12);
    g->setVerticalSpacing(10);
    int row = 0;
    auto addRow = [&](const QString &label, QWidget *control, HelpButton *help = nullptr) {
        auto *l = new QLabel(label, &dlg);
        g->addWidget(help ? captionRow(&dlg, l, help) : l, row, 0);
        g->addWidget(control, row, 1);
        ++row;
    };
    auto *input = new QComboBox(&dlg);
    for (const auto &m : mics)
        input->addItem(m.name, m.input);
    if (input->findData(def.input) < 0)
        input->addItem(QCoreApplication::translate("ap::app::SplPanel", "Input %1").arg(def.input + 1), def.input);
    input->setCurrentIndex(input->findData(def.input));
    addRow(QCoreApplication::translate("ap::app::SplPanel", "Input"), input, new HelpButton(HelpTopic::SplMeterInput, &dlg));

    auto *kind = new QComboBox(&dlg);
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Fast (the usual reading)"), static_cast<int>(LevelKind::Fast));
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Slow (calmer)"), static_cast<int>(LevelKind::Slow));
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Leq (equivalent level)"), static_cast<int>(LevelKind::Leq));
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Maximum (Fast)"), static_cast<int>(LevelKind::FastMax));
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Minimum (Fast)"), static_cast<int>(LevelKind::FastMin));
    kind->addItem(QCoreApplication::translate("ap::app::SplPanel", "Peak (highest)"), static_cast<int>(LevelKind::Peak));
    kind->setCurrentIndex(std::max(0, kind->findData(static_cast<int>(def.spec.kind))));
    addRow(QCoreApplication::translate("ap::app::SplPanel", "Reading"), kind, new HelpButton(HelpTopic::SplMeters, &dlg));

    auto *weighting = new QComboBox(&dlg);
    weighting->addItem(QCoreApplication::translate("ap::app::SplPanel", "A (as the ear hears; the usual one)"), static_cast<int>(dsp::Weighting::A));
    weighting->addItem(QCoreApplication::translate("ap::app::SplPanel", "C (keeps the low frequencies)"), static_cast<int>(dsp::Weighting::C));
    weighting->addItem(QCoreApplication::translate("ap::app::SplPanel", "Z (no weighting)"), static_cast<int>(dsp::Weighting::Z));
    weighting->setCurrentIndex(std::max(0, weighting->findData(static_cast<int>(def.spec.weighting))));
    addRow(QCoreApplication::translate("ap::app::SplPanel", "Weighting"), weighting, new HelpButton(HelpTopic::SplMeterWeighting, &dlg));

    auto *duration = new QComboBox(&dlg);
    for (int s : kLeqSeconds)
        duration->addItem(leqDurationText(s), s);
    duration->setCurrentIndex(std::max(0, duration->findData(def.spec.seconds)));
    addRow(QCoreApplication::translate("ap::app::SplPanel", "Leq time"), duration, new HelpButton(HelpTopic::SplMeterLeqTime, &dlg));

    auto *big = new QCheckBox(QCoreApplication::translate("ap::app::SplPanel", "Show large"), &dlg);
    big->setChecked(def.big);
    {
        auto *bh = new QHBoxLayout;
        bh->setSpacing(6);
        bh->addWidget(big);
        bh->addWidget(new HelpButton(HelpTopic::SplMeterLarge, &dlg), 0, Qt::AlignVCenter);
        bh->addStretch(1);
        g->addLayout(bh, row++, 1);
    }
    v->addLayout(g);

    auto *preview = new QLabel(&dlg);
    preview->setTextFormat(Qt::RichText);
    v->addWidget(preview);
    auto current = [&] {
        MeterDef d;
        d.input = input->currentData().toInt();
        d.spec.kind = static_cast<LevelKind>(kind->currentData().toInt());
        d.spec.weighting = static_cast<dsp::Weighting>(weighting->currentData().toInt());
        d.spec.seconds = d.spec.kind == LevelKind::Leq ? duration->currentData().toInt() : 0;
        d.big = big->isChecked();
        return d;
    };
    auto refresh = [&] {
        const MeterDef d = current();
        duration->setEnabled(d.spec.kind == LevelKind::Leq);
        preview->setText(QStringLiteral("%1&nbsp;&nbsp;&nbsp;%2")
                             .arg(levelSymbol(d.spec, preview->font().pointSizeF() * 1.5),
                                  levelDescription(d.spec).toHtmlEscaped()));
    };
    for (QComboBox *c : {kind, weighting, duration})
        QObject::connect(c, &QComboBox::currentIndexChanged, &dlg, refresh);
    refresh();
    for (QComboBox *c : {input, kind, weighting, duration})
        theme::fitCombo(c);

    auto *buttons = new QHBoxLayout;
    buttons->addStretch(1);
    auto *cancel = new QPushButton(QCoreApplication::translate("ap::app::SplPanel", "Cancel"), &dlg);
    theme::secondary(cancel);
    auto *ok = new QPushButton(adding ? QCoreApplication::translate("ap::app::SplPanel", "Add") : QCoreApplication::translate("ap::app::SplPanel", "Change"), &dlg);
    theme::secondary(ok);
    ok->setProperty("accent", true);
    ok->setDefault(true);
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    v->addLayout(buttons);
    QObject::connect(cancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(ok, &QPushButton::clicked, &dlg, &QDialog::accept);
    if (dlg.exec() != QDialog::Accepted)
        return false;
    def = current();
    return true;
}

}  // namespace

// ---------------------------------------------------------------- panel

SplPanel::SplPanel(QWidget *parent) : QWidget(parent)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(10);

    // Top row (wraps when narrow): meters, reset, time | logging.
    auto *rowBox = new QWidget(this);
    auto *row = new FlowLayout(rowBox, 14, 8);
    auto group = [&](std::initializer_list<QWidget *> ws) {
        auto *w = new QWidget(rowBox);
        auto *h = new QHBoxLayout(w);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        for (QWidget *x : ws) {
            x->setParent(w);
            h->addWidget(x, 0, Qt::AlignVCenter);
        }
        row->addWidget(w);
        return w;
    };
    addButton_ = new QPushButton(this);
    theme::secondary(addButton_);
    addButton_->setProperty("accent", true);
    metersHelp_ = new HelpButton(HelpTopic::SplMeters, this);
    resetButton_ = new QPushButton(this);
    theme::secondary(resetButton_);
    resetHelp_ = new HelpButton(HelpTopic::SplReset, this);
    elapsedLabel_ = new QLabel(this);
    overloadLabel_ = new QLabel(this);
    theme::alert(overloadLabel_);
    intervalLabel_ = new QLabel(this);
    intervalCombo_ = new QComboBox(this);
    for (int s : {1, 10, 60, 300, 900})
        intervalCombo_->addItem(QString(), s);
    intervalCombo_->setCurrentIndex(std::max(0, intervalCombo_->findData(QSettings().value(key("logInterval"), 1).toInt())));
    recordButton_ = new QPushButton(this);
    theme::pill(recordButton_);
    recordButton_->setCheckable(true);
    recordLabel_ = new QLabel(this);
    theme::caption(recordLabel_);
    logsButton_ = new QPushButton(this);
    theme::secondary(logsButton_);
    detailsButton_ = new QPushButton(this);
    theme::pill(detailsButton_);
    detailsButton_->setCheckable(true);
    detailsButton_->setChecked(QSettings().value(key("tilesOpen"), false).toBool());
    group({detailsButton_, new HelpButton(HelpTopic::SplFold, this)});
    group({addButton_, metersHelp_});
    group({resetButton_, resetHelp_});
    group({elapsedLabel_});
    group({overloadLabel_});
    group({captionRow(this, intervalLabel_, new HelpButton(HelpTopic::SplRecordInterval, this)), intervalCombo_});
    group({recordButton_, new HelpButton(HelpTopic::SplRecord, this), recordLabel_});
    group({logsButton_, new HelpButton(HelpTopic::SplLogOpen, this)});
    auto *metersWindowRow = group({});
    v->addWidget(rowBox);

    splitter_ = new QSplitter(Qt::Vertical, this);
    splitter_->setChildrenCollapsible(false);
    splitter_->setHandleWidth(10);

    scroll_ = new QScrollArea(splitter_);
    scroll_->setWidgetResizable(true);
    scroll_->setFrameShape(QFrame::NoFrame);
    scroll_->setMinimumHeight(48);
    grid_ = new QWidget(scroll_);
    auto *gv = new QVBoxLayout(grid_);
    gv->setContentsMargins(0, 0, 4, 0);
    gridLayout_ = new QGridLayout;
    gridLayout_->setSpacing(10);
    gv->addLayout(gridLayout_);
    emptyLabel_ = new QLabel(grid_);
    emptyLabel_->setWordWrap(true);
    emptyLabel_->setAlignment(Qt::AlignCenter);
    gv->addWidget(emptyLabel_);
    gv->addStretch(1);
    scroll_->setWidget(grid_);
    scroll_->viewport()->installEventFilter(this);
    splitter_->addWidget(scroll_);

    auto *graphBox = new QWidget(splitter_);
    auto *gb = new QVBoxLayout(graphBox);
    gb->setContentsMargins(0, 4, 0, 0);
    gb->setSpacing(8);
    // The graph's settings (wrap when narrow): view | weighting, span, trend, bands.
    auto *grBox = new QWidget(graphBox);
    auto *gr = new FlowLayout(grBox, 14, 8);
    auto *viewGroup = new QWidget(grBox);
    auto *gv0 = new QHBoxLayout(viewGroup);
    viewRow_ = gv0;
    gv0->setContentsMargins(0, 0, 0, 0);
    gv0->setSpacing(8);
    historyTab_ = new QPushButton(graphBox);
    bandsTab_ = new QPushButton(graphBox);
    auto *tabs = new QButtonGroup(this);
    for (QPushButton *b : {historyTab_, bandsTab_}) {
        theme::pill(b);
        b->setCheckable(true);
        tabs->addButton(b);
        gv0->addWidget(b);
    }
    tabs->setExclusive(true);
    graphHelp_ = new HelpButton(HelpTopic::SplGraph, graphBox);
    gv0->addWidget(graphHelp_);
    gr->addWidget(viewGroup);
    weightingLabel_ = new QLabel(graphBox);
    weightingCombo_ = new QComboBox(graphBox);
    spanLabel_ = new QLabel(graphBox);
    spanCombo_ = new QComboBox(graphBox);
    bandLabel_ = new QLabel(graphBox);
    bandCombo_ = new QComboBox(graphBox);
    spanField_ = inlineField(graphBox, spanLabel_, new HelpButton(HelpTopic::SplSpan, graphBox), spanCombo_);
    bandField_ = inlineField(graphBox, bandLabel_, new HelpButton(HelpTopic::SplBands, graphBox), bandCombo_);
    gr->addWidget(inlineField(graphBox, weightingLabel_, new HelpButton(HelpTopic::SplGraphWeighting, graphBox),
                              weightingCombo_));
    trendLabel_ = new QLabel(graphBox);
    trendSpanCombo_ = new QComboBox(graphBox);
    for (int sec : {3600, 4 * 3600, 12 * 3600, 24 * 3600})
        trendSpanCombo_->addItem(durationShort(sec), sec);
    trendField_ = inlineField(graphBox, trendLabel_, new HelpButton(HelpTopic::SplTrendSpan, graphBox), trendSpanCombo_);
    gr->addWidget(spanField_);
    gr->addWidget(trendField_);
    gr->addWidget(bandField_);
    gb->addWidget(grBox);
    history_ = new LevelHistoryView(graphBox);
    historyHelp_ = new HelpButton(HelpTopic::SplHistoryGraph, history_);
    historyCorner_ = graphCorner(history_, {historyHelp_, history_->zoom()->buttons()});
    bandView_ = new SpectrumView(graphBox);
    bandsHelp_ = new HelpButton(HelpTopic::SplBandsGraph, bandView_);
    bandView_->zoom()->setFitHandler([this] { bandView_->fitValues(); });
    bandsCorner_ = graphCorner(bandView_, {bandsHelp_, bandView_->zoom()->buttons()});
    bandView_->setBarsForBands(true);
    bandView_->setFrequencyRange(20.0, 20000.0);
    bandView_->setValueStep(10.0f);
    bandView_->setMinimumHeight(130);
    // Two tiers: the long trend above, the fine history below.
    trend_ = new LevelHistoryView(graphBox);
    trendHelp_ = new HelpButton(HelpTopic::SplTrendGraph, trend_);
    trendCorner_ = graphCorner(trend_, {trendHelp_, trend_->zoom()->buttons()});
    gb->addWidget(trend_, 2);
    gb->addWidget(history_, 3);
    gb->addWidget(bandView_, 1);
    // Statistics of the trend's time.
    statsRow_ = new QWidget(graphBox);
    auto *sr = new QHBoxLayout(statsRow_);
    sr->setContentsMargins(4, 0, 0, 0);
    sr->setSpacing(8);
    statsLabel_ = new QLabel(statsRow_);
    statsLabel_->setTextFormat(Qt::RichText);
    statsLabel_->setWordWrap(true);
    {
        QFont f = statsLabel_->font();
        f.setPointSizeF(f.pointSizeF() * 1.12);
        statsLabel_->setFont(f);
    }
    sr->addWidget(statsLabel_, 1);
    sr->addWidget(new HelpButton(HelpTopic::SplStats, statsRow_), 0, Qt::AlignTop);
    gb->addWidget(statsRow_);
    splitter_->addWidget(graphBox);
    // The meters and the graph can each go into a window of their own.
    metersWindow_ = new GraphWindow(scroll_, splitter_);
    graphWindow_ = new GraphWindow(graphBox, splitter_);
    metersWindowRow->layout()->addWidget(metersWindow_->button());
    metersWindow_->button()->setParent(metersWindowRow);
    viewRow_->addWidget(graphWindow_->button());
    viewRow_->parentWidget()->updateGeometry();
    splitter_->setStretchFactor(0, 1);
    splitter_->setStretchFactor(1, 1);
    v->addWidget(splitter_, 1);

    fillCombos();
    QSettings s;
    const bool bands = s.value(key("graph"), 0).toInt() == 1;
    (bands ? bandsTab_ : historyTab_)->setChecked(true);
    auto select = [](QComboBox *c, const QVariant &val) {
        const int i = c->findData(val);
        if (i >= 0)
            c->setCurrentIndex(i);
    };
    select(weightingCombo_, s.value(key("graphWeighting"), static_cast<int>(dsp::Weighting::A)).toInt());
    select(spanCombo_, s.value(key("graphSpan"), 300).toInt());
    select(trendSpanCombo_, s.value(key("trendSpan"), 3600).toInt());
    select(bandCombo_, s.value(key("bands"), 3).toInt());
    // (A new key: the graphs now get more room than before.)
    const bool splitterSaved = splitter_->restoreState(s.value(key("splitter2")).toByteArray());
    if (!splitterSaved)
        splitter_->setSizes({190, 520});

    auto graphChanged = [this] {
        QSettings st;
        st.setValue(key("graph"), bandsTab_->isChecked() ? 1 : 0);
        st.setValue(key("graphWeighting"), weightingCombo_->currentData().toInt());
        st.setValue(key("graphSpan"), spanCombo_->currentData().toInt());
        st.setValue(key("trendSpan"), trendSpanCombo_->currentData().toInt());
        st.setValue(key("bands"), bandCombo_->currentData().toInt());
        const bool b = bandsTab_->isChecked();
        history_->setVisible(!b);
        trend_->setVisible(!b);
        statsRow_->setVisible(!b);
        trendField_->setVisible(!b);
        bandView_->setVisible(b);
        spanField_->setVisible(!b);
        bandField_->setVisible(b);
        history_->setSpan(spanCombo_->currentData().toInt());
        trend_->setSpan(trendSpanCombo_->currentData().toInt());
        rebuildBands();
        updateGraph();
        updateTrend(true);
    };
    connect(tabs, &QButtonGroup::buttonClicked, this, graphChanged);
    for (QComboBox *c : {weightingCombo_, spanCombo_, bandCombo_, trendSpanCombo_})
        connect(c, &QComboBox::currentIndexChanged, this, graphChanged);
    connect(splitter_, &QSplitter::splitterMoved, this,
            [this] { QSettings().setValue(key("splitter2"), splitter_->saveState()); });
    applyFold(!splitterSaved || !detailsButton_->isChecked());
    connect(detailsButton_, &QPushButton::toggled, this, [this](bool open) {
        QSettings().setValue(key("tilesOpen"), open);
        applyFold(true);
    });
    connect(addButton_, &QPushButton::clicked, this, &SplPanel::addMeter);
    connect(resetButton_, &QPushButton::clicked, this, &SplPanel::resetMeasurement);
    connect(intervalCombo_, &QComboBox::currentIndexChanged, this,
            [this] { QSettings().setValue(key("logInterval"), intervalCombo_->currentData().toInt()); });
    connect(recordButton_, &QPushButton::clicked, this, [this](bool on) {
        if (on)
            startRecording();
        else
            stopRecording();
    });
    connect(logsButton_, &QPushButton::clicked, this, [this] { openLogs(); });

    loadMeters();
    retranslateUi();
    graphChanged();
    // The splitter's sizes are kept above ("splitter2"); here only the order.
    arranger_ = new GraphArranger(splitter_, QStringLiteral("spl/graphs"),
                                  {{QStringLiteral("spl.meters"), metersWindow_},
                                   {QStringLiteral("spl.graphs"), graphWindow_}},
                                  &CustomPanel::instrumentTitle, false, this);
    arranger_->restore();
}

QList<std::pair<QString, GraphWindow *>> SplPanel::graphWindows() const
{
    return {{QStringLiteral("spl.meters"), metersWindow_}, {QStringLiteral("spl.graphs"), graphWindow_}};
}

void SplPanel::arrangeGraphs()
{
    arranger_->openDialog(this);
}

void SplPanel::fillCombos()
{
    auto refill = [](QComboBox *c, const QList<QPair<QString, int>> &items) {
        const QVariant keep = c->currentData();
        c->blockSignals(true);
        c->clear();
        for (const auto &it : items)
            c->addItem(it.first, it.second);
        const int i = c->findData(keep);
        c->setCurrentIndex(i >= 0 ? i : 0);
        c->blockSignals(false);
    };
    refill(weightingCombo_, {{QStringLiteral("A"), static_cast<int>(dsp::Weighting::A)},
                             {QStringLiteral("C"), static_cast<int>(dsp::Weighting::C)},
                             {QStringLiteral("Z"), static_cast<int>(dsp::Weighting::Z)}});
    QList<QPair<QString, int>> spans;
    for (int s : kSpanSeconds)
        spans.append({durationShort(s), s});
    refill(spanCombo_, spans);
    refill(bandCombo_, {{tr("1/1 octave"), 1}, {tr("1/3 octave"), 3}});
}

void SplPanel::retranslateUi()
{
    metersWindow_->setTitle(tr("Sound level meters"));
    graphWindow_->setTitle(tr("Sound level graph"));
    addButton_->setText(tr("＋  Add a meter"));
    resetButton_->setText(tr("Reset"));
    intervalLabel_->setText(tr("Log every"));
    {
        const QSignalBlocker block(intervalCombo_);
        intervalCombo_->setItemText(0, tr("1 s"));
        intervalCombo_->setItemText(1, tr("10 s"));
        intervalCombo_->setItemText(2, tr("1 min"));
        intervalCombo_->setItemText(3, tr("5 min"));
        intervalCombo_->setItemText(4, tr("15 min"));
    }
    theme::fitCombo(intervalCombo_);
    logsButton_->setText(tr("Logs…"));
    if (detailsButton_) {
        detailsButton_->setText(detailsButton_->isChecked() ? tr("▴ Details") : tr("▾ Details"));
        detailsButton_->setToolTip(tr("Open the meters with all their buttons, or fold them to one line each."));
        theme::fitText(detailsButton_, 32);
    }
    theme::fitText(logsButton_);
    updateRecordUi();
    historyTab_->setText(tr("Level over time"));
    bandsTab_->setText(tr("Octave bands"));
    weightingLabel_->setText(tr("Weighting"));
    spanLabel_->setText(tr("Time shown"));
    trendLabel_->setText(tr("Long trend"));
    for (int i = 0; i < trendSpanCombo_->count(); ++i)
        trendSpanCombo_->setItemText(i, durationShort(trendSpanCombo_->itemData(i).toInt()));
    for (MeterTile *t : tiles_)
        t->retranslate();
    updateTrend(true);
    bandLabel_->setText(tr("Bands"));
    emptyLabel_->setText(mics_.isEmpty()
                             ? tr("Press ▶ Measure with at least one input set to \"Measurement mic\" (I/O setup) "
                                  "to see the sound level.")
                             : tr("No meters. Press \"＋ Add a meter\"."));
    history_->setEmptyText(tr("Press ▶ Measure to see the level."));
    bandView_->setEmptyText(tr("Press ▶ Measure to see the octave band levels."));
    fillCombos();
    for (QComboBox *c : {weightingCombo_, spanCombo_, bandCombo_})
        theme::fitCombo(c);
    for (MeterTile *t : tiles_)
        t->editButton()->setText(tr("Edit"));
    rebuildTiles();
    updateTiles();
    updateGraph();
}

void SplPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

bool SplPanel::eventFilter(QObject *watched, QEvent *event)
{
    // The number of columns follows the width of the meter area.
    if (watched == scroll_->viewport() && event->type() == QEvent::Resize && columns() != laidOutColumns_)
        layoutTiles();
    return QWidget::eventFilter(watched, event);
}

// ---- meters

void SplPanel::loadMeters()
{
    meters_.clear();
    QSettings s;
    if (!s.contains(key("meters")))
        return;  // defaults are made when the inputs are known
    for (const QString &t : s.value(key("meters")).toStringList()) {
        MeterDef m;
        if (decode(t, m))
            meters_.append(m);
    }
}

void SplPanel::saveMeters() const
{
    QStringList list;
    for (const auto &m : meters_)
        list.append(encode(m));
    QSettings().setValue(key("meters"), list);
}

void SplPanel::defaultMeters()
{
    // First measurement mic: the everyday readings; others: level and Leq.
    meters_.clear();
    for (int i = 0; i < mics_.size(); ++i) {
        const int in = mics_[i].channel.input;
        meters_.append({in, {LevelKind::Fast, dsp::Weighting::A, 0}, i == 0});
        meters_.append({in, {LevelKind::Leq, dsp::Weighting::A, 0}, false});
        if (i == 0) {
            meters_.append({in, {LevelKind::Leq, dsp::Weighting::A, 60}, false});
            meters_.append({in, {LevelKind::FastMax, dsp::Weighting::A, 0}, false});
            meters_.append({in, {LevelKind::Peak, dsp::Weighting::C, 0}, false});
        }
    }
}

const SplPanel::Mic *SplPanel::micFor(int input) const
{
    for (const auto &m : mics_)
        if (m.channel.input == input)
            return &m;
    return nullptr;
}

int SplPanel::columns() const
{
    // As many columns as fit tiles at their smallest (the buttons never squeezed).
    int tileW = 240;
    for (int i = 0; i < tiles_.size() && i < meters_.size(); ++i)
        if (!meters_[i].big)
            tileW = std::max(tileW, tiles_[i]->minimumSizeHint().width() + 10);
    const int w = scroll_->viewport()->width() - 4;
    return std::max(1, (w + 10) / tileW);
}

void SplPanel::rebuildTiles()
{
    while (tiles_.size() > meters_.size())
        delete tiles_.takeLast();
    while (tiles_.size() < meters_.size()) {
        auto *t = new MeterTile(grid_);
        t->editButton()->setText(tr("Edit"));
        connect(t->editButton(), &QPushButton::clicked, this, [this, t] {
            const int i = static_cast<int>(tiles_.indexOf(t));
            if (i >= 0)
                editMeter(i);
        });
        // Quick switches on the tile.
        const dsp::Weighting ws[] = {dsp::Weighting::A, dsp::Weighting::C, dsp::Weighting::Z};
        for (int k = 0; k < 3; ++k)
            connect(t->weightingButtons()[k], &QPushButton::clicked, this, [this, t, w = ws[k]] {
                const int i = static_cast<int>(tiles_.indexOf(t));
                if (i < 0)
                    return;
                meters_[i].spec.weighting = w;
                saveMeters();
                rebuildTiles();
                updateTiles();
            });
        const LevelKind ks[] = {LevelKind::Fast, LevelKind::Slow, LevelKind::Leq};
        for (int k = 0; k < 3; ++k)
            connect(t->kindButtons()[k], &QPushButton::clicked, this, [this, t, kind = ks[k]] {
                const int i = static_cast<int>(tiles_.indexOf(t));
                if (i < 0)
                    return;
                if (meters_[i].spec.kind != LevelKind::Leq)
                    meters_[i].spec.seconds = 0;  // Leq since the reset unless one was chosen before
                meters_[i].spec.kind = kind;
                if (kind != LevelKind::Leq)
                    meters_[i].spec.seconds = 0;
                saveMeters();
                rebuildTiles();
                updateTiles();
            });
        t->retranslate();
        tiles_.append(t);
    }
    for (int i = 0; i < meters_.size(); ++i) {
        const MeterDef &m = meters_[i];
        const Mic *mic = micFor(m.input);
        tiles_[i]->setCompact(!detailsButton_->isChecked());
        tiles_[i]->setDef(m, mic ? mic->channel.name : tr("Input %1").arg(m.input + 1),
                          mic ? mic->channel.shownColor() : theme::color::muted);
    }
    emptyLabel_->setVisible(meters_.isEmpty() || mics_.isEmpty());
    laidOutColumns_ = 0;
    layoutTiles();
    if (detailsButton_ && !detailsButton_->isChecked())
        applyFold(true);  // folded: the meters' area follows the number of rows
}

void SplPanel::layoutTiles()
{
    const int cols = columns();
    laidOutColumns_ = cols;
    while (gridLayout_->count() > 0)
        gridLayout_->takeAt(0);  // the tiles stay; only their places change
    int r = 0, c = 0;
    for (int i = 0; i < tiles_.size(); ++i) {
        const int span = meters_[i].big && cols >= 2 ? 2 : 1;
        if (c + span > cols) {
            ++r;
            c = 0;
        }
        gridLayout_->addWidget(tiles_[i], r, c, 1, span);
        tiles_[i]->setMinimumWidth(span == 2 ? 440 : 210);
        c += span;
    }
    for (int k = 0; k < 8; ++k)
        gridLayout_->setColumnStretch(k, k < cols ? 1 : 0);
}

void SplPanel::addMeter()
{
    QList<MicChoice> choices;
    for (const auto &m : mics_)
        choices.append({m.channel.input, m.channel.name});
    MeterDef d;
    d.input = mics_.isEmpty() ? 0 : mics_.first().channel.input;
    d.spec = {LevelKind::Leq, dsp::Weighting::A, 0};
    if (!meterDialog(this, choices, d, true))
        return;
    meters_.append(d);
    saveMeters();
    rebuildTiles();
    updateTiles();
}

void SplPanel::editMeter(int index)
{
    QMenu menu(this);
    QAction *change = menu.addAction(tr("Change…"));
    QAction *earlier = menu.addAction(tr("Move earlier"));
    QAction *later = menu.addAction(tr("Move later"));
    QAction *big = menu.addAction(tr("Show large"));
    big->setCheckable(true);
    big->setChecked(meters_[index].big);
    menu.addSeparator();
    QAction *remove = menu.addAction(tr("Remove"));
    earlier->setEnabled(index > 0);
    later->setEnabled(index + 1 < meters_.size());
    QPushButton *b = tiles_[index]->editButton();
    QAction *chosen = menu.exec(b->mapToGlobal(QPoint(0, b->height())));
    if (chosen == change) {
        QList<MicChoice> choices;
        for (const auto &m : mics_)
            choices.append({m.channel.input, m.channel.name});
        MeterDef d = meters_[index];
        if (!meterDialog(this, choices, d, false))
            return;
        meters_[index] = d;
    } else if (chosen == earlier) {
        moveMeter(index, -1);
        return;
    } else if (chosen == later) {
        moveMeter(index, 1);
        return;
    } else if (chosen == big) {
        meters_[index].big = big->isChecked();
    } else if (chosen == remove) {
        removeMeter(index);
        return;
    } else {
        return;
    }
    saveMeters();
    rebuildTiles();
    updateTiles();
}

void SplPanel::moveMeter(int index, int delta)
{
    const int to = index + delta;
    if (to < 0 || to >= meters_.size())
        return;
    meters_.swapItemsAt(index, to);
    saveMeters();
    rebuildTiles();
    updateTiles();
}

void SplPanel::removeMeter(int index)
{
    if (index < 0 || index >= meters_.size())
        return;
    if (QMessageBox::question(this, tr("Remove meter"), tr("Remove this meter?")) != QMessageBox::Yes)
        return;
    meters_.removeAt(index);
    saveMeters();
    rebuildTiles();
    updateTiles();
}

// ---- measurement

void SplPanel::updateColors(const QList<AnalysisChannel> &channels)
{
    for (auto &m : mics_)
        for (const auto &n : channels)
            if (n.input == m.channel.input)
                m.channel.color = n.color;
    rebuildTiles();
    updateTiles();
    updateGraph();
    updateTrend(true);
}

void SplPanel::setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels)
{
    // The meters start again with the new channels: a running log ends here.
    if (recording_) {
        stopRecording();
        lastLogMessage_ = tr("Logging stopped (the inputs changed). The log was saved.");
    }
    sampleRate_ = sampleRate > 0 ? sampleRate : 48000.0;
    totalChannels_ = totalChannels;
    mics_.clear();
    std::vector<int> inputs;
    for (int i = 0; i < channels.size(); ++i)
        if (channels[i].role == InputRole::Mic) {
            mics_.append({channels[i], i, static_cast<int>(inputs.size())});
            inputs.push_back(channels[i].input);
        }
    levels_.configure(sampleRate_, inputs, totalChannels_);
    if (!QSettings().contains(key("meters")) && !mics_.isEmpty())
        defaultMeters();
    rebuildBands();
    retranslateUi();
}

void SplPanel::rebuildBands()
{
    std::vector<int> inputs;
    for (const auto &m : mics_)
        inputs.push_back(m.channel.input);
    dsp::SpectrumConfig c;
    c.sampleRate = sampleRate_;
    // About 2.9 Hz per bin at any sample rate: fine enough for the 25 Hz third-octave band.
    c.fftSize = 16384;
    while (sampleRate_ / static_cast<double>(c.fftSize) > 3.0 && c.fftSize < 131072)
        c.fftSize *= 2;
    c.hop = std::max<std::size_t>(static_cast<std::size_t>(sampleRate_ / 25.0), c.fftSize / 8);
    c.window = dsp::WindowType::Hann;
    c.average = dsp::AverageMode::Exponential;
    c.averageAmount = 1.0;  // about the Slow time weighting
    bands_.configure(c, inputs, totalChannels_);
    const std::size_t bins = c.fftSize / 2 + 1;
    const double binHz = sampleRate_ / static_cast<double>(c.fftSize);
    mapper_.setup(dsp::makeBands(bandCombo_->currentData().toInt(), 20.0, std::min(20000.0, sampleRate_ / 2.0)),
                  bins, binHz);
    const auto w = static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
    const bool spl = splScale();
    bandWeights_.assign(static_cast<std::size_t>(mics_.size()), {});
    for (int s = 0; s < mics_.size(); ++s) {
        const AnalysisChannel &ch = mics_[s].channel;
        auto &lin = bandWeights_[static_cast<std::size_t>(s)];
        lin.resize(bins);
        const double offset = spl && ch.splCalibrated() ? ch.splOffsetDb : 0.0;
        for (std::size_t k = 0; k < bins; ++k) {
            const double hz = static_cast<double>(k) * binHz;
            double db = (w == dsp::Weighting::Z || k == 0 ? 0.0 : dsp::weightingDb(w, hz)) + offset;
            if (ch.correction && k > 0)
                db -= ch.correction->db(hz);
            lin[k] = std::pow(10.0, db / 10.0);
        }
    }
    bandView_->setFrequencyRange(20.0, std::min(20000.0, sampleRate_ / 2.0));
}

bool SplPanel::splScale() const
{
    if (mics_.isEmpty())
        return false;
    for (const auto &m : mics_)
        if (!m.channel.splCalibrated())
            return false;
    return true;
}

void SplPanel::resetMeasurement()
{
    levels_.reset();
    bands_.resetAverages();
    updateTiles();
}

void SplPanel::startRecording()
{
    if (!startRecordingQuiet()) {
        recordButton_->setChecked(false);
        QMessageBox::information(this, tr("Sound level log"),
                                 tr("Start the measurement (▶ Measure) with at least one input set to \"Measurement "
                                    "mic\" first."));
    }
}

bool SplPanel::startRecordingQuiet()
{
    if (recording_)
        return true;
    if (mics_.isEmpty())
        return false;
    std::vector<analysis::SplLogChannel> chans;
    for (const Mic &m : mics_) {
        analysis::SplLogChannel c;
        c.name = m.channel.name.toStdString();
        c.mic = m.channel.micName.toStdString();
        c.calibration = m.channel.micAccuracy.toStdString();
        c.offsetDb = m.channel.splCalibrated() ? m.channel.splOffsetDb : std::nan("");
        chans.push_back(c);
    }
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    log_.start(chans, intervalCombo_->currentData().toInt(), now);
    logId_ = QDateTime::fromMSecsSinceEpoch(now).toString(QStringLiteral("yyyyMMdd-HHmmss"));
    recording_ = true;
    lastSaveMs_ = now;
    lastLogMessage_.clear();
    updateRecordUi();
    return true;
}

void SplPanel::stopRecording()
{
    if (!recording_)
        return;
    recording_ = false;
    log_.finish();
    if (!log_.empty())
        saveLog();
    lastLogMessage_ = log_.empty() ? QString() : tr("The log was saved. Press \"Logs…\" to look at it.");
    updateRecordUi();
}

void SplPanel::saveLog()
{
    lastSaveMs_ = QDateTime::currentMSecsSinceEpoch();
    if (log_.rows().empty())
        return;
    StoredLog s;
    s.id = logId_;
    s.name = logId_;
    s.device = deviceName_;
    s.log = log_;
    QString error;
    if (!logfile::write(logfile::folder() + QLatin1Char('/') + logId_ + QLatin1Char('.') +
                            QLatin1String(logfile::kExtension),
                        s, &error))
        lastLogMessage_ = tr("The log could not be saved: %1").arg(error);
}

void SplPanel::updateRecordUi()
{
    {
        const QSignalBlocker block(recordButton_);
        recordButton_->setChecked(recording_);
    }
    recordButton_->setText(recording_ ? tr("■  Stop logging") : tr("●  Record"));
    intervalCombo_->setEnabled(!recording_);
    if (recording_) {
        const auto s = static_cast<qint64>(log_.seconds());
        recordLabel_->setText(tr("Logging %1:%2:%3")
                                  .arg(s / 3600)
                                  .arg((s / 60) % 60, 2, 10, QLatin1Char('0'))
                                  .arg(s % 60, 2, 10, QLatin1Char('0')));
    } else {
        recordLabel_->setText(lastLogMessage_);
    }
}

void SplPanel::openLogs(const QString &select)
{
    if (recording_)
        saveLog();  // the running log can be looked at too (up to now)
    SplLogDialog dlg(select.isEmpty() && recording_ ? logId_ : select, this);
    dlg.exec();
}

void SplPanel::feed(const float *interleaved, std::size_t frames)
{
    if (mics_.isEmpty())
        return;
    const std::size_t blocks = levels_.push(interleaved, frames);
    if (recording_ && blocks > 0) {
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        std::vector<const analysis::BlockResult *> ptrs(static_cast<std::size_t>(levels_.slotCount()));
        for (std::size_t b = 0; b < blocks; ++b) {
            for (int s = 0; s < levels_.slotCount(); ++s)
                ptrs[static_cast<std::size_t>(s)] = &levels_.block(s, b);
            log_.addBlock(ptrs, now - static_cast<qint64>(blocks - 1 - b) * 100);
        }
        if (now - lastSaveMs_ >= 60000)  // keep the file up to date (nothing is lost if the PC stops)
            saveLog();
        updateRecordUi();
    }
    // Also while the custom screen shows the meters or the graphs.
    const bool visible = isVisible() || metersWindow_->isDetached() || graphWindow_->isDetached() ||
                         metersWindow_->isLent() || graphWindow_->isLent();
    bands_.pushInterleaved(interleaved, frames);  // always: the report has the band levels
    if (blocks > 0 && visible && !displayPaused_) {
        updateTiles();
        updateGraph();
    }
}

void SplPanel::setDisplayPaused(bool paused)
{
    // Pausing first shows the values of this moment (also when this tab is not
    // shown now), then keeps them.
    displayPaused_ = false;
    updateTiles();
    updateGraph();
    displayPaused_ = paused;
}

void SplPanel::updateTiles()
{
    elapsedLabel_->setText(mics_.isEmpty() ? QString()
                                           : tr("Measuring for %1").arg(formatElapsed(levels_.elapsedSeconds())));
    QStringList over;
    for (const auto &m : mics_)
        if (levels_.overloadSinceReset(m.slot))
            over.append(m.channel.name);
    overloadLabel_->setText(over.isEmpty() ? QString()
                                           : tr("Overload during this measurement: %1").arg(over.join(QStringLiteral(", "))));
    for (int i = 0; i < meters_.size() && i < tiles_.size(); ++i) {
        const MeterDef &d = meters_[i];
        const Mic *mic = micFor(d.input);
        if (!mic) {
            tiles_[i]->setReading(QStringLiteral("—"), QString(), tr("Not a measurement mic now"), QString());
            continue;
        }
        const bool cal = mic->channel.splCalibrated();
        double v = levels_.value(mic->slot, d.spec);
        if (cal && std::isfinite(v))
            v += mic->channel.splOffsetDb;
        const QString unit = cal ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
        // Comparing with a snapshot: the same meter's value then.
        const SnapshotReading *then = nullptr;
        if (compare_) {
            const QString key = mic->channel.name + QLatin1Char('|') + levelIndex(d.spec);
            for (const SnapshotReading &r : compare_->readings)
                if (r.key == key)
                    then = &r;
        }
        if (compare_ && compareMode_ == CompareMode::AB && compareB_) {
            tiles_[i]->setReading(then ? formatDb(then->value) : QStringLiteral("—"), then ? then->unit : unit,
                                  tr("Snapshot: %1").arg(compare_->name), QString());
            tiles_[i]->setLevel(then ? then->value : NAN, cal ? 30.0 : -100.0, cal ? 130.0 : 0.0, QString());
            tiles_[i]->setCompareText(QString());
            continue;
        }
        QString note = cal ? QString() : tr("SPL not calibrated");
        if (d.spec.kind == analysis::LevelKind::Leq && d.spec.seconds > 0) {
            // A moving window that has not filled yet holds less time than its name says.
            const double have = levels_.windowFilledSeconds(d.spec.seconds);
            if (have + 0.05 < d.spec.seconds) {
                const QString filling = tr("Filling: %1 of %2").arg(formatElapsed(have), durationShort(d.spec.seconds));
                note = note.isEmpty() ? filling : note + QStringLiteral(" · ") + filling;
            }
        }
        tiles_[i]->setReading(formatDb(v), unit, note,
                              levels_.overloadRecently(mic->slot, kOverloadBlocks) ? tr("Overload") : QString());
        QString compareText;
        if (compare_ && compareMode_ != CompareMode::AB) {
            const QString muted = theme::color::muted.name();
            if (!then || !std::isfinite(then->value))
                compareText = QStringLiteral("<span style=\"color:%1\">%2</span>").arg(muted, tr("Not in the snapshot"));
            else if (compareMode_ == CompareMode::Overlay || !std::isfinite(v) || then->unit != unit)
                compareText = QStringLiteral("<span style=\"color:%1\">%2</span> <b>%3</b> "
                                             "<span style=\"color:%1\">%4</span>")
                                  .arg(muted, tr("Snapshot"), formatDb(then->value), then->unit);
            else
                compareText = QStringLiteral("<span style=\"color:%1\">%2</span> <b>%3%4 dB</b>")
                                  .arg(muted, tr("Difference from the snapshot"), v - then->value >= 0 ? QStringLiteral("+") : QString(),
                                       QString::number(v - then->value, 'f', 1));
        }
        tiles_[i]->setCompareText(compareText);
        double mx = levels_.value(mic->slot, {LevelKind::FastMax, d.spec.weighting, 0});
        if (cal && std::isfinite(mx))
            mx += mic->channel.splOffsetDb;
        tiles_[i]->setLevel(v, cal ? 30.0 : -100.0, cal ? 130.0 : 0.0,
                            d.spec.kind == LevelKind::Fast || d.spec.kind == LevelKind::Slow || d.spec.kind == LevelKind::Leq
                                ? tr("Max %1").arg(formatDb(mx))
                                : QString());
    }
}

QList<SnapshotReading> SplPanel::readings() const
{
    QList<SnapshotReading> out;
    for (const MeterDef &d : meters_) {
        const Mic *mic = micFor(d.input);
        if (!mic)
            continue;
        const bool cal = mic->channel.splCalibrated();
        double v = levels_.value(mic->slot, d.spec);
        if (cal && std::isfinite(v))
            v += mic->channel.splOffsetDb;
        SnapshotReading r;
        r.key = mic->channel.name + QLatin1Char('|') + levelIndex(d.spec);
        r.label = mic->channel.name + QStringLiteral("  L") + levelIndex(d.spec);
        r.value = v;
        r.unit = cal ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
        out.append(r);
    }
    return out;
}

void SplPanel::setCompare(const Snapshot *snapshot, CompareMode mode, bool showB)
{
    compare_ = snapshot;
    compareMode_ = mode;
    compareB_ = showB;
    updateTiles();
}

QJsonObject SplPanel::webState() const
{
    QJsonArray meters;
    for (const MeterDef &d : meters_) {
        const Mic *mic = micFor(d.input);
        if (!mic)
            continue;
        const bool cal = mic->channel.splCalibrated();
        double v = levels_.value(mic->slot, d.spec);
        if (cal && std::isfinite(v))
            v += mic->channel.splOffsetDb;
        meters << QJsonObject{{QStringLiteral("input"), mic->channel.name},
                              {QStringLiteral("color"), mic->channel.shownColor().name()},
                              {QStringLiteral("index"), levelIndex(d.spec)},
                              {QStringLiteral("value"), std::isfinite(v) ? QJsonValue(std::round(v * 10.0) / 10.0) : QJsonValue()},
                              {QStringLiteral("unit"), cal ? QStringLiteral("dB SPL") : QStringLiteral("dBFS")},
                              {QStringLiteral("note"), cal ? QString() : tr("SPL not calibrated")},
                              {QStringLiteral("overload"), levels_.overloadRecently(mic->slot, kOverloadBlocks)}};
    }
    return QJsonObject{{QStringLiteral("elapsed"), mics_.isEmpty() ? QString() : formatElapsed(levels_.elapsedSeconds())},
                       {QStringLiteral("meters"), meters}};
}

void SplPanel::updateGraph()
{
    updateTrend(false);
    // The graph chosen with the tabs (also while the sound level screen is not shown).
    fillGraphs(!history_->isHidden() ? history_ : nullptr, !bandView_->isHidden() ? bandView_ : nullptr,
               historyCorner_, bandsCorner_);
}

void SplPanel::fillGraphs(LevelHistoryView *history, SpectrumView *bandView, QWidget *historyHelp, QWidget *bandsHelp) const
{
    const bool spl = splScale();
    const float top = spl ? 130.0f : 0.0f;
    const float bottom = spl ? 20.0f : -100.0f;
    const auto w = static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
    const QString unit = spl ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    const QString wl = weightingLetter(w);
    if (history) {
        history->setRange(bottom, top);
        history->setTitle(tr("Level over time: L%1F  (%2)").arg(wl, unit), historyHelp);
        QList<LevelHistoryView::Series> series;
        const int span = spanCombo_->currentData().toInt();
        const std::size_t n = std::min<std::size_t>(levels_.historySize(), static_cast<std::size_t>(span) * 10);
        for (const auto &m : mics_) {
            if (spl != m.channel.splCalibrated())
                continue;
            LevelHistoryView::Series s;
            s.color = m.channel.shownColor();
            s.db.resize(n);
            const float off = spl ? static_cast<float>(m.channel.splOffsetDb) : 0.0f;
            for (std::size_t i = 0; i < n; ++i)
                s.db[i] = levels_.history(m.slot, w, n - 1 - i) + off;
            series.append(s);
        }
        history->setSeries(series);
    }
    if (bandView) {
        bandView->setLevelRange(bottom, top);
        bandView->setTitle((bandCombo_->currentData().toInt() == 3 ? tr("1/3 octave bands: %1-weighted  (%2)")
                                                                    : tr("Octave bands: %1-weighted  (%2)"))
                               .arg(wl, unit),
                           bandsHelp);
        bandView->setUnit(unit);
        QList<SpectrumView::Trace> traces;
        std::vector<double> ms;
        for (const auto &m : mics_) {
            if (bands_.slotCount() <= m.slot || bands_.analyzer(m.slot).averagedFrames() == 0)
                continue;
            bands_.meanSquare(m.slot, bandWeights_[static_cast<std::size_t>(m.slot)], ms);
            SpectrumView::Trace t;
            t.name = m.channel.name;
            t.color = m.channel.shownColor();
            t.bands = true;
            mapper_.levelsDb(ms, t.db);
            t.weight = mapper_.resolved();  // bands finer than the FFT resolution: faint
            for (const auto &b : mapper_.bands()) {
                t.hz.push_back(static_cast<float>(b.centerHz));
                t.lo.push_back(static_cast<float>(b.lowHz));
                t.hi.push_back(static_cast<float>(b.highHz));
            }
            traces.append(t);
        }
        bandView->setTraces(traces);
    }
}

ReportTable SplPanel::trendTable() const
{
    ReportTable t;
    t.title = tr("Long trend: statistics over the last %1 (%2)").arg(formatElapsed(trendSeconds_), trendUnit_);
    t.rows << QStringList{tr("Input"), QStringLiteral("L%1eq").arg(trendWeighting_), tr("Max"), QStringLiteral("L10"),
                          QStringLiteral("L50"), QStringLiteral("L90")};
    for (const TrendStat &s : trendStats_)
        t.rows << QStringList{s.name, reportNumber(s.leq, 1), reportNumber(s.max, 1), reportNumber(s.l10, 1),
                              reportNumber(s.l50, 1), reportNumber(s.l90, 1)};
    t.notes << tr("From the 1 s values of the long trend. L10, L50, L90: the level exceeded 10, 50 and 90 % of the "
                  "time. Max: the highest Fast level.");
    return t;
}

bool SplPanel::hasResult() const { return !mics_.isEmpty() && levels_.elapsedSeconds() > 0; }

ReportSection SplPanel::reportSection() const
{
    ReportSection r;
    r.kind = ReportKind::SoundLevel;
    r.title = tr("Sound level");
    r.lines << tr("Measuring time: %1 (since the last reset)").arg(formatElapsed(levels_.elapsedSeconds()));
    QStringList over;
    for (const auto &m : mics_)
        if (levels_.overloadSinceReset(m.slot))
            over << m.channel.name;
    r.lines << (over.isEmpty() ? tr("Overload: none") : tr("Overload during this measurement: %1").arg(over.join(QStringLiteral(", "))));
    if (recording_)
        r.lines << tr("A sound level log is being recorded (interval %1).").arg(intervalCombo_->currentText());
    for (const auto &m : mics_)
        r.lines << tr("%1: %2").arg(m.channel.name, m.channel.splCalibrated()
                                                         ? tr("dB SPL (calibration %1 dB at 0 dBFS)").arg(m.channel.splOffsetDb, 0, 'f', 2)
                                                         : tr("dBFS (SPL not calibrated)"));

    // What the numbers say: when they are from, then per mic.
    r.findings << AssessmentText::splPeriod(levels_.elapsedSeconds());
    for (const auto &m : mics_) {
        auto level = [&](LevelKind kind, dsp::Weighting w) {
            LevelSpec spec;
            spec.kind = kind;
            spec.weighting = w;
            double v = levels_.value(m.slot, spec);
            if (m.channel.splCalibrated() && std::isfinite(v))
                v += m.channel.splOffsetDb;
            return v;
        };
        AssessmentText::SplReadings sr;
        sr.name = m.channel.name;
        sr.overload = levels_.overloadSinceReset(m.slot);
        sr.calibrated = m.channel.splCalibrated();
        sr.seconds = levels_.elapsedSeconds();
        sr.laeq = level(LevelKind::Leq, dsp::Weighting::A);
        sr.lceq = level(LevelKind::Leq, dsp::Weighting::C);
        sr.lcpeak = level(LevelKind::Peak, dsp::Weighting::C);
        r.findings << AssessmentText::spl(sr);
    }

    auto reading = [&](const Mic &m, const LevelSpec &spec) {
        double v = levels_.value(m.slot, spec);
        if (m.channel.splCalibrated() && std::isfinite(v))
            v += m.channel.splOffsetDb;
        return std::isfinite(v) ? QString::number(v, 'f', 1) : QStringLiteral("—");
    };
    // Every reading of every mic.
    ReportTable all;
    all.title = tr("All readings");
    QStringList heads{tr("Reading")};
    for (const auto &m : mics_)
        heads << m.channel.name;
    all.rows << heads;
    const std::pair<LevelKind, const char *> kinds[] = {
        {LevelKind::Fast, "F"}, {LevelKind::Slow, "S"}, {LevelKind::Leq, "eq"},
        {LevelKind::FastMax, "Fmax"}, {LevelKind::FastMin, "Fmin"}, {LevelKind::Peak, "peak"}};
    for (const dsp::Weighting w : {dsp::Weighting::A, dsp::Weighting::C, dsp::Weighting::Z})
        for (const auto &[kind, suffix] : kinds) {
            LevelSpec spec;
            spec.kind = kind;
            spec.weighting = w;
            QStringList row{QStringLiteral("L%1%2 · %3").arg(weightingLetter(w), QLatin1String(suffix), levelDescription(spec))};
            for (const auto &m : mics_)
                row << reading(m, spec);
            all.rows << row;
        }
    all.notes << tr("F = Fast, S = Slow: the value at the time of the report. eq, max, min and peak: since the last reset.");
    r.tables << all;

    // The meters as arranged on the screen (with their own Leq times).
    ReportTable shown;
    shown.title = tr("Meters on the screen");
    shown.rows << QStringList{tr("Input"), tr("Reading"), tr("Value")};
    for (const MeterDef &d : meters_) {
        const Mic *mic = micFor(d.input);
        shown.rows << QStringList{mic ? mic->channel.name : tr("Input %1").arg(d.input + 1), levelDescription(d.spec),
                                  mic ? reading(*mic, d.spec) : QStringLiteral("—")};
    }
    if (shown.rows.size() > 1)
        r.tables << shown;

    {
        // Copies of the two graphs (also the one not shown now).
        LevelHistoryView history(nullptr);
        history.setSpan(spanCombo_->currentData().toInt());
        SpectrumView bands(nullptr);
        bands.setBarsForBands(true);
        bands.setFrequencyRange(20.0, std::min(20000.0, sampleRate_ / 2.0));
        bands.setValueStep(10.0f);
        fillGraphs(&history, &bands, nullptr, nullptr);
        if (trendSpanCombo_ && levels_.longHistorySize() > 0) {
            LevelHistoryView trend(nullptr);
            const_cast<SplPanel *>(this)->updateTrend(true, &trend);
            r.pictures << ReportPicture{tr("Long trend"), renderGraph(&trend, QSize(1400, 420))};
            r.tables << trendTable();
        }
        r.pictures << ReportPicture{tr("Level over time"), renderGraph(&history, QSize(1400, 420))};
        r.pictures << ReportPicture{tr("Band levels"), renderGraph(&bands, QSize(1400, 460))};
    }

    // Band levels of every mic (weighting of the band graph, Slow averaging).
    if (bands_.slotCount() > 0) {
        const auto w = static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
        const bool spl = splScale();
        const QString unit = spl ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
        const std::size_t fft = bands_.config().fftSize;
        const std::size_t bins = fft / 2 + 1;
        const double binHz = sampleRate_ / static_cast<double>(fft);
        std::vector<std::vector<double>> power;
        QStringList bh{tr("Band (Hz)")};
        std::vector<double> ms;
        for (const auto &m : mics_) {
            if (bands_.slotCount() <= m.slot || bands_.analyzer(m.slot).averagedFrames() == 0)
                continue;
            bands_.meanSquare(m.slot, bandWeights_[static_cast<std::size_t>(m.slot)], ms);
            power.push_back(ms);
            bh << m.channel.name;
        }
        if (!power.empty())
            for (int frac : {1, 3}) {
                dsp::BandMapper mapper;
                mapper.setup(dsp::makeBands(frac, 20.0, std::min(20000.0, sampleRate_ / 2.0)), bins, binHz);
                ReportTable t;
                t.title = (frac == 1 ? tr("Octave band levels, %1-weighted (%2)") : tr("1/3 octave band levels, %1-weighted (%2)"))
                              .arg(weightingLetter(w), unit);
                t.rows << bh;
                std::vector<std::vector<float>> levels(power.size());
                for (std::size_t i = 0; i < power.size(); ++i)
                    mapper.levelsDb(power[i], levels[i]);
                for (std::size_t b = 0; b < mapper.bands().size(); ++b) {
                    QStringList row{QString::fromStdString(dsp::nominalLabel(mapper.bands()[b].centerHz))};
                    for (const auto &l : levels)
                        row << (l[b] > -300 ? reportNumber(l[b], 1) : QStringLiteral("—"));
                    t.rows << row;
                }
                t.notes << tr("Band levels with Slow averaging, at the time of the report.");
                r.tables << t;
            }
    }
    return r;
}

void SplPanel::updateTrend(bool force, LevelHistoryView *into)
{
    LevelHistoryView *view = into ? into : trend_;
    if (!into) {
        if (!trend_ || trend_->isHidden())
            return;
        // Redrawn once a second (when a new second is in the long history).
        if (!force && levels_.longSecondsTotal() == trendDrawnSeconds_)
            return;
        trendDrawnSeconds_ = levels_.longSecondsTotal();
    }
    const bool spl = splScale();
    const float top = spl ? 130.0f : 0.0f;
    const float bottom = spl ? 20.0f : -100.0f;
    const auto w = static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
    const QString unit = spl ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    const QString wl = weightingLetter(w);
    const int span = trendSpanCombo_->currentData().toInt();
    const int step = span <= 3600 ? 10 : 60;  // seconds per value
    const std::size_t n = std::min(levels_.longHistorySize(), static_cast<std::size_t>(span));
    view->setSpan(span);
    view->setRange(bottom, top);
    view->setTitle(tr("Long trend: L%1eq per %2  (%3)").arg(wl, durationShort(step), unit),
                   into ? nullptr : trendCorner_);
    view->setEmptyText(tr("The long trend starts after the first seconds of measuring."));
    QList<LevelHistoryView::Series> series;
    QStringList stats;
    trendStats_.clear();
    trendSeconds_ = static_cast<double>(n);
    trendWeighting_ = wl;
    trendUnit_ = unit;
    for (const auto &m : mics_) {
        if (spl != m.channel.splCalibrated())
            continue;
        const float off = spl ? static_cast<float>(m.channel.splOffsetDb) : 0.0f;
        LevelHistoryView::Series s;
        s.color = m.channel.shownColor();
        s.stepSeconds = step;
        // Oldest first, in groups of `step` seconds ending at the newest second.
        const std::size_t groups = (n + static_cast<std::size_t>(step) - 1) / static_cast<std::size_t>(step);
        s.db.resize(groups);
        std::vector<float> values;
        values.reserve(n);
        double energy = 0.0;
        float mx = -1e9f;
        for (std::size_t g = 0; g < groups; ++g) {
            const std::size_t newestAge = (groups - 1 - g) * static_cast<std::size_t>(step);
            double sum = 0.0;
            int count = 0;
            for (int k = 0; k < step; ++k) {
                const std::size_t age = newestAge + static_cast<std::size_t>(k);
                if (age >= n)
                    break;
                const float v = levels_.longLeq(m.slot, w, age);
                if (!std::isfinite(v))
                    continue;
                sum += std::pow(10.0, v / 10.0);
                ++count;
                values.push_back(v + off);
                mx = std::max(mx, levels_.longMax(m.slot, w, age) + off);
            }
            energy += sum;
            s.db[g] = count > 0 ? static_cast<float>(10.0 * std::log10(sum / count)) + off : NAN;
        }
        series.append(s);
        if (values.empty())
            continue;
        // Statistics over the time shown: L10, L50, L90 from the 1 s values.
        std::sort(values.begin(), values.end());
        auto exceeded = [&](double percent) {  // the level exceeded `percent` % of the time
            const double q = 1.0 - percent / 100.0;
            const std::size_t k = std::min(values.size() - 1, static_cast<std::size_t>(q * static_cast<double>(values.size() - 1) + 0.5));
            return values[k];
        };
        const double leq = 10.0 * std::log10(energy / static_cast<double>(values.size())) + off;
        trendStats_ << TrendStat{m.channel.name, leq, mx, exceeded(10), exceeded(50), exceeded(90)};
        stats << QStringLiteral("<span style=\"color:%1\">●</span>&nbsp;<b>%2</b>&nbsp;&nbsp; %3")
                     .arg(s.color.name(), m.channel.name.toHtmlEscaped(),
                          tr("L%1eq <b>%2</b> &nbsp; Max <b>%3</b> &nbsp; L10 <b>%4</b> &nbsp; L50 <b>%5</b> &nbsp; L90 <b>%6</b>")
                              .arg(wl, formatDb(leq), formatDb(mx), formatDb(exceeded(10)), formatDb(exceeded(50)),
                                   formatDb(exceeded(90))));
    }
    view->setSeries(series);
    if (into)
        return;
    statsLabel_->setText(stats.isEmpty() ? tr("Statistics of the long trend appear after the first seconds of measuring.")
                                         : tr("Over the last %1 (%2):").arg(formatElapsed(static_cast<double>(n)), unit) +
                                               QStringLiteral("<br>") + stats.join(QStringLiteral("<br>")));
}

void SplPanel::showMetersInWindow()
{
    if (!metersWindow_->isDetached())
        metersWindow_->detach();
    else if (QWidget *w = scroll_->window()) {
        w->raise();
        w->activateWindow();
    }
}

void SplPanel::applyFold(bool resizeSplitter)
{
    const bool open = detailsButton_->isChecked();
    detailsButton_->setText(open ? tr("▴ Details") : tr("▾ Details"));
    theme::fitText(detailsButton_, 32);
    for (MeterTile *t : tiles_)
        t->setCompact(!open);
    laidOutColumns_ = 0;
    layoutTiles();
    if (!resizeSplitter)
        return;
    // Folded: the meters take only the room of their lines; the graphs get the rest.
    QTimer::singleShot(0, this, [this, open] {
        grid_->layout()->activate();
        const QList<int> sizes = splitter_->sizes();
        if (sizes.size() < 2)
            return;
        const int total = sizes[0] + sizes[1];
        // Folded: the height of the rows of tiles (the grid knows it once laid out).
        int folded = 0;
        for (MeterTile *t : tiles_)
            folded = std::max(folded, t->geometry().bottom());
        const int want = open ? total * 2 / 5 : std::min(total / 2, std::max(folded, grid_->sizeHint().height()) + 8);
        splitter_->setSizes({std::max(want, scroll_->minimumHeight()), total - std::max(want, scroll_->minimumHeight())});
    });
}

}  // namespace ap::app
