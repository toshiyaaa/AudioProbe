// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - layout that wraps a row of controls onto more lines when narrow.
#pragma once

#include <QLayout>
#include <QList>

namespace ap::app {

// Places widgets left to right and continues on a new line when the width is
// not enough, so a row of controls is never squeezed or cut. Items in a line
// are centred vertically. Hidden widgets take no space.
class FlowLayout : public QLayout {
public:
    explicit FlowLayout(QWidget *parent = nullptr, int hSpacing = 14, int vSpacing = 8);
    ~FlowLayout() override;

    void addItem(QLayoutItem *item) override;
    int count() const override;
    QLayoutItem *itemAt(int index) const override;
    QLayoutItem *takeAt(int index) override;
    Qt::Orientations expandingDirections() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    QSize minimumSize() const override;
    QSize sizeHint() const override;
    void setGeometry(const QRect &rect) override;

private:
    int arrange(const QRect &rect, bool apply) const;

    QList<QLayoutItem *> items_;
    int hSpacing_;
    int vSpacing_;
};

}  // namespace ap::app
