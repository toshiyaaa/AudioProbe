// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the microphones: register, edit, import/export, and set the
// frequency response (calibration file, traced data sheet graph, or the
// specifications).
#pragma once

#include "app/MicProfile.h"

#include <QDialog>

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

namespace ap::app {

class HelpButton;
class SpectrumView;

class MicDialog : public QDialog {
    Q_OBJECT
public:
    explicit MicDialog(MicLibrary *library, QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void rebuildList();
    void select(const QString &id);
    void showProfile(const MicProfile &mic);
    MicProfile profileFromForm() const;
    bool confirmLeave();  // unsaved changes: save, discard or stay
    bool save();
    void markDirty();
    void updatePreview();
    void newMic();
    void removeMic();
    void importProfile();
    void exportProfile();
    void importCalibrationFile();
    void traceResponse();
    void responseFromSpecs();
    void retranslateUi();

    MicLibrary *library_ = nullptr;
    QString currentId_;   // empty = new, not saved yet
    bool hasCurrent_ = false;
    bool dirty_ = false;
    bool loading_ = false;
    std::vector<dsp::CorrectionPoint> response_;
    MicProfile base_;     // the profile being edited (keeps unknown fields)

    QListWidget *list_ = nullptr;
    QPushButton *newButton_ = nullptr, *importButton_ = nullptr, *exportButton_ = nullptr, *removeButton_ = nullptr;
    QLabel *listTitle_ = nullptr;
    HelpButton *listHelp_ = nullptr;
    QWidget *form_ = nullptr;
    QLabel *emptyHint_ = nullptr;
    // Information.
    QLabel *infoTitle_ = nullptr;
    QLabel *nameLabel_ = nullptr, *makerLabel_ = nullptr, *modelLabel_ = nullptr, *serialLabel_ = nullptr;
    QLineEdit *name_ = nullptr, *maker_ = nullptr, *model_ = nullptr, *serial_ = nullptr;
    // Specifications.
    QLabel *specTitle_ = nullptr;
    HelpButton *specHelp_ = nullptr;
    QLabel *typeLabel_ = nullptr, *patternLabel_ = nullptr, *rangeLabel_ = nullptr, *toleranceLabel_ = nullptr,
           *sensitivityLabel_ = nullptr, *presenceLabel_ = nullptr;
    QComboBox *type_ = nullptr, *pattern_ = nullptr, *sensitivityUnit_ = nullptr;
    QLineEdit *lowHz_ = nullptr, *highHz_ = nullptr, *tolerance_ = nullptr, *sensitivity_ = nullptr,
              *presenceHz_ = nullptr, *presenceDb_ = nullptr;
    QLabel *rangeDash_ = nullptr, *rangeUnit_ = nullptr, *toleranceUnit_ = nullptr, *presenceAt_ = nullptr,
           *presenceUnit_ = nullptr;
    QPushButton *fromSpecButton_ = nullptr;
    // Response.
    QLabel *responseTitle_ = nullptr;
    HelpButton *responseHelp_ = nullptr;
    QPushButton *calFileButton_ = nullptr, *traceButton_ = nullptr;
    SpectrumView *preview_ = nullptr;
    QLabel *methodLabel_ = nullptr, *dateLabel_ = nullptr, *sourceLabel_ = nullptr;
    QComboBox *method_ = nullptr;
    QLabel *remindLabel_ = nullptr;
    QComboBox *remind_ = nullptr;
    QDateEdit *date_ = nullptr;
    QLineEdit *source_ = nullptr;
    HelpButton *methodHelp_ = nullptr;
    QPushButton *saveButton_ = nullptr, *closeButton_ = nullptr;
};

}  // namespace ap::app
