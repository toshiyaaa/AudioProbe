// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - main window.
#pragma once

#include "analysis/LevelAdvisor.h"
#include "app/AudioSettings.h"
#include "app/AutoTimer.h"
#include "app/Report.h"
#include "audio/AudioEngine.h"

#include <QElapsedTimer>
#include <QJsonObject>
#include <QMainWindow>
#include <QPointer>
#include <QVector>

#include <vector>

class QAction;
class QButtonGroup;
class QStackedWidget;
class QScrollArea;
class QActionGroup;
class QFrame;
class QHBoxLayout;
class QLabel;
class QToolButton;
class QMenu;
class QPushButton;
class QTimer;

namespace ap::app {

class GeneratorPanel;
class Language;
class ChannelPanel;
class HelpButton;
class TraceLibrary;
class MicLibrary;
class SplCalibrationDialog;
struct AnalysisChannel;
class TransferPanel;
class RtaPanel;
class SplPanel;
class ImpulsePanel;
class MicCompareDialog;
class TimerDialog;
class RemoteServer;
class WebViewerDialog;

class SnapshotBar;
class SnapshotStore;
struct Snapshot;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(Language *language, QWidget *parent = nullptr);
    ~MainWindow() override;

    // Starts audio with the saved settings, or runs the first-run guide first.
    void startup();
    void runSetupGuide();

signals:
    // A session was opened: the window is built again from the new settings.
    void rebuildRequested();

protected:
    void changeEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    enum class Problem { None, OpenFailed, DeviceNotFound, StreamLost, DifferentDevices };

    void buildUi();
    void retranslateUi();
    void startAudio();
    void stopAudio();
    void openAudioSettings();
    void openMics();
    void openSplCalibration();
    void openMicCompare();
    void choosePurpose();
    void takeSnapshot();
    void restoreSnapshot(const Snapshot &snapshot);
    // Measured channels with their microphone and calibration (from the settings).
    QList<AnalysisChannel> analysisChannels() const;
    void applyCalibration();  // after microphones or calibrations changed
    void tick();
    void updateMeterLabels();
    // A note when the mic's response or the input's SPL calibration is older
    // than the chosen period (empty = none).
    QString recalibrationWarning(int input) const;
    void setMode(int mode);
    void toggleFullScreen();
    void updateFullScreenText();
    void updateSummary();
    void updateMessage();
    void showMessage(int severity, const QString &text, const QString &actionText, int action);
    void runMessageAction();
    void openSession();
    void saveSession();
    void saveScreenshot();
    void saveReport();
    QStringList reportConditions() const;
    QList<ReportSection> currentReportSections(const QList<int> &modes);
    QString modeName() const;
    QString modeName(int mode) const;
    void showAbout();
    void openManual();
    // Timer.
    void openTimer();
    bool startTimerPlan(const TimerPlan &plan, QString *error);
    bool timerCapture(TimerTarget target, int run, const QString &folder, QString *error);
    void updateTimerChip();
    // Web viewer.
    void openWebViewer();
    QJsonObject webState() const;
    QJsonObject webAction(const QString &action);
    void updateWebChip();

    Language *language_;
    ap::audio::AudioEngine engine_;
    AudioConfig config_;
    QList<InputChannel> inputs_;
    QVector<int> meterChannels_;  // meter index -> input channel index

    // Problem tracking.
    Problem problem_ = Problem::None;
    QString problemDetail_;
    QElapsedTimer clock_;
    qint64 startedMs_ = 0;
    QVector<qint64> lastSoundMs_;
    QVector<qint64> lastClipMs_;
    QVector<ap::analysis::LevelAdvisor> advisors_;  // input gain advice, per input
    quint64 lastDropouts_ = 0;
    qint64 lastDropoutMs_ = -1;
    int messageAction_ = 0;

    QTimer *timer_ = nullptr;

