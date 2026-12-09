// SPDX-License-Identifier: GPL-3.0-only
#include "app/HelpButton.h"

#include "app/Theme.h"

#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QTimer>
#include <QPointer>
#include <QMouseEvent>
#include <QEvent>
#include <QScreen>
#include <QScrollArea>
#include <QVBoxLayout>

#include <algorithm>

namespace ap::app {

HelpButton::HelpButton(HelpTopic topic, QWidget *parent) : QToolButton(parent), topic_(topic)
{
    setObjectName(QStringLiteral("help"));
    setText(QStringLiteral("?"));
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::TabFocus);
    setFixedSize(20, 20);
    connect(this, &QToolButton::clicked, this, &HelpButton::showBubble);
    updateTip();
}

void HelpButton::setTopic(HelpTopic topic)
{
    topic_ = topic;
    updateTip();
}

void HelpButton::updateTip()
{
    const QString title = helpContent(topic_).title;
    setToolTip(title);
    setAccessibleName(title);
}

void HelpButton::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        updateTip();
    QToolButton::changeEvent(event);
}

namespace {
// The explanation bubble: an opaque rounded card with a coloured edge,
// painted here so that it never shows the window behind it.
class Bubble : public QWidget {
public:
    static constexpr int kWidth = 520;
    // maxHeight: the room on the screen for the whole bubble.
    Bubble(QWidget *owner, const QString &titleText, const QString &bodyText, int maxHeight)
        : QWidget(owner, Qt::Popup)
    {
        setAttribute(Qt::WA_DeleteOnClose);
        setAttribute(Qt::WA_TranslucentBackground);  // only for the rounded corners
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(22, 18, 22, 20);
        v->setSpacing(10);
        auto *title = new QLabel(titleText, this);
        QFont tf = title->font();
        tf.setBold(true);
        tf.setPointSizeF(tf.pointSizeF() * 1.15);
        title->setFont(tf);
        title->setStyleSheet(QStringLiteral("color: %1; background: transparent;").arg(theme::color::accent.name()));
        auto *line = new QFrame(this);
        line->setFixedHeight(1);
        line->setStyleSheet(QStringLiteral("background: %1;").arg(theme::color::border.name()));
        auto *body = new QLabel;
        body->setTextFormat(Qt::RichText);
        body->setWordWrap(true);
        body->setFixedWidth(kWidth);
        body->setStyleSheet(QStringLiteral("color: #ffffff; background: transparent;"));
        // A little more space between lines for reading.
        body->setText(QStringLiteral("<div style=\"line-height: 145%;\">") + bodyText + QStringLiteral("</div>"));
        v->addWidget(title);
        v->addWidget(line);
        // Long explanations scroll inside the room on the screen (never cut off).
        auto *scroll = new QScrollArea(this);
        scroll->setWidget(body);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setStyleSheet(QStringLiteral("QScrollArea, QScrollArea > QWidget > QWidget { background: transparent; }"));
        // The height of wrapped text at this width (sizeHint() does not know the width).
        const int textH = body->heightForWidth(kWidth);
        body->setFixedHeight(textH);
        const int chrome = 18 + 20 + 10 * 2 + title->sizeHint().height() + 1;  // margins, spacing, title, line
        const int room = std::max(160, maxHeight - chrome);
        scroll->setFixedSize(kWidth + 18, std::min(textH + 4, room));
        v->addWidget(scroll);
        adjustSize();
    }

protected:
    // A click outside closes the bubble. If that click was on another "?"
    // (or this one's neighbours), it opens that explanation at once instead
    // of being used up by closing.
    void mousePressEvent(QMouseEvent *event) override
    {
        if (rect().contains(event->position().toPoint())) {
            QWidget::mousePressEvent(event);
            return;
        }
        QPointer<HelpButton> target;
        if (QWidget *top = parentWidget() ? parentWidget()->window() : nullptr) {
            const QPoint at = top->mapFromGlobal(event->globalPosition().toPoint());
            for (QWidget *w = top->childAt(at); w; w = w->parentWidget())
                if (auto *hb = qobject_cast<HelpButton *>(w)) {
                    target = hb;
                    break;
                }
        }
        close();
        if (target && target != parentWidget())
            QTimer::singleShot(0, target, [target] {
                if (target)
                    target->click();
            });
    }

    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(rect()).adjusted(1, 1, -1, -1);
        p.setPen(QPen(theme::color::accent, 1.5));
        p.setBrush(QColor(0x23, 0x28, 0x35));  // opaque, a step lighter than the cards
        p.drawRoundedRect(r, 14, 14);
    }
};
}  // namespace

void HelpButton::showBubble()
{
    const HelpContent help = helpContent(topic_);
    // Below the button, or above it when there is more room there; the bubble
    // gets only the room on that side and scrolls inside it.
    QRect area(0, 0, 1280, 800);
    if (const QScreen *screen = this->screen())
        area = screen->availableGeometry();
    const int top = mapToGlobal(QPoint(0, 0)).y();
    const int bottom = mapToGlobal(QPoint(0, height())).y();
    const int below = area.bottom() - 8 - (bottom + 6);
    const int above = (top - 6) - (area.top() + 8);
    const bool down = below >= 360 || below >= above;
    auto *bubble = new Bubble(this, help.title, help.body, down ? below : above);

    QPoint pos(mapToGlobal(QPoint(0, 0)).x(), down ? bottom + 6 : top - 6 - bubble->height());
    pos.setX(std::clamp(pos.x(), area.left() + 8, std::max(area.left() + 8, area.right() - bubble->width() - 8)));
    pos.setY(std::clamp(pos.y(), area.top() + 8, std::max(area.top() + 8, area.bottom() - bubble->height() - 8)));
    bubble->move(pos);
    bubble->show();
}

QWidget *captionRow(QWidget *parent, QLabel *caption, HelpButton *help)
{
    auto *row = new QWidget(parent);
    auto *h = new QHBoxLayout(row);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(6);
    caption->setParent(row);
    h->addWidget(caption);
    if (help) {
        help->setParent(row);
        h->addWidget(help, 0, Qt::AlignVCenter);
    }
    h->addStretch(1);
    return row;
}

QWidget *inlineField(QWidget *parent, QLabel *label, HelpButton *help, QWidget *control)
{
    auto *row = new QWidget(parent);
    auto *h = new QHBoxLayout(row);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(6);
    label->setParent(row);
    h->addWidget(label);
    if (help) {
        help->setParent(row);
        h->addWidget(help, 0, Qt::AlignVCenter);
    }
    h->addSpacing(4);
    control->setParent(row);
    h->addWidget(control);
    return row;
}

}  // namespace ap::app
