// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - one card per input: colour, name, use, level meter, and
// whether its trace is shown in the graphs. The colour is the same one the
// graphs use for that input.
#pragma once

#include <QColor>
#include <QElapsedTimer>
#include <QList>
#include <QString>
#include <QWidget>

class QLabel;
class QPushButton;
class QVBoxLayout;

namespace ap::app {

// Horizontal level meter (peak bar with fall-back, peak hold, clip dot).
class HMeter : public QWidget {
    Q_OBJECT
public:
    static constexpr float kFloorDb = -60.0f;
    explicit HMeter(QWidget *parent = nullptr);
    void setReading(float peak, float rms, bool clipped);
    void clear();
    QSize sizeHint() const override { return {220, 22}; }
    QSize minimumSizeHint() const override { return {140, 22}; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    float shownDb_ = kFloorDb;
    float holdDb_ = kFloorDb;
    qint64 holdUntil_ = 0;
    qint64 clipUntil_ = 0;
    qint64 last_ = 0;
    QElapsedTimer clock_;
};

struct ChannelEntry {
    int input = 0;           // input number, 0-based
    QString name;
    QString role;            // "Measurement mic", empty = none
    QString warning;         // shown in the alert colour, empty = none
    QColor color;
    bool colorEditable = false;  // the dot can be clicked to choose a colour
    bool autoColor = true;       // the colour is the automatic one
    bool showToggle = true;  // has a "show in graph" switch
    bool visible = true;
};

class ChannelPanel : public QWidget {
    Q_OBJECT
public:
    explicit ChannelPanel(QWidget *parent = nullptr);

    void setEntries(const QList<ChannelEntry> &entries);
    int count() const { return cards_.size(); }
    void setReading(int index, float peak, float rms, bool clipped);
    void clearReadings();
    void setEmptyText(const QString &text);

    // Extra card for the average of all measurement mics (no meter).
    void setAverageCard(bool exists, bool visible, const QColor &color);

signals:
    void visibilityChanged(int input, bool visible);
    // A colour was chosen for an input (invalid: automatic).
    void colorChosen(int input, const QColor &color);
    void averageVisibilityChanged(bool visible);

protected:
    void changeEvent(QEvent *event) override;

private:
    struct Card {
        QWidget *frame = nullptr;
        QPushButton *show = nullptr;
        HMeter *meter = nullptr;
    };
    QWidget *makeCard(const QString &name, const QString &role, const QColor &color, bool showToggle,
                      bool visible, bool withMeter, Card *out, const QString &warning = QString(),
                      QWidget *colorWidget = nullptr);
    void retranslateUi();

    QVBoxLayout *list_ = nullptr;
    QLabel *empty_ = nullptr;
    QList<Card> cards_;
    Card average_;
    QList<QLabel *> roleLabels_;
};

}  // namespace ap::app