    QMenu *fileMenu_ = nullptr;
    QMenu *settingsMenu_ = nullptr;
    QMenu *languageMenu_ = nullptr;
    QMenu *helpMenu_ = nullptr;
    QAction *quitAction_ = nullptr;
    QAction *openSessionAction_ = nullptr;
    QAction *saveSessionAction_ = nullptr;
    QAction *screenshotAction_ = nullptr;
    QAction *reportAction_ = nullptr;
    QAction *audioSettingsAction_ = nullptr;
    QAction *micsAction_ = nullptr;
    QAction *splAction_ = nullptr;
    QAction *compareAction_ = nullptr;
    QPointer<MicCompareDialog> compareDialog_;  // open: the transfer function keeps measuring
    QAction *setupGuideAction_ = nullptr;
    QAction *manualAction_ = nullptr;
    QAction *aboutAction_ = nullptr;
    QMenu *toolsMenu_ = nullptr;
    QAction *timerAction_ = nullptr;
    AutoTimer *autoTimer_ = nullptr;
    QPointer<TimerDialog> timerDialog_;
    QAction *splWindowAction_ = nullptr;
    QAction *arrangeAction_ = nullptr;
    QWidget *tabExtras_ = nullptr;
    class QHBoxLayout *tabRow_ = nullptr, *tabRow2_ = nullptr;
    void placeTabExtras();
    QPushButton *customTab_ = nullptr;
    class CustomPanel *custom_ = nullptr;
    QPushButton *timerChip_ = nullptr;  // in the header while the timer runs
    HelpButton *timerChipHelp_ = nullptr;
    QAction *webAction_ = nullptr;
    RemoteServer *remote_ = nullptr;
    QPointer<WebViewerDialog> webDialog_;
    QByteArray geometryBeforeFullScreen_;
    void leaveFullScreen();
    qint64 lastAutoRestartMs_ = -100000;  // when a driver's reset last restarted the audio
    QPushButton *webChip_ = nullptr;  // in the header while the web viewer is on
    HelpButton *webChipHelp_ = nullptr;
    QActionGroup *languageGroup_ = nullptr;

    QLabel *summaryLabel_ = nullptr;
    QHBoxLayout *generatorSlot_ = nullptr;  // the generator, in the top bar
    QPushButton *audioButton_ = nullptr;
    QToolButton *pauseButton_ = nullptr;
    bool paused_ = false;  // the display is frozen; the measurement goes on
    void setPaused(bool paused);
    void updatePauseText();
    QPushButton *settingsButton_ = nullptr;
    QFrame *messageBar_ = nullptr;
    QLabel *messageLabel_ = nullptr;
    QPushButton *messageButton_ = nullptr;
    QFrame *spectrumBox_ = nullptr;
    QPushButton *spectrumTab_ = nullptr;
    QPushButton *transferTab_ = nullptr;
    QPushButton *splTab_ = nullptr;
    QPushButton *impulseTab_ = nullptr;
    QPushButton *purposeButton_ = nullptr;
    QButtonGroup *modeGroup_ = nullptr;
    QStackedWidget *stack_ = nullptr;
    TransferPanel *transfer_ = nullptr;
    TraceLibrary *library_ = nullptr;
    MicLibrary *mics_ = nullptr;
    SnapshotStore *snapshots_ = nullptr;
    SnapshotBar *snapshotBar_ = nullptr;
    QString notice_;  // a short confirmation in the message bar
    qint64 noticeUntilMs_ = -1;
    SplCalibrationDialog *splDialog_ = nullptr;  // while open
    QFrame *tracesBox_ = nullptr;
    QLabel *tracesTitle_ = nullptr;
    QPushButton *captureButton_ = nullptr;
    HelpButton *inputsHelp_ = nullptr;
    HelpButton *tracesHelp_ = nullptr;
    HelpButton *modeHelp_ = nullptr;
    QMenu *viewMenu_ = nullptr;
    QAction *fullScreenAction_ = nullptr;
    QToolButton *fullScreenButton_ = nullptr;
    int mode_ = 0;  // 0 spectrum, 1 transfer function, 2 sound level
    QFrame *inputsBox_ = nullptr;
    QLabel *inputsTitle_ = nullptr;
    ChannelPanel *channels_ = nullptr;
    QScrollArea *inputsScroll_ = nullptr;
    GeneratorPanel *generator_ = nullptr;
    RtaPanel *rta_ = nullptr;
    SplPanel *spl_ = nullptr;
    ImpulsePanel *impulse_ = nullptr;
    std::vector<float> readBuffer_;
};

}  // namespace ap::app
