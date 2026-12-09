// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - choose what to measure: the main window then sets itself up
// for it (measurement tab, signal, settings).
#pragma once

#include <QDialog>

namespace ap::app {

enum class Purpose { None = -1, Speaker = 0, Delay = 1, Room = 2, SoundLevel = 3 };

class PurposeDialog : public QDialog {
    Q_OBJECT
public:
    explicit PurposeDialog(QWidget *parent = nullptr);
    Purpose chosen() const { return chosen_; }

private:
    Purpose chosen_ = Purpose::None;
};

}  // namespace ap::app
