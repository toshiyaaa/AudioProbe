// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the snapshot controls: a button (with its menu) for the row of
// tabs, and a bar shown while comparing (how to compare, A/B, restoring the
// settings, ending the comparison).
#pragma once

#include "app/Snapshot.h"

#include <QFrame>

class QButtonGroup;
class QLabel;
class QPushButton;

namespace ap::app {

class HelpButton;

class SnapshotBar : public QFrame {
    Q_OBJECT
public:
    SnapshotBar(SnapshotStore *store, QWidget *parent);

    // The "Snapshots" button and its "?" (to place in the row of tabs).
    QWidget *menuButton() const { return buttonRow_; }
    bool comparing() const { return !current_.id.isEmpty(); }
    // Starts the comparison kept before the window was built again (after
    // restoring a snapshot's settings), if any.
    void restoreAfterRebuild();
    // Remember the comparison through the next rebuild.
    void keepThroughRebuild() const;

signals:
    // snapshot: nullptr when not comparing. It stays valid until the next signal.
    void compareChanged(const ap::app::Snapshot *snapshot, ap::app::CompareMode mode, bool showB);
    void takeRequested();
    void restoreRequested(const ap::app::Snapshot &snapshot);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void rebuildMenu();
    void startCompare(const QString &id);
    void stopCompare();
    void storeChanged();
    void emitState();
    void manage();

    SnapshotStore *store_;
    Snapshot current_;  // a copy: the store's list may change while comparing
    CompareMode mode_ = CompareMode::Overlay;
    bool showB_ = false;

    QWidget *buttonRow_;
    QPushButton *button_;
    QLabel *title_;
    QPushButton *overlay_, *difference_, *ab_;
    QButtonGroup *modes_;
    QWidget *abRow_;
    QPushButton *aButton_, *bButton_;
    QPushButton *restoreButton_, *stopButton_;
};

}  // namespace ap::app
