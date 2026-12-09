// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - layout that wraps a row of controls onto more lines when narrow.
#include "app/FlowLayout.h"

#include <QWidget>
#include <algorithm>

namespace ap::app {

namespace {
// The size an item wants now (a group of widgets that grew later, e.g. a
// button added or a longer text, is not missed).
QSize hintOf(const QLayoutItem *item)
{
    if (QWidget *w = item->widget())
        return w->sizeHint().expandedTo(w->minimumSizeHint()).expandedTo(w->minimumSize()).boundedTo(w->maximumSize());
    return item->sizeHint();
}
}  // namespace

FlowLayout::FlowLayout(QWidget *parent, int hSpacing, int vSpacing)
    : QLayout(parent), hSpacing_(hSpacing), vSpacing_(vSpacing)
{
    setContentsMargins(0, 0, 0, 0);
}

FlowLayout::~FlowLayout()
{
    while (QLayoutItem *item = takeAt(0))
        delete item;
}

void FlowLayout::addItem(QLayoutItem *item) { items_.append(item); }
int FlowLayout::count() const { return static_cast<int>(items_.size()); }
QLayoutItem *FlowLayout::itemAt(int index) const { return index >= 0 && index < items_.size() ? items_[index] : nullptr; }
QLayoutItem *FlowLayout::takeAt(int index)
{
    return index >= 0 && index < items_.size() ? items_.takeAt(index) : nullptr;
}
Qt::Orientations FlowLayout::expandingDirections() const { return {}; }
bool FlowLayout::hasHeightForWidth() const { return true; }
int FlowLayout::heightForWidth(int width) const { return arrange(QRect(0, 0, width, 0), false); }

QSize FlowLayout::minimumSize() const
{
    // As narrow as the widest item: everything else can go on new lines.
    QSize size;
    for (const QLayoutItem *item : items_)
        if (!item->isEmpty())
            size = size.expandedTo(item->minimumSize());
    const QMargins m = contentsMargins();
    return size + QSize(m.left() + m.right(), m.top() + m.bottom());
}

QSize FlowLayout::sizeHint() const
{
    // Everything on one line.
    int w = 0, h = 0, n = 0;
    for (const QLayoutItem *item : items_) {
        if (item->isEmpty())
            continue;
        const QSize s = hintOf(item);
        w += s.width() + (n++ > 0 ? hSpacing_ : 0);
        h = std::max(h, s.height());
    }
    const QMargins m = contentsMargins();
    return QSize(w + m.left() + m.right(), h + m.top() + m.bottom());
}

void FlowLayout::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    const int needed = arrange(rect, true);
    // The height of the lines as wrapped now becomes the widget's least height,
    // so that the layouts around it (which do not ask a height for a width)
    // give it the room of every line and do not squeeze what is below.
    if (QWidget *w = parentWidget(); w && w->layout() == this && w->minimumHeight() != needed)
        w->setMinimumHeight(needed);
}

int FlowLayout::arrange(const QRect &rect, bool apply) const
{
    const QRect area = rect.marginsRemoved(contentsMargins());
    int y = area.y();
    QList<QLayoutItem *> line;
    int lineWidth = 0, lineHeight = 0;
    auto place = [&] {
        int x = area.x();
        for (QLayoutItem *item : line) {
            const QSize s = hintOf(item);
            if (apply)
                item->setGeometry(QRect(QPoint(x, y + (lineHeight - s.height()) / 2), s));
            x += s.width() + hSpacing_;
        }
        y += lineHeight;
        line.clear();
        lineWidth = lineHeight = 0;
    };
    for (QLayoutItem *item : items_) {
        if (item->isEmpty())
            continue;
        const QSize s = hintOf(item);
        if (!line.isEmpty() && lineWidth + hSpacing_ + s.width() > area.width()) {
            place();
            y += vSpacing_;
        }
        lineWidth += (line.isEmpty() ? 0 : hSpacing_) + s.width();
        lineHeight = std::max(lineHeight, s.height());
        line.append(item);
    }
    if (!line.isEmpty())
        place();
    const QMargins m = contentsMargins();
    return y - rect.y() + m.bottom();
}

}  // namespace ap::app
