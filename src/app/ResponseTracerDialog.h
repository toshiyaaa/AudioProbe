// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - make or edit a microphone response on an equalizer-like
// editor, optionally by tracing the response graph of a data sheet (a
// picture, e.g. a screenshot). Steps: open the data sheet, put markers A and B on two known
// points of its grid, then trace (automatically, then by hand).
#pragma once

#include "dsp/MicCorrection.h"

#include <QDialog>
#include <QImage>

class QButtonGroup;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSlider;
class QStackedWidget;

namespace ap::app {

class HelpButton;
class ResponseEditor;

class ResponseTracerDialog : public QDialog {
    Q_OBJECT
public:
    explicit ResponseTracerDialog(const std::vector<dsp::CorrectionPoint> &points, QWidget *parent = nullptr);

    std::vector<dsp::CorrectionPoint> points() const;
    // True when a data sheet picture was used.
    bool traced() const { return traced_; }
    // True when the curve was changed here. If not, the response given to the
    // constructor stays as it was (it is not resampled to the editing points).
    bool changed() const { return changed_; }
    QString sourceName() const { return sourceName_; }

private:
    void openSource();
    void loadImage();
    void setStep(int step);
    void updateImage();
    void updateMarkerValues();
    void runAutoTrace();
    void retranslateUi();

    ResponseEditor *editor_ = nullptr;
    QLabel *guide_ = nullptr;
    QPushButton *openButton_ = nullptr;
    QButtonGroup *steps_ = nullptr;
    QPushButton *alignStep_ = nullptr;
    QPushButton *traceStep_ = nullptr;
    QStackedWidget *panels_ = nullptr;
    // Align panel.
    QLabel *aLabel_ = nullptr, *bLabel_ = nullptr;
    QDoubleSpinBox *hzA_ = nullptr, *dbA_ = nullptr, *hzB_ = nullptr, *dbB_ = nullptr;
    QLabel *hzUnitA_ = nullptr, *dbUnitA_ = nullptr, *hzUnitB_ = nullptr, *dbUnitB_ = nullptr;
    QLabel *zoomHint_ = nullptr;
    // Trace panel.
    QPushButton *autoButton_ = nullptr;
    QLabel *resolutionLabel_ = nullptr, *rangeLabel_ = nullptr, *opacityLabel_ = nullptr, *emphasisLabel_ = nullptr;
    QComboBox *resolutionCombo_ = nullptr, *rangeCombo_ = nullptr;
    QSlider *opacity_ = nullptr, *emphasis_ = nullptr;
    QPushButton *normalizeButton_ = nullptr, *flatButton_ = nullptr;
    HelpButton *traceHelp_ = nullptr, *alignHelp_ = nullptr;
    QPushButton *okButton_ = nullptr, *cancelButton_ = nullptr;

    QString path_;
    QImage original_;
    bool traced_ = false;
    bool changed_ = false;
    QString sourceName_;
};

}  // namespace ap::app
