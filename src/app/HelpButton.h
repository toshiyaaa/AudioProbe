// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - small "?" button next to a caption. A click shows what the
// item means and how to use it, in a bubble below the button.
#pragma once

#include "app/HelpTexts.h"

#include <QString>
#include <QToolButton>

class QLabel;

namespace ap::app {

class HelpButton : public QToolButton {
    Q_OBJECT
public:
    explicit HelpButton(HelpTopic topic, QWidget *parent = nullptr);
    HelpTopic topic() const { return topic_; }
    void setTopic(HelpTopic topic);

protected:
    void changeEvent(QEvent *event) override;

private:
    void showBubble();
    void updateTip();

    HelpTopic topic_;
};

// A caption with a "?" after it (help may be nullptr: caption only).
QWidget *captionRow(QWidget *parent, QLabel *caption, HelpButton *help);
// "Label ? [control]" in one row (help may be nullptr).
QWidget *inlineField(QWidget *parent, QLabel *label, HelpButton *help, QWidget *control);

}  // namespace ap::app
