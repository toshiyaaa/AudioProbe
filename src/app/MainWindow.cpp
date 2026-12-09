// SPDX-License-Identifier: GPL-3.0-only
#include "app/MainWindow.h"

#include "app/AssessmentText.h"

#include "app/AudioSettingsDialog.h"
#include "audio/DriverPanel.h"
#include "app/DevicePicker.h"
#include "app/FirstRunWizard.h"
#include "app/GeneratorPanel.h"
#include "app/AboutDialog.h"
#include "app/GraphIcons.h"
#include "app/ImpulsePanel.h"
#include "app/HelpButton.h"
#include "app/Language.h"
#include "app/MicCompareDialog.h"
#include "app/MicDialog.h"
#include "app/PurposeDialog.h"
#include "dsp/Generator.h"
#include "app/MicProfile.h"
#include "app/SplCalibrationDialog.h"
#include "app/ChannelPanel.h"
#include "app/RtaPanel.h"
#include "app/SplPanel.h"
#include "app/Theme.h"
#include "app/TraceFile.h"
#include "app/TracesPanel.h"
#include "app/Report.h"
#include "app/CustomPanel.h"
#include "app/SessionFile.h"
#include "app/Snapshot.h"
#include "app/SnapshotBar.h"
#include "app/TraceFile.h"
#include "app/TransferPanel.h"
#include "app/TimerDialog.h"
#include "app/Firewall.h"
#include "app/RemoteServer.h"
#include "app/WebViewerDialog.h"
#include "app/TraceTools.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QFile>
#include <QFrame>
#include <QButtonGroup>
#include <QIcon>
#include <QKeyEvent>
#include <QSettings>
#include <QCheckBox>
#include <QStandardPaths>
#include <QJsonArray>
#include <QJsonObject>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QUrl>
#include <QFileInfo>
#include <QFileDialog>
#include <QStackedWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSplitter>
#include <QStatusBar>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTextStream>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace ap::app {
namespace {
enum Severity { Info = 0, Warning = 1, Error = 2 };
enum Action { NoAction = 0, OpenSettings = 1, RestartAudio = 2 };
constexpr qint64 kNoSignalAfterMs = 3000;
constexpr qint64 kClipShowMs = 2000;
constexpr qint64 kDropoutShowMs = 5000;
constexpr float kSoundThreshold = 0.001f;  // -60 dBFS
}  // namespace

MainWindow::MainWindow(Language *language, QWidget *parent)
    : QMainWindow(parent), language_(language)
{
    clock_.start();
    buildUi();
    retranslateUi();
    theme::resizeWithinScreen(this, 1200, 780);

    timer_ = new QTimer(this);
    timer_->setInterval(33);  // about 30 updates per second
    connect(timer_, &QTimer::timeout, this, &MainWindow::tick);
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == spectrumBox_ && event->type() == QEvent::Resize && tabExtras_)
        QTimer::singleShot(0, this, &MainWindow::placeTabExtras);
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::placeTabExtras()
{
    // On the tabs' line when there is room, else on a line of its own (right).
    int need = tabExtras_->sizeHint().width() + 24;
    for (int i = 0; i < tabRow_->count(); ++i)
        if (QWidget *w = tabRow_->itemAt(i)->widget(); w && w != tabExtras_ && w->isVisible())
            need += w->sizeHint().width() + tabRow_->spacing();
    const QMargins m = spectrumBox_->contentsMargins();
    const bool fits = spectrumBox_->width() - m.left() - m.right() - 32 >= need;
    const bool onTabs = tabRow_->indexOf(tabExtras_) >= 0;
    if (fits == onTabs)
        return;
    if (fits) {
        tabRow2_->removeWidget(tabExtras_);
        tabRow_->addWidget(tabExtras_);
        tabExtras_->setMinimumSize(1, 1);
    } else {
        tabRow_->removeWidget(tabExtras_);
        tabRow2_->addWidget(tabExtras_);
        tabExtras_->setMinimumSize(0, 0);
    }
}

MainWindow::~MainWindow()
{
    // Graphs lent to the custom screen go back to their screens before those close.
    if (custom_)
        custom_->deactivate();
    const bool webWasOn = remote_->isRunning();
    remote_->stop();
    // A temporary firewall permission ends with the web viewer.
    if ((webWasOn || firewall::addedTemporary()) && firewall::current() == firewall::Rule::Temporary)
        firewall::remove(0, nullptr);
    autoTimer_->stop();
    spl_->stopRecording();  // a running sound level log is saved
    engine_.stop();
}

void MainWindow::buildUi()
{
    // ---- Menus ----
    fileMenu_ = menuBar()->addMenu(QString());
    fileMenu_->setToolTipsVisible(true);
    openSessionAction_ = fileMenu_->addAction(QString(), this, &MainWindow::openSession);
    openSessionAction_->setShortcut(QKeySequence::Open);
    saveSessionAction_ = fileMenu_->addAction(QString(), this, &MainWindow::saveSession);
    saveSessionAction_->setShortcut(QKeySequence::Save);
    fileMenu_->addSeparator();
    screenshotAction_ = fileMenu_->addAction(QString(), this, &MainWindow::saveScreenshot);
    reportAction_ = fileMenu_->addAction(QString(), this, &MainWindow::saveReport);
    fileMenu_->addSeparator();
    quitAction_ = fileMenu_->addAction(QString(), qApp, &QApplication::quit);
    quitAction_->setShortcut(QKeySequence::Quit);

    settingsMenu_ = menuBar()->addMenu(QString());
    audioSettingsAction_ = settingsMenu_->addAction(QString(), this, &MainWindow::openAudioSettings);
    micsAction_ = settingsMenu_->addAction(QString(), this, &MainWindow::openMics);
    splAction_ = settingsMenu_->addAction(QString(), this, &MainWindow::openSplCalibration);
    compareAction_ = settingsMenu_->addAction(QString(), this, &MainWindow::openMicCompare);
    settingsMenu_->addSeparator();
    languageMenu_ = settingsMenu_->addMenu(QString());
    languageGroup_ = new QActionGroup(this);
    for (const auto &opt : Language::options()) {
        QAction *a = languageMenu_->addAction(opt.nativeName);
        a->setCheckable(true);
        a->setChecked(opt.code == language_->current());
        a->setData(opt.code);
        languageGroup_->addAction(a);
    }
    connect(languageGroup_, &QActionGroup::triggered, this, [this](QAction *a) {
        language_->apply(a->data().toString());
    });
    settingsMenu_->addSeparator();
    setupGuideAction_ = settingsMenu_->addAction(QString(), this, &MainWindow::runSetupGuide);

    viewMenu_ = menuBar()->addMenu(QString());
    fullScreenAction_ = viewMenu_->addAction(QString(), this, &MainWindow::toggleFullScreen);
    fullScreenAction_->setCheckable(true);
    splWindowAction_ = viewMenu_->addAction(QString(), this, [this] { spl_->showMetersInWindow(); });
    arrangeAction_ = viewMenu_->addAction(QString(), this, [this] {
        if (mode_ == 0)
            rta_->arrangeGraphs();
        else if (mode_ == 1)
            transfer_->arrangeGraphs();
        else if (mode_ == 2)
            spl_->arrangeGraphs();
    });
    fullScreenAction_->setShortcut(QKeySequence::FullScreen);
    fullScreenAction_->setShortcutContext(Qt::ApplicationShortcut);
    if (fullScreenAction_->shortcut().isEmpty())
        fullScreenAction_->setShortcut(QKeySequence(Qt::Key_F11));

    toolsMenu_ = menuBar()->addMenu(QString());
    timerAction_ = toolsMenu_->addAction(QString(), this, &MainWindow::openTimer);
    webAction_ = toolsMenu_->addAction(QString(), this, &MainWindow::openWebViewer);

    helpMenu_ = menuBar()->addMenu(QString());
    manualAction_ = helpMenu_->addAction(QString(), this, &MainWindow::openManual);
    manualAction_->setShortcut(QKeySequence::HelpContents);
    helpMenu_->addSeparator();
    aboutAction_ = helpMenu_->addAction(QString(), this, &MainWindow::showAbout);

    // ---- Central area ----
    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // Header: app name, what is connected, and the two audio buttons (always in the same place).
    auto *header = new QFrame(central);
    header->setObjectName(QStringLiteral("header"));
    auto *top = new QHBoxLayout(header);
    top->setContentsMargins(16, 10, 16, 10);
    top->setSpacing(12);
    auto *logo = new QLabel(header);
    logo->setPixmap(QIcon(QStringLiteral(":/assets/icon/audioprobe_64.png")).pixmap(28, 28));
    auto *appName = new QLabel(QStringLiteral("AudioProbe"), header);
    appName->setObjectName(QStringLiteral("appName"));
    QFont nf = appName->font();
    nf.setPointSizeF(nf.pointSizeF() * 1.2);
    appName->setFont(nf);
    summaryLabel_ = new QLabel(header);
    summaryLabel_->setObjectName(QStringLiteral("deviceChip"));
    summaryLabel_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    settingsButton_ = new QPushButton(header);
    audioButton_ = new QPushButton(header);
    theme::secondary(settingsButton_);
    settingsButton_->setProperty("tall", true);
    theme::primary(audioButton_);
    audioButton_->setCheckable(true);
    connect(settingsButton_, &QPushButton::clicked, this, &MainWindow::openAudioSettings);
    connect(audioButton_, &QPushButton::clicked, this, [this] {
        if (engine_.isRunning())
            stopAudio();
        else
            startAudio();
    });
    // The bar holds everything used often: the generator, the views, I/O
    // setup, pause and measure. The device summary is in the line at the bottom.
    appName->hide();
    logo->setToolTip(QStringLiteral("AudioProbe"));
    top->addWidget(logo);
    top->addSpacing(4);
    generatorSlot_ = new QHBoxLayout;
    generatorSlot_->setContentsMargins(0, 0, 0, 0);
    top->addLayout(generatorSlot_, 1);
    top->addSpacing(8);
    timerChip_ = new QPushButton(header);
    theme::secondary(timerChip_);
    timerChip_->setProperty("tall", true);
    timerChip_->setProperty("accent", true);
    connect(timerChip_, &QPushButton::clicked, this, &MainWindow::openTimer);
    top->addWidget(timerChip_);
    timerChipHelp_ = new HelpButton(HelpTopic::TimerState, header);
    top->addWidget(timerChipHelp_);
    webChip_ = new QPushButton(header);
    theme::secondary(webChip_);
    webChip_->setProperty("tall", true);
    webChip_->setProperty("accent", true);
    connect(webChip_, &QPushButton::clicked, this, &MainWindow::openWebViewer);
    top->addWidget(webChip_);
    webChipHelp_ = new HelpButton(HelpTopic::WebViewers, header);
    top->addWidget(webChipHelp_);
    top->addSpacing(6);
    fullScreenButton_ = new QToolButton(header);
    fullScreenButton_->setIcon(graphIcon(GraphIcon::FullScreen));
    theme::iconButton(fullScreenButton_);
    connect(fullScreenButton_, &QToolButton::clicked, this, &MainWindow::toggleFullScreen);
    top->addWidget(fullScreenButton_);
    top->addWidget(new HelpButton(HelpTopic::FullScreen, header));
    // I/O setup: in the Settings menu (and the input cards' guidance).
    settingsButton_->hide();
    top->addSpacing(6);
    pauseButton_ = new QToolButton(header);
    theme::iconButton(pauseButton_);
    pauseButton_->setCheckable(true);
    pauseButton_->setEnabled(false);
    connect(pauseButton_, &QToolButton::clicked, this, [this](bool on) { setPaused(on); });
    top->addWidget(pauseButton_);
    top->addWidget(new HelpButton(HelpTopic::Pause, header));
    top->addSpacing(6);
    top->addWidget(audioButton_);
    top->addWidget(new HelpButton(HelpTopic::Measure, header));
    root->addWidget(header);

    auto *body = new QWidget(central);
    auto *layout = new QVBoxLayout(body);
    layout->setContentsMargins(14, 14, 14, 14);
    layout->setSpacing(14);
    root->addWidget(body, 1);

    // Message bar: what is wrong and what to do. At the bottom, always the
    // same height, so that a message never moves the rest of the window.
    messageBar_ = new QFrame(body);
    messageBar_->setObjectName(QStringLiteral("messageBar"));
    auto *mb = new QHBoxLayout(messageBar_);
    mb->setContentsMargins(12, 0, 6, 0);
    mb->setSpacing(10);
    // No message: the summary of the device and the measurement, in grey.
    summaryLabel_->setParent(messageBar_);
    summaryLabel_->setObjectName(QString());
    theme::caption(summaryLabel_);
    mb->addWidget(summaryLabel_, 1);
    messageLabel_ = new QLabel(messageBar_);
    messageLabel_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    messageLabel_->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    messageButton_ = new QPushButton(messageBar_);
    theme::secondary(messageButton_);
    connect(messageButton_, &QPushButton::clicked, this, &MainWindow::runMessageAction);
    mb->addWidget(messageLabel_, 1);
    mb->addWidget(messageButton_);
    // One line, whether a message is shown or not (the whole text in its tooltip).
    messageButton_->setProperty("compact", true);
    messageBar_->setFixedHeight(messageLabel_->fontMetrics().lineSpacing() + 16);

    library_ = new TraceLibrary(this);
    library_->load();
    mics_ = new MicLibrary(this);
    snapshots_ = new SnapshotStore(this);
    mics_->load();

    // Left: inputs (one card each, same colour as their trace) and, for the
    // transfer function, the stored traces. Right: the measurement.
    auto *split = new QSplitter(Qt::Horizontal, body);
    split->setHandleWidth(14);
    auto *left = new QSplitter(Qt::Vertical, split);
    left->setHandleWidth(14);
    left->setChildrenCollapsible(false);
    inputsBox_ = new QFrame(left);
    theme::card(inputsBox_);
    auto *ib = new QVBoxLayout(inputsBox_);
    ib->setContentsMargins(12, 12, 12, 12);
    ib->setSpacing(10);
    inputsTitle_ = new QLabel(inputsBox_);
    theme::sectionTitle(inputsTitle_);
    inputsHelp_ = new HelpButton(HelpTopic::Inputs, inputsBox_);
    ib->addWidget(captionRow(inputsBox_, inputsTitle_, inputsHelp_));
    channels_ = new ChannelPanel(inputsBox_);
    inputsScroll_ = new QScrollArea(inputsBox_);
    auto *scroll = inputsScroll_;
    scroll->setWidget(channels_);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ib->addWidget(scroll, 1);

    tracesBox_ = new QFrame(left);
    theme::card(tracesBox_);
    auto *tb = new QVBoxLayout(tracesBox_);
    tb->setContentsMargins(12, 12, 12, 12);
    tb->setSpacing(10);
    tracesTitle_ = new QLabel(tracesBox_);
    theme::sectionTitle(tracesTitle_);
    tracesHelp_ = new HelpButton(HelpTopic::Traces, tracesBox_);
    auto *tracesHead = new QHBoxLayout;
    tracesHead->setSpacing(6);
    tracesHead->addWidget(captionRow(tracesBox_, tracesTitle_, tracesHelp_), 1);
    captureButton_ = new QPushButton(tracesBox_);
    theme::secondary(captureButton_);
    captureButton_->setProperty("accent", true);
    tracesHead->addWidget(captureButton_);
    tracesHead->addWidget(new HelpButton(HelpTopic::TfCapture, tracesBox_), 0, Qt::AlignVCenter);
    tb->addLayout(tracesHead);
    auto *tscroll = new QScrollArea(tracesBox_);
    tscroll->setWidget(new TracesPanel(library_, tracesBox_));
    tscroll->setWidgetResizable(true);
    tscroll->setFrameShape(QFrame::NoFrame);
    tscroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tb->addWidget(tscroll, 1);
    left->addWidget(inputsBox_);
    left->addWidget(tracesBox_);
    left->setStretchFactor(0, 0);  // the inputs take what their cards need
    left->setStretchFactor(1, 1);
    left->setMinimumWidth(270);
    left->setMaximumWidth(440);

    connect(channels_, &ChannelPanel::visibilityChanged, this, [this](int input, bool on) {
        rta_->setTraceVisible(input, on);
        transfer_->setTraceVisible(input, on);
    });
    connect(channels_, &ChannelPanel::colorChosen, this, [this](int input, const QColor &color) {
        if (input < 0 || input >= inputs_.size())
            return;
        inputs_[input].color = color;
        AudioSettings::saveInputChannels(config_.inputDevice, inputs_);
        // Every screen follows; the measurement goes on.
        const QList<AnalysisChannel> analysed = analysisChannels();
        rta_->updateColors(analysed);
        transfer_->updateColors(analysed);
        spl_->updateColors(analysed);
        impulse_->updateColors(analysed);
        updateMeterLabels();
    });
    connect(channels_, &ChannelPanel::averageVisibilityChanged, this, [this](bool on) {
        rta_->setAverageVisible(on);
    });

    spectrumBox_ = new QFrame(split);
    theme::card(spectrumBox_);
    auto *sb = new QVBoxLayout(spectrumBox_);
    sb->setContentsMargins(16, 12, 16, 14);
    sb->setSpacing(10);
    // Measurement type: the same place and look as tabs.
    auto *tabs = new QHBoxLayout;
    tabs->setSpacing(8);
    spectrumTab_ = new QPushButton(spectrumBox_);
    transferTab_ = new QPushButton(spectrumBox_);
    splTab_ = new QPushButton(spectrumBox_);
    impulseTab_ = new QPushButton(spectrumBox_);
    customTab_ = new QPushButton(spectrumBox_);
    modeGroup_ = new QButtonGroup(this);
    modeGroup_->setExclusive(true);
    int id = 0;
    for (QPushButton *b : {spectrumTab_, transferTab_, splTab_, impulseTab_, customTab_}) {
        theme::pill(b);
        b->setProperty("tab", true);
        modeGroup_->addButton(b, id++);
        tabs->addWidget(b);
    }
    modeHelp_ = new HelpButton(HelpTopic::ModeSpectrum, spectrumBox_);
    tabs->addWidget(modeHelp_);
    tabs->addStretch(1);
    // Right of the tabs (below them when the window is narrow, for example at
    // 150 % display scaling): snapshots and the choice by purpose.
    auto *extras = new QWidget(spectrumBox_);
    auto *xl = new QHBoxLayout(extras);
    xl->setContentsMargins(0, 0, 0, 0);
    xl->setSpacing(8);
    // Snapshots: keep this moment, compare the live measurement with it.
    snapshotBar_ = new SnapshotBar(snapshots_, spectrumBox_);
    xl->addWidget(snapshotBar_->menuButton());
    xl->addSpacing(6);
    // Choose by purpose: sets up the tab and its settings.
    purposeButton_ = new QPushButton(extras);
    theme::secondary(purposeButton_);
    connect(purposeButton_, &QPushButton::clicked, this, &MainWindow::choosePurpose);
    xl->addWidget(purposeButton_);
    xl->addWidget(new HelpButton(HelpTopic::Purpose, extras));
    tabs->addWidget(extras);
    sb->addLayout(tabs);
    auto *tabs2 = new QHBoxLayout;
    tabs2->addStretch(1);
    sb->addLayout(tabs2);
    tabExtras_ = extras;
    tabRow_ = tabs;
    tabRow2_ = tabs2;
    // The window may be narrower than the tabs and these together.
    extras->setMinimumSize(1, 1);
    spectrumBox_->installEventFilter(this);
    sb->addWidget(snapshotBar_);
    stack_ = new QStackedWidget(spectrumBox_);
    rta_ = new RtaPanel(stack_);
    transfer_ = new TransferPanel(library_, stack_);
    // The spectrum also under the transfer graphs (when chosen there).
    connect(rta_, &RtaPanel::spectrumUpdated, transfer_, &TransferPanel::setRtaTraces);
    connect(captureButton_, &QPushButton::clicked, transfer_, &TransferPanel::capture);
    connect(transfer_, &TransferPanel::captureAvailable, captureButton_, &QPushButton::setEnabled);
    // Each screen scrolls when the window is lower than it needs (small
    // screens, large display scaling); otherwise it fills the room.
    auto page = [this](QWidget *panel) {
        auto *scroll = new QScrollArea(stack_);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setWidget(panel);
        scroll->viewport()->setAutoFillBackground(false);
        panel->setAutoFillBackground(false);
        stack_->addWidget(scroll);
    };
    page(rta_);
    page(transfer_);
    spl_ = new SplPanel(stack_);
    page(spl_);
    impulse_ = new ImpulsePanel(stack_);
    page(impulse_);
    // The custom screen: graphs and meters of the other screens side by side.
    custom_ = new CustomPanel(stack_);
    stack_->addWidget(custom_);
    {
        QList<CustomPanel::Instrument> instruments;
        for (const auto &list : {rta_->graphWindows(), transfer_->graphWindows(), spl_->graphWindows()})
            for (const auto &[gid, window] : list)
                instruments.append({gid, window});
        custom_->setInstruments(instruments);
    }
    sb->addWidget(stack_, 1);
    connect(modeGroup_, &QButtonGroup::idClicked, this, &MainWindow::setMode);
    connect(snapshotBar_, &SnapshotBar::compareChanged, this,
            [this](const Snapshot *snapshot, CompareMode mode, bool showB) {
                rta_->setCompare(snapshot, mode, showB);
                transfer_->setCompare(snapshot, mode, showB);
                spl_->setCompare(snapshot, mode, showB);
            });
    connect(snapshotBar_, &SnapshotBar::takeRequested, this, &MainWindow::takeSnapshot);
    connect(snapshotBar_, &SnapshotBar::restoreRequested, this, &MainWindow::restoreSnapshot);
    snapshotBar_->restoreAfterRebuild();

    split->addWidget(left);
    split->addWidget(spectrumBox_);
    split->setStretchFactor(0, 0);
    split->setStretchFactor(1, 1);
    split->setChildrenCollapsible(false);
    split->setSizes({290, 1000});
    layout->addWidget(split, 1);
    setMode(QSettings().value(QStringLiteral("ui/mode"), 0).toInt());

    // Generator.
    generator_ = new GeneratorPanel(central);
    generatorSlot_->addWidget(generator_);
    connect(impulse_, &ImpulsePanel::generatorStopRequested, generator_, &GeneratorPanel::stopGenerator);
    connect(generator_, &GeneratorPanel::outputMaskChanged, this, [this](quint64 mask) {
        if (!config_.outputDevice.isEmpty())
            AudioSettings::saveGeneratorOutputs(config_.outputDevice, mask);
    });
    layout->addWidget(messageBar_);
    showMessage(Info, QString(), QString(), NoAction);

    AutoTimer::Hooks hooks;
    hooks.capture = [this](TimerTarget t, int run, const QString &folder, QString *error) {
        return timerCapture(t, run, folder, error);
    };
    hooks.startImpulse = [this](QString *error) { return impulse_->startTimed(error); };
    hooks.saveImpulse = [this](int run, const QString &folder, QString *error) {
        return impulse_->exportResults(folder, run, QDir(folder).filePath(QStringLiteral("impulse-values.csv")), error);
    };
    hooks.startLog = [this](QString *error) {
        if (spl_->startRecordingQuiet())
            return true;
        if (error)
            *error = tr("No input is set to \"Measurement mic\".");
        return false;
    };
    hooks.stopLog = [this] { spl_->stopRecording(); };
    autoTimer_ = new AutoTimer(std::move(hooks), this);
    connect(autoTimer_, &AutoTimer::changed, this, &MainWindow::updateTimerChip);
    connect(impulse_, &ImpulsePanel::measurementEnded, autoTimer_, &AutoTimer::impulseEnded);
    updateTimerChip();

    RemoteServer::Handlers web;
    web.state = [this] { return webState(); };
    web.action = [this](const QString &action) { return webAction(action); };
    remote_ = new RemoteServer(std::move(web), this);
    connect(remote_, &RemoteServer::changed, this, &MainWindow::updateWebChip);
    updateWebChip();

    setCentralWidget(central);
    setWindowIcon(QIcon(QStringLiteral(":/assets/icon/audioprobe_256.png")));
}

namespace {
QString filesFolder()
{
    return QSettings().value(QStringLiteral("files/folder"),
                             QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
}
void rememberFolder(const QString &path)
{
    QSettings().setValue(QStringLiteral("files/folder"), QFileInfo(path).absolutePath());
}
QString withSuffix(QString path, const char *suffix)
{
    const QString dot = QStringLiteral(".") + QLatin1String(suffix);
    if (!path.endsWith(dot, Qt::CaseInsensitive))
        path += dot;
    return path;
}
QString stamp() { return QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmm")); }
}  // namespace

QString MainWindow::modeName() const { return modeName(mode_); }

QString MainWindow::modeName(int mode) const
{
    switch (mode) {
    case 1: return tr("Transfer function");
    case 2: return tr("Sound level");
    case 3: return tr("Impulse response");
    case 4: return tr("Custom");
    default: return tr("Spectrum");
    }
}

void MainWindow::saveSession()
{
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save session"), QDir(filesFolder()).filePath(QStringLiteral("AudioProbe-%1.apsession").arg(stamp())),
        tr("AudioProbe sessions (*.apsession)"));
    if (path.isEmpty())
        return;
    path = withSuffix(path, sessionfile::kExtension);
    rememberFolder(path);
    QString error;
    if (!sessionfile::write(path, sessionfile::capture(*library_), &error))
        QMessageBox::warning(this, tr("Save session"), tr("The file could not be saved: %1").arg(error));
}

void MainWindow::openSession()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Open session"), filesFolder(),
                                                      tr("AudioProbe sessions (*.apsession);;All files (*)"));
    if (path.isEmpty())
        return;
    rememberFolder(path);
    QJsonObject session;
    QString error;
    if (!sessionfile::read(path, &session, &error)) {
        QMessageBox::warning(this, tr("Open session"), tr("The file could not be read: %1").arg(error));
        return;
    }
    if (QMessageBox::question(this, tr("Open session"),
                              tr("The measurement settings and the screen are replaced by those of the session, and "
                                 "its traces are added. The audio interface, the microphones and the calibrations "
                                 "stay as they are. The measurement starts again.\n\nOpen the session?")) !=
        QMessageBox::Yes)
        return;
    stopAudio();
    sessionfile::apply(session, library_);
    emit rebuildRequested();
}

void MainWindow::takeSnapshot()
{
    Snapshot s;
    s.name = snapshots_->nextName();
    s.taken = QDateTime::currentDateTimeUtc();
    s.settings = sessionfile::captureSettings();
    s.spectrum = rta_->liveTraces();
    s.reference = rta_->liveReferenceTraces();
    s.spectrumUnit = rta_->unit();
    const TransferPanel::LiveGraphs &g = transfer_->liveGraphs();
    s.magnitude = g.magnitude;
    s.phase = g.phase;
    s.coherence = g.coherence;
    s.readings = spl_->readings();
    // Readings without a value (nothing measured yet) are not kept.
    s.readings.removeIf([](const SnapshotReading &r) { return !std::isfinite(r.value); });
    // The report of every measurement with a result, for reports made later.
    ReportPart part;
    {
        QList<int> kinds;
        if (rta_->hasResult())
            kinds << 0;
        if (transfer_->hasResult())
            kinds << 1;
        if (spl_->hasResult())
            kinds << 2;
        // Not the impulse response: a report takes it from the current results.
        if (!kinds.isEmpty()) {
            QApplication::setOverrideCursor(Qt::WaitCursor);
            part.conditions << tr("Measured: %1").arg(s.taken.toLocalTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")))
                            << tr("Software: AudioProbe %1").arg(QApplication::applicationVersion())
                            << reportConditions();
            part.sections = currentReportSections(kinds);
            QApplication::restoreOverrideCursor();
            for (const ReportSection &sec : part.sections)
                if (sec.kind != ReportKind::None && !s.reportKinds.contains(static_cast<int>(sec.kind)))
                    s.reportKinds << static_cast<int>(sec.kind);
        }
    }
    if (s.empty() &&
        QMessageBox::question(this, tr("Take a snapshot"),
                              tr("There is no result to keep yet (press ▶ Measure first). Keep only the settings?")) !=
            QMessageBox::Yes)
        return;
    QString error;
    const QString id = snapshots_->save(s, &error);
    if (id.isEmpty()) {
        QMessageBox::warning(this, tr("Take a snapshot"), tr("The snapshot could not be saved: %1").arg(error));
        return;
    }
    if (!s.reportKinds.isEmpty() && !snapshots_->saveReport(id, part, &error))
        QMessageBox::warning(this, tr("Take a snapshot"),
                             tr("The snapshot was kept, but not its report: %1").arg(error));
    notice_ = tr("Snapshot kept: %1. Choose it under Snapshots to compare.").arg(s.name);
    noticeUntilMs_ = clock_.elapsed() + 5000;
    updateMessage();
    QTimer::singleShot(5100, this, &MainWindow::updateMessage);
}

void MainWindow::restoreSnapshot(const Snapshot &snapshot)
{
    if (QMessageBox::question(this, tr("Restore the settings of a snapshot"),
                              tr("The measurement settings and the screen are set back to those of \"%1\". The audio "
                                 "interface, the microphones and the calibrations stay as they are. The measurement "
                                 "starts again; the comparison goes on.\n\nRestore the settings?")
                                  .arg(snapshot.name)) != QMessageBox::Yes)
        return;
    stopAudio();
    sessionfile::applySettings(snapshot.settings);
    snapshotBar_->keepThroughRebuild();
    emit rebuildRequested();
}

void MainWindow::saveScreenshot()
{
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save the graphs as PNG"), QDir(filesFolder()).filePath(QStringLiteral("AudioProbe-%1.png").arg(stamp())),
        tr("PNG images (*.png)"));
    if (path.isEmpty())
        return;
    path = withSuffix(path, "png");
    rememberFolder(path);
    if (!spectrumBox_->grab().save(path, "PNG"))
        QMessageBox::warning(this, tr("Save the graphs as PNG"), tr("The file could not be saved: %1").arg(path));
}

QStringList MainWindow::reportConditions() const
{
    QStringList out;
    if (engine_.isRunning()) {
        const auto &info = engine_.info();
        out << tr("Audio interface: %1 (input) · %2 (output) · %3")
                            .arg(config_.inputDevice.isEmpty() ? tr("none") : config_.inputDevice,
                                 config_.outputDevice.isEmpty() ? tr("none") : config_.outputDevice, config_.apiId)
                     << tr("Sample rate: %1 Hz · Buffer: %2 samples").arg(info.sampleRate).arg(config_.bufferFrames);
        for (const AnalysisChannel &a : analysisChannels()) {
            if (a.role == InputRole::Reference) {
                out << tr("%1: reference signal").arg(a.name);
                continue;
            }
            if (a.role != InputRole::Mic)
                continue;
            const InputCalibration cal = AudioSettings::inputCalibration(config_.inputDevice, a.input);
            const MicProfile *m = mics_->find(cal.micId);
            QStringList parts;
            if (m) {
                QStringList ident{m->name};
                const QString model = QStringList{m->maker, m->model}.join(QLatin1Char(' ')).trimmed();
                if (!model.isEmpty())
                    ident << model;
                if (!m->serial.isEmpty())
                    ident << tr("serial %1").arg(m->serial);
                parts << ident.join(QStringLiteral(", "));
                if (std::isfinite(m->sensitivityMvPerPa))
                    parts << tr("sensitivity %1 mV/Pa").arg(m->sensitivityMvPerPa, 0, 'f', 2);
                QString resp = m->calibration != MicCalibration::None && !m->response.empty()
                                   ? tr("response: %1").arg(calibrationName(m->calibration))
                                   : tr("response not corrected");
                if (m->calibrated.isValid())
                    resp += QStringLiteral(" (%1)").arg(m->calibrated.toString(Qt::ISODate));
                parts << resp;
            } else {
                parts << tr("no microphone registered");
            }
            parts << (cal.splCalibrated() ? tr("SPL: %1, %2 dB SPL at 0 dBFS (%3)")
                                                .arg(AudioSettings::splMethodName(cal.splMethod))
                                                .arg(cal.splOffsetDb, 0, 'f', 2)
                                                .arg(cal.splDate.toLocalTime().toString(QStringLiteral("yyyy-MM-dd")))
                                          : tr("SPL not calibrated"));
            out << tr("%1: %2").arg(a.name, parts.join(QStringLiteral(" · ")));
            const QString warn = recalibrationWarning(a.input);
            if (!warn.isEmpty())
                out << QStringLiteral("  ") + warn;
        }
        out << generator_->reportLine();
    } else {
        out << tr("The measurement was stopped when the report was made; the results are the last ones.");
    }
    return out;
}

QList<ReportSection> MainWindow::currentReportSections(const QList<int> &modes)
{
    QList<ReportSection> out;
    // The input level of each measurement mic, judged now (spectrum and transfer function).
    QList<Finding> levels;
    if (engine_.isRunning()) {
        const qint64 now = clock_.elapsed();
        for (int ch : meterChannels_)
            if (ch < inputs_.size() && inputs_[ch].role == InputRole::Mic && ch < advisors_.size())
                levels << AssessmentText::inputLevel(inputs_[ch].displayName(ch), advisors_[ch].advice(now),
                                                     advisors_[ch].playingDb(), advisors_[ch].backgroundDb());
    }
    {
        const auto &g = engine_.processor().generator();
        int playing = 0;
        if (engine_.isRunning() && g.isRunning() && !g.oneShotActive())
            playing = g.signal() == dsp::Signal::PinkNoise ? 1 : g.signal() == dsp::Signal::WhiteNoise ? 2 : 3;
        rta_->setGeneratorPlaying(playing);
    }
    // After the line saying when the values are from.
    auto withLevels = [&levels](ReportSection &s) {
        QList<Finding> f = s.findings;
        s.findings.clear();
        if (!f.isEmpty())
            s.findings << f.takeFirst();
        s.findings << levels << f;
    };
    for (int mode : modes) {
        switch (mode) {
        case 0: {
            ReportSection s = rta_->reportSection();
            withLevels(s);
            out << s;
            break;
        }
        case 1: {
            ReportSection s = transfer_->reportSection();
            withLevels(s);
            out << s;
            break;
        }
        case 2: out << spl_->reportSection(); break;
        case 3: out << impulse_->reportSection(); break;
        }
    }
    return out;
}

void MainWindow::saveReport()
{
    // Spectrum, transfer function and sound level come from the snapshots
    // chosen (several: e.g. one per seat); the impulse response, measured on
    // its own, from the current results.
    const bool hasImpulse = impulse_->hasResult();
    struct Source {
        QString snapshotId;
        QList<int> kinds;  // 0 spectrum, 1 transfer function, 2 sound level
        QCheckBox *box = nullptr;
    };
    QList<Source> sources;
    const QList<Snapshot> &kept = snapshots_->snapshots();
    for (auto it = kept.crbegin(); it != kept.crend(); ++it) {
        QList<int> k = it->reportKinds;
        k.removeAll(3);  // kept by earlier versions; the impulse response comes from the current results
        sources << Source{it->id, k, nullptr};
    }

    QDialog dlg(this);
    dlg.setWindowTitle(tr("Save a report as PDF"));
    auto *v = new QVBoxLayout(&dlg);
    v->setContentsMargins(18, 16, 18, 14);
    v->setSpacing(10);
    auto *fromLabel = new QLabel(tr("Snapshots in the report: the spectrum, transfer function and sound level of each "
                                    "(choose several to report several places, for example one snapshot per seat). "
                                    "Take a snapshot first to report the results of now."),
                                 &dlg);
    fromLabel->setWordWrap(true);
    v->addWidget(fromLabel);
    auto *list = new QWidget;
    auto *lv = new QVBoxLayout(list);
    lv->setContentsMargins(0, 0, 0, 0);
    lv->setSpacing(4);
    auto kindsText = [this](const QList<int> &kinds) {
        QStringList names;
        for (int k : kinds)
            names << modeName(k);
        return names.join(QStringLiteral(" · "));
    };
    bool first = true;
    for (Source &src : sources) {
        const Snapshot *sn = snapshots_->find(src.snapshotId);
        const QString when = QLocale().toString(sn->taken.toLocalTime(), QLocale::ShortFormat);
        // Two lines: the name and time, then what it holds.
        const QString text =
            tr("Snapshot: %1 (%2)").arg(sn->name, when) + QLatin1Char('\n') +
            (src.kinds.isEmpty() ? tr("No report kept (taken by an earlier version)") : kindsText(src.kinds));
        src.box = new QCheckBox(text, list);
        src.box->setEnabled(!src.kinds.isEmpty());
        // The newest snapshot with a report is chosen at first.
        src.box->setChecked(first && !src.kinds.isEmpty());
        first = first && src.kinds.isEmpty();
        lv->addWidget(src.box);
    }
    if (sources.isEmpty())
        lv->addWidget(new QLabel(tr("No snapshots yet."), list));
    lv->addStretch(1);
    auto *scroll = new QScrollArea(&dlg);
    scroll->setWidget(list);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // As tall as the list, up to about half of the screen (then it scrolls).
    const QRect avail = screen() ? screen()->availableGeometry() : QRect(0, 0, 1280, 800);
    scroll->setMinimumHeight(std::min(list->sizeHint().height(), avail.height() / 2));
    scroll->setMinimumWidth(list->sizeHint().width() + scroll->verticalScrollBar()->sizeHint().width());
    v->addWidget(scroll, 1);

    auto *intro = new QLabel(tr("Measurements in the report (all results, settings and graphs of each):"), &dlg);
    intro->setWordWrap(true);
    v->addWidget(intro);
    QList<QCheckBox *> boxes;
    for (int mode = 0; mode < 4; ++mode) {
        auto *b = new QCheckBox(modeName(mode), &dlg);
        b->setChecked(true);
        boxes << b;
        v->addWidget(b);
    }
    auto update = [&] {
        for (int mode = 0; mode < 4; ++mode) {
            bool has = false;
            if (mode == 3)
                has = hasImpulse;
            else
                for (const Source &src : sources)
                    has = has || (src.box->isChecked() && src.kinds.contains(mode));
            boxes[mode]->setEnabled(has);
            if (!has)
                boxes[mode]->setText(tr("%1 (no result)").arg(modeName(mode)));
            else if (mode == 3)
                boxes[mode]->setText(tr("%1 (the current result)").arg(modeName(mode)));
            else
                boxes[mode]->setText(modeName(mode));
        }
    };
    for (const Source &src : sources)
        connect(src.box, &QCheckBox::toggled, &dlg, update);
    update();
    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    box->button(QDialogButtonBox::Ok)->setText(tr("Save…"));
    fromLabel->setMinimumWidth(std::min(720, avail.width() - 80));
    v->addWidget(box);
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    dlg.adjustSize();
    dlg.resize(std::min(dlg.width(), avail.width() - 40), std::min(dlg.height(), avail.height() - 40));
    if (dlg.exec() != QDialog::Accepted)
        return;
    QList<int> modes;
    for (int mode = 0; mode < 4; ++mode)
        if (boxes[mode]->isEnabled() && boxes[mode]->isChecked())
            modes << mode;
    QList<const Source *> chosen;
    for (const Source &src : sources)
        if (src.box->isChecked() &&
            std::any_of(src.kinds.begin(), src.kinds.end(), [&](int k) { return modes.contains(k); }))
            chosen << &src;
    const bool impulse = modes.contains(3);
    if (chosen.isEmpty() && !impulse) {
        QMessageBox::information(this, tr("Save a report as PDF"), tr("There is no result to report yet."));
        return;
    }

    QString path = QFileDialog::getSaveFileName(
        this, tr("Save a report as PDF"), QDir(filesFolder()).filePath(QStringLiteral("AudioProbe-%1.pdf").arg(stamp())),
        tr("PDF files (*.pdf)"));
    if (path.isEmpty())
        return;
    path = withSuffix(path, "pdf");
    rememberFolder(path);

    ReportContent c;
    c.title = tr("Measurement report");
    c.conditions << tr("Date: %1").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")))
                 << tr("Software: AudioProbe %1").arg(QApplication::applicationVersion());
    QApplication::setOverrideCursor(Qt::WaitCursor);
    for (const Source *src : chosen) {
        ReportPart part;
        QString error;
        const Snapshot *sn = snapshots_->find(src->snapshotId);
        if (!snapshots_->loadReport(src->snapshotId, &part, &error)) {
            QApplication::restoreOverrideCursor();
            QMessageBox::warning(this, tr("Save a report as PDF"),
                                 tr("The report of the snapshot \"%1\" could not be read: %2").arg(sn->name, error));
            return;
        }
        // The name as it is now (it may have been renamed).
        part.title = tr("Snapshot: %1").arg(sn->name);
        part.sections.removeIf([&](const ReportSection &s) {
            return s.kind == ReportKind::Impulse || !modes.contains(static_cast<int>(s.kind));
        });
        c.parts << part;
    }
    const QList<ReportSection> comparison = compareParts(c.parts);
    if (!comparison.isEmpty())
        c.parts << ReportPart{tr("Comparison of the places"),
                              {tr("The parts above side by side. The levels are unweighted (spectrum) or relative "
                                  "to the reference (transfer function).")},
                              comparison};
    if (impulse) {
        if (c.parts.isEmpty()) {
            // Only the impulse response: under the report's title.
            c.conditions << reportConditions();
            c.sections = currentReportSections({3});
        } else {
            c.parts << ReportPart{tr("Impulse response (current results)"), reportConditions(),
                                  currentReportSections({3})};
        }
    }
    QString error;
    const bool ok = writeReport(path, c, &error);
    QApplication::restoreOverrideCursor();
    if (!ok)
        QMessageBox::warning(this, tr("Save a report as PDF"), tr("The file could not be saved: %1").arg(error));
}

void MainWindow::startup()
{
    if (!AudioSettings::firstRunDone())
        runSetupGuide();
    else
        startAudio();
}

void MainWindow::runSetupGuide()
{
    stopAudio();
    FirstRunWizard wizard(language_, &engine_, mics_, this);
    const bool accepted = wizard.exec() == QDialog::Accepted;
    engine_.stop();
    engine_.processor().generator().setRunning(false);
    if (accepted)
        wizard.saveResult();
    AudioSettings::setFirstRunDone(true);
    startAudio();
    if (accepted && wizard.wantsSplCalibration())
        QTimer::singleShot(300, this, &MainWindow::openSplCalibration);
}

void MainWindow::startAudio()
{
    config_ = AudioSettings::load();
    if (!config_.isValid()) {
        config_ = DevicePicker::defaultConfig();
        if (config_.isValid())
            AudioSettings::save(config_);
    }

    std::string detail;
    // Settings saved by an older version may name two different devices:
    // they are not opened (different word clocks), I/O setup is offered.
    const bool differentDevices = config_.isValid() && !config_.sameHardware();
    const auto err = differentDevices ? ap::audio::StartError::OpenFailed
                     : config_.isValid() ? engine_.start(config_.toRequest(), &detail)
                                         : ap::audio::StartError::InputDeviceNotFound;
    problemDetail_ = QString::fromStdString(detail);
    switch (err) {
    case ap::audio::StartError::None: problem_ = Problem::None; break;
    case ap::audio::StartError::InputDeviceNotFound:
    case ap::audio::StartError::OutputDeviceNotFound: problem_ = Problem::DeviceNotFound; break;
    default: problem_ = differentDevices ? Problem::DifferentDevices : Problem::OpenFailed; break;
    }

    const auto &info = engine_.info();
    inputs_ = AudioSettings::inputChannels(config_.inputDevice, static_cast<int>(info.inputChannels));
    meterChannels_.clear();
    for (int i = 0; i < inputs_.size(); ++i)
        if (inputs_[i].role != InputRole::Off)
            meterChannels_.append(i);
    lastSoundMs_ = QVector<qint64>(inputs_.size(), -1);
    lastClipMs_ = QVector<qint64>(inputs_.size(), -1);
    advisors_ = QVector<ap::analysis::LevelAdvisor>(inputs_.size());
    lastDropouts_ = 0;
    lastDropoutMs_ = -1;
    startedMs_ = clock_.elapsed();
    const QList<AnalysisChannel> analysed = analysisChannels();
    rta_->setChannels(engine_.isRunning() ? analysed : QList<AnalysisChannel>{}, info.sampleRate,
                      static_cast<int>(info.inputChannels));
    transfer_->setChannels(engine_.isRunning() ? analysed : QList<AnalysisChannel>{}, info.sampleRate,
                           static_cast<int>(info.inputChannels), config_.inputDevice);
    spl_->setDeviceName(config_.inputDevice);
    spl_->setChannels(engine_.isRunning() ? analysed : QList<AnalysisChannel>{}, info.sampleRate,
                      static_cast<int>(info.inputChannels));
    impulse_->setChannels(engine_.isRunning() ? analysed : QList<AnalysisChannel>{}, info.sampleRate,
                          static_cast<int>(info.inputChannels));
    for (int ch : meterChannels_)
        transfer_->setTraceVisible(ch, rta_->isTraceVisible(ch));
    updateMeterLabels();

    QStringList outNames;
    if (info.outputChannels > 0) {
        const QStringList saved = AudioSettings::outputNames(config_.outputDevice, static_cast<int>(info.outputChannels));
        for (int i = 0; i < static_cast<int>(info.outputChannels); ++i)
            outNames << AudioSettings::outputDisplayName(saved, i);
    }
    generator_->attach(info.outputChannels > 0 ? &engine_.processor().generator() : nullptr, outNames,
                       AudioSettings::generatorOutputs(config_.outputDevice, outNames.size()));
    impulse_->setGenerator(info.outputChannels > 0 ? &engine_.processor().generator() : nullptr);

    timer_->start();
    updateSummary();
    updateMessage();
}

void MainWindow::stopAudio()
{
    if (autoTimer_ && autoTimer_->isRunning())
        autoTimer_->stop(tr("Stopped: the measurement was stopped."));
    generator_->stopGenerator();
    impulse_->setGenerator(nullptr);
    impulse_->setChannels({}, 0, 0);
    timer_->stop();
    engine_.stop();
    generator_->attach(nullptr, {}, 0);
    channels_->clearReadings();
    rta_->setChannels({}, 0, 0);
    transfer_->setChannels({}, 0, 0, QString());
    spl_->setChannels({}, 0, 0);
    updateSummary();
    updateMessage();
}

QList<AnalysisChannel> MainWindow::analysisChannels() const
{
    QList<AnalysisChannel> list;
    for (int ch : meterChannels_) {
        AnalysisChannel a;
        a.input = ch;
        a.name = inputs_[ch].displayName(ch);
        a.role = inputs_[ch].role;
        a.color = inputs_[ch].shownColor(ch);
        if (a.role == InputRole::Mic) {
            const InputCalibration c = AudioSettings::inputCalibration(config_.inputDevice, ch);
            const MicProfile *m = mics_->find(c.micId);
            if (m && !m->response.empty() && m->calibration != MicCalibration::None) {
                // Relative to 1 kHz: the sound pressure calibration (a 1 kHz
                // calibrator, or the sensitivity at 1 kHz) already sets the level
                // there, so a file whose 1 kHz value is not 0 dB must not move it.
                std::vector<dsp::CorrectionPoint> pts = m->correction().points();
                const double at1k = m->correction().db(1000.0);
                for (auto &pt : pts)
                    pt.db -= at1k;
                a.correction = std::make_shared<const dsp::MicCorrection>(std::move(pts));
            }
            a.splOffsetDb = c.splOffsetDb;
            a.micName = m ? m->name : QString();
            // How exact the measurement is: the frequency response and the sound pressure.
            const QString response = m && m->calibration != MicCalibration::None && !m->response.empty()
                                         ? calibrationName(m->calibration)
                                         : tr("Response not corrected");
            const QString spl = c.splCalibrated() ? AudioSettings::splMethodName(c.splMethod)
                                                  : tr("SPL not calibrated");
            a.micAccuracy = response + QStringLiteral(" · ") + spl;
        }
        list.append(a);
    }
    return list;
}

void MainWindow::applyCalibration()
{
    if (!engine_.isRunning())
        return;
    const auto &info = engine_.info();
    const QList<AnalysisChannel> analysed = analysisChannels();
    rta_->setChannels(analysed, info.sampleRate, static_cast<int>(info.inputChannels));
    transfer_->setChannels(analysed, info.sampleRate, static_cast<int>(info.inputChannels), config_.inputDevice);
    spl_->setChannels(analysed, info.sampleRate, static_cast<int>(info.inputChannels));
    for (int ch : meterChannels_)
        transfer_->setTraceVisible(ch, rta_->isTraceVisible(ch));
    updateMeterLabels();
}

void MainWindow::openMics()
{
    MicDialog dlg(mics_, this);
    dlg.exec();
    applyCalibration();
}

void MainWindow::openSplCalibration()
{
    QList<SplCalibrationDialog::Input> inputs;
    for (int ch : meterChannels_)
        if (inputs_[ch].role == InputRole::Mic)
            inputs.append({ch, inputs_[ch].displayName(ch)});
    if (!engine_.isRunning() || inputs.isEmpty()) {
        QMessageBox::information(this, tr("SPL calibration"),
                                 tr("Start the measurement (▶ Measure) with at least one input set to \"Measurement "
                                    "mic\" first."));
        return;
    }
    SplCalibrationDialog dlg(inputs, config_.inputDevice, engine_.info().sampleRate, mics_, this);
    connect(&dlg, &SplCalibrationDialog::calibrationChanged, this, &MainWindow::applyCalibration);
    splDialog_ = &dlg;
    dlg.exec();
    splDialog_ = nullptr;
}

void MainWindow::choosePurpose()
{
    PurposeDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted || dlg.chosen() == Purpose::None)
        return;
    const Purpose p = dlg.chosen();
    // Inputs are safe to start; the generator stays as it is (stopped by default).
    if (!engine_.isRunning())
        startAudio();
    switch (p) {
    case Purpose::Speaker:
    case Purpose::Delay:
        setMode(1);
        generator_->setSignal(static_cast<int>(ap::dsp::Signal::PinkNoise));
        transfer_->setAutoDelay(true);
        transfer_->resetAverages();
        break;
    case Purpose::Room:
        setMode(3);
        break;
    case Purpose::SoundLevel:
        setMode(2);
        break;
    case Purpose::None:
        break;
    }
    if (!engine_.isRunning())
        return;
    bool mic = false, reference = false;
    for (int ch : meterChannels_) {
        mic = mic || inputs_[ch].role == InputRole::Mic;
        reference = reference || inputs_[ch].role == InputRole::Reference;
    }
    QString missing;
    if (!mic)
        missing = tr("No input is set to \"Measurement mic\". Set the input of your microphone in I/O setup.");
    else if ((p == Purpose::Speaker || p == Purpose::Delay) && !reference)
        missing = tr("This measurement compares the microphone with the signal sent to the loudspeaker: connect an "
                     "output of the interface back to an input (or use the loopback of the interface) and set that "
                     "input to \"Reference signal\" in I/O setup.");
    if (missing.isEmpty())
        return;
    QMessageBox box(QMessageBox::Information, tr("One more step"), missing, QMessageBox::NoButton, this);
    QPushButton *setup = box.addButton(tr("Open I/O setup…"), QMessageBox::AcceptRole);
    box.addButton(tr("Later"), QMessageBox::RejectRole);
    box.exec();
    if (box.clickedButton() == setup)
        openAudioSettings();
}

void MainWindow::openMicCompare()
{
    if (compareDialog_) {
        compareDialog_->raise();
        compareDialog_->activateWindow();
        return;
    }
    QList<MicCompareDialog::Input> inputs;
    if (engine_.isRunning())
        for (int ch : meterChannels_)
            if (inputs_[ch].role == InputRole::Mic)
                inputs.append({ch, inputs_[ch].displayName(ch)});
    // Not modal: the signal generator stays usable while measuring.
    auto *dlg = new MicCompareDialog(mics_, transfer_, inputs, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    connect(dlg, &QObject::destroyed, this, [this] { applyCalibration(); });
    compareDialog_ = dlg;
    dlg->show();
}

void MainWindow::openAudioSettings()
{
    AudioSettingsDialog dlg(config_, mics_, this);
    // While measuring the settings can only be seen: changing the interface under a
    // running stream (and loading drivers to list them) is not safe.
    const bool locked = engine_.isRunning();
    dlg.setLocked(locked);
    dlg.setDriverPanelHandler([&dlg](const QString &, const QString &device, QString *error) {
        std::string e;
        const bool ok = ap::audio::driverpanel::show(device.toStdString(),
                                                     static_cast<std::uintptr_t>(dlg.winId()), &e);
        if (error)
            *error = QString::fromStdString(e);
        return ok;
    });
    const int result = dlg.exec();
    ap::audio::driverpanel::release();  // a driver loaded only for its window
    if (locked || result != QDialog::Accepted)
        return;
    dlg.saveAll();
    stopAudio();
    startAudio();
}

void MainWindow::tick()
{
    if (!engine_.isRunning()) {
        updateMessage();
        return;
    }
    if (engine_.takeStreamError()) {
        stopAudio();
        // A manufacturer's driver stops the stream when its settings change
        // (buffer size, clock): start again once, quietly.
        const qint64 now = clock_.elapsed();
        if (config_.apiId == QLatin1String("asio") && now - lastAutoRestartMs_ > 5000) {
            lastAutoRestartMs_ = now;
            startAudio();
            if (engine_.isRunning())
                return;
        }
        problem_ = Problem::StreamLost;
        updateMessage();
        return;
    }

    const qint64 now = clock_.elapsed();
    auto &m = engine_.processor().inputMeters();
    for (int i = 0; i < meterChannels_.size(); ++i) {
        const int ch = meterChannels_[i];
        const auto r = m.take(static_cast<unsigned>(ch));
        channels_->setReading(i, r.peak, r.rms, r.clipped);
        if (r.peak > kSoundThreshold)
            lastSoundMs_[ch] = now;
        if (r.clipped)
            lastClipMs_[ch] = now;
        if (inputs_[ch].role == InputRole::Mic) {
            const bool generating = engine_.processor().generator().isRunning() &&
                                    !engine_.processor().generator().oneShotActive();
            const bool calibrated = AudioSettings::inputCalibration(config_.inputDevice, ch).splCalibrated();
            advisors_[ch].feed(r.peak, r.rms, generating, calibrated, now);
        }
    }
    // Input audio for the analysis.
    if (const unsigned channels = engine_.info().inputChannels) {
        readBuffer_.resize(static_cast<std::size_t>(4096) * channels);
        std::size_t n;
        while ((n = engine_.processor().readInput(readBuffer_.data(), readBuffer_.size())) > 0) {
            const bool timed = autoTimer_->isRunning();
            const TimerTarget target = autoTimer_->plan().target;
            // Every measurement is fed, also the tabs not shown, so that each one
            // is up to date when it is opened, and a pause freezes all of them at
            // the same moment. Paused: the graphs keep what they show (a running
            // timer still measures).
            if (!paused_ || (timed && target == TimerTarget::Spectrum))
                rta_->feed(readBuffer_.data(), n / channels);
            if (!paused_ || (timed && target == TimerTarget::Transfer))
                transfer_->feed(readBuffer_.data(), n / channels);
            spl_->feed(readBuffer_.data(), n / channels);  // always: Leq keeps counting
            impulse_->feed(readBuffer_.data(), n / channels);  // only kept while a sweep is measured
            if (splDialog_)
                splDialog_->feed(readBuffer_.data(), n / channels, static_cast<int>(channels));
        }
    }

    const quint64 dropouts = engine_.processor().dropouts();
    // The first blocks after starting often report an underrun; ignore the first second.
    if (dropouts != lastDropouts_) {
        if (now - startedMs_ > 1000)
            lastDropoutMs_ = now;
        lastDropouts_ = dropouts;
    }
    updateMessage();
}

QString MainWindow::recalibrationWarning(int input) const
{
    const int months = AudioSettings::recalibrationMonths();
    if (months <= 0)
        return QString();
    const QDate today = QDate::currentDate();
    auto old = [&](const QDate &d) { return d.isValid() && d.addMonths(months) <= today; };
    const InputCalibration c = AudioSettings::inputCalibration(config_.inputDevice, input);
    const MicProfile *m = mics_->find(c.micId);
    // Only measured responses age; a guide made from a data sheet does not.
    const bool measured = m && (m->calibration == MicCalibration::Maker ||
                                m->calibration == MicCalibration::Comparison ||
                                m->calibration == MicCalibration::Relative);
    const bool response = measured && old(m->calibrated);
    const bool spl = c.splCalibrated() && old(c.splDate.toLocalTime().date());
    if (response && spl)
        return tr("Response and SPL calibrated over %n month(s) ago: calibrate again.", nullptr, months);
    if (response)
        return tr("Response calibrated over %n month(s) ago: calibrate again.", nullptr, months);
    if (spl)
        return tr("SPL calibrated over %n month(s) ago: calibrate again.", nullptr, months);
    return QString();
}

void MainWindow::updateMeterLabels()
{
    QList<ChannelEntry> entries;
    int micCount = 0;
    for (int i = 0; i < meterChannels_.size(); ++i) {
        const int ch = meterChannels_[i];
        ChannelEntry e;
        e.input = ch;
        e.name = inputs_[ch].displayName(ch);
        e.role = AudioSettings::roleName(inputs_[ch].role);
        if (inputs_[ch].role == InputRole::Mic) {
            for (const AnalysisChannel &a : analysisChannels())
                if (a.input == ch) {
                    if (!a.micName.isEmpty())
                        e.role += QStringLiteral(" · ") + a.micName;
                    e.role += QLatin1Char('\n') + a.micAccuracy;
                }
            e.warning = recalibrationWarning(ch);
        }
        e.color = inputs_[ch].shownColor(ch);
        e.colorEditable = true;
        e.autoColor = !inputs_[ch].color.isValid();
        e.visible = rta_->isTraceVisible(ch);
        entries.append(e);
        if (inputs_[ch].role == InputRole::Mic)
            ++micCount;
    }
    channels_->setEntries(entries);
    channels_->setAverageCard(mode_ == 0 && micCount >= 2, rta_->isAverageVisible(), theme::color::text);
    // Show all input cards without scrolling (up to a limit). New cards become
    // visible only after this returns, so measure a moment later.
    QTimer::singleShot(0, this, [this] {
        channels_->layout()->activate();
        const int w = std::max(channels_->width(), 240);
        QLayout *l = channels_->layout();
        const int h = l->hasHeightForWidth() ? l->heightForWidth(w) : l->sizeHint().height();
        inputsScroll_->setMinimumHeight(std::min(h, 380));
    });
    const bool none = meterChannels_.isEmpty() && engine_.isRunning() && engine_.info().inputChannels > 0;
    channels_->setEmptyText(none ? tr("All inputs are set to \"Not used\". Choose a use for an input in I/O setup.")
                                 : QString());
}

void MainWindow::setPaused(bool paused)
{
    paused_ = paused;
    spl_->setDisplayPaused(paused);
    updatePauseText();
    updateMessage();
}

void MainWindow::updatePauseText()
{
    pauseButton_->setChecked(paused_);
    pauseButton_->setIcon(graphIcon(paused_ ? GraphIcon::Play : GraphIcon::Pause));
    pauseButton_->setToolTip(paused_ ? tr("The display is paused. Press to show the live measurement again.")
                                     : tr("Freezes the graphs and values on the screen; the measurement goes on."));
}

void MainWindow::toggleFullScreen()
{
    if (isFullScreen()) {
        leaveFullScreen();
    } else {
        geometryBeforeFullScreen_ = saveGeometry();  // size, place and maximised state
        showFullScreen();
    }
}

void MainWindow::leaveFullScreen()
{
    showNormal();
    // Back to the window as it was (Windows would otherwise give a smaller, normal window).
    if (!geometryBeforeFullScreen_.isEmpty())
        restoreGeometry(geometryBeforeFullScreen_);
}

void MainWindow::updateFullScreenText()
{
    const bool full = isFullScreen();
    fullScreenAction_->setChecked(full);
    fullScreenButton_->setToolTip(full ? tr("Back to a normal window (F11 or Esc).") : tr("Use the whole screen (F11)."));
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape && isFullScreen()) {
        leaveFullScreen();
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::setMode(int mode)
{
    mode_ = std::clamp(mode, 0, 4);
    modeGroup_->button(mode_)->setChecked(true);
    // The custom screen borrows the graphs of the others while it is shown.
    if (mode_ != 4)
        custom_->deactivate();
    stack_->setCurrentIndex(mode_);
    if (mode_ == 4)
        custom_->activate();
    if (arrangeAction_)
        arrangeAction_->setEnabled(mode_ <= 2);
    tracesBox_->setVisible(mode_ == 1);
    QSettings().setValue(QStringLiteral("ui/mode"), mode_);
    // Every measurement is fed all the time, so the newly shown one is already
    // current (and stays as it was while paused).
    if (!inputs_.isEmpty())
        updateMeterLabels();
    modeHelp_->setTopic(mode_ == 0   ? HelpTopic::ModeSpectrum
                       : mode_ == 1 ? HelpTopic::ModeTransfer
                       : mode_ == 2 ? HelpTopic::ModeSpl
                       : mode_ == 3 ? HelpTopic::ModeImpulse
                                    : HelpTopic::ModeCustom);
}

void MainWindow::updateSummary()
{
    if (engine_.isRunning()) {
        const auto &info = engine_.info();
        QStringList parts;
        parts << tr("Input: %1").arg(config_.inputDevice.isEmpty() ? tr("none") : config_.inputDevice);
        parts << tr("Output: %1").arg(config_.outputDevice.isEmpty() ? tr("none") : config_.outputDevice);
        parts << tr("%1 kHz").arg(QLocale().toString(info.sampleRate / 1000.0, 'g', 4));
        parts << tr("buffer %1").arg(info.bufferFrames);
        summaryLabel_->setText(parts.join(QStringLiteral("  ·  ")));
        summaryLabel_->setToolTip(summaryLabel_->text());
        audioButton_->setText(tr("■  Stop"));
        pauseButton_->setEnabled(true);
    } else {
        pauseButton_->setEnabled(false);
        if (paused_)
            setPaused(false);
        summaryLabel_->setText(tr("Measurement is stopped."));
        summaryLabel_->setToolTip(QString());
        audioButton_->setText(tr("▶  Measure"));
    }
    audioButton_->setChecked(engine_.isRunning());
}

void MainWindow::updateMessage()
{
    switch (problem_) {
    case Problem::OpenFailed:
        showMessage(Error,
                    tr("The audio interface could not be opened. Check that it is connected and not "
                       "used by another program, or choose another one.") +
                        (problemDetail_.isEmpty() ? QString() : QStringLiteral("\n") + problemDetail_),
                    tr("I/O setup…"), OpenSettings);
        return;
    case Problem::DeviceNotFound:
        showMessage(Error,
                    config_.isValid()
                        ? tr("The audio interface \"%1\" was not found. Connect it, or choose another one.")
                              .arg(config_.inputDevice.isEmpty() ? config_.outputDevice : config_.inputDevice)
                        : tr("No audio interface was found. Connect one and check that its driver is installed."),
                    tr("I/O setup…"), OpenSettings);
        return;
    case Problem::StreamLost:
        showMessage(Error, tr("The audio interface stopped working. It may have been disconnected."),
                    tr("Measure again"), RestartAudio);
        return;
    case Problem::DifferentDevices:
        showMessage(Error,
                    tr("The input \"%1\" and the output \"%2\" are different devices. Choose the same device for "
                       "both in I/O setup: two devices run on different word clocks, and the measurement would drift.")
                        .arg(config_.inputDevice, config_.outputDevice),
                    tr("I/O setup…"), OpenSettings);
        return;
    case Problem::None:
        break;
    }
    if (noticeUntilMs_ >= 0 && clock_.elapsed() < noticeUntilMs_) {
        showMessage(Info, notice_, QString(), NoAction);
        return;
    }
    if (!engine_.isRunning()) {
        showMessage(Info, QString(), QString(), NoAction);
        return;
    }

    const qint64 now = clock_.elapsed();
    for (int ch : meterChannels_)
        if (lastClipMs_[ch] >= 0 && now - lastClipMs_[ch] < kClipShowMs) {
            showMessage(Warning,
                        tr("%1 is clipping (too loud). Turn the input gain down on your audio interface.")
                            .arg(inputs_[ch].displayName(ch)),
                        QString(), NoAction);
            return;
        }
    for (int ch : meterChannels_)
        if (inputs_[ch].role == InputRole::Mic &&
            advisors_[ch].advice(now) == ap::analysis::LevelAdvisor::Advice::NearClip) {
            showMessage(Warning,
                        tr("%1 is close to clipping (peaks above −3 dBFS). Turn the input gain down a little to "
                           "keep some headroom.")
                            .arg(inputs_[ch].displayName(ch)),
                        QString(), NoAction);
            return;
        }
    if (now - startedMs_ > kNoSignalAfterMs) {
        for (int ch : meterChannels_)
            if (inputs_[ch].role == InputRole::Mic &&
                (lastSoundMs_[ch] < 0 || now - lastSoundMs_[ch] > kNoSignalAfterMs)) {
                showMessage(Warning,
                            tr("No sound from %1 (measurement mic). Check the cable, the input number, the "
                               "input gain and phantom power (48V) if your microphone needs it.")
                                .arg(inputs_[ch].displayName(ch)),
                            tr("I/O setup…"), OpenSettings);
                return;
            }
    }
    for (int ch : meterChannels_) {
        if (inputs_[ch].role != InputRole::Mic)
            continue;
        const auto &a = advisors_[ch];
        const QString name = inputs_[ch].displayName(ch);
        switch (a.advice(now)) {
        case ap::analysis::LevelAdvisor::Advice::TooLow:
            showMessage(Warning,
                        tr("%1 is too low while the generator plays (%2 dBFS). Turn the input gain up, or raise "
                           "the output level. Aim for peaks between −20 and −6 dBFS.")
                            .arg(name)
                            .arg(a.playingDb(), 0, 'f', 0),
                        QString(), NoAction);
            return;
        case ap::analysis::LevelAdvisor::Advice::Buried:
            showMessage(Warning,
                        tr("%1: the measuring sound is only %2 dB above the background noise. Transfer functions "
                           "and impulse responses will be inaccurate: raise the output level (20 dB or more "
                           "above the noise is good).")
                            .arg(name)
                            .arg(a.playingDb() - a.backgroundDb(), 0, 'f', 0),
                        QString(), NoAction);
            return;
        case ap::analysis::LevelAdvisor::Advice::GainChanged:
            showMessage(Warning,
                        tr("The background noise of %1 changed suddenly. If you turned the input gain, the SPL "
                           "calibration no longer holds: calibrate again.")
                            .arg(name),
                        QString(), NoAction);
            return;
        default:
            break;
        }
    }
    // Transfer function shown: a reference without signal, or no coherence.
    if (mode_ == 1 && !paused_) {
        const QString problem = transfer_->problemText();
        if (!problem.isEmpty()) {
            showMessage(Warning, problem, tr("I/O setup…"), OpenSettings);
            return;
        }
    }
    if (lastDropoutMs_ >= 0 && now - lastDropoutMs_ < kDropoutShowMs) {
        showMessage(Warning,
                    tr("Audio dropouts happened. If this repeats, choose a larger buffer size in I/O setup."),
                    tr("I/O setup…"), OpenSettings);
        return;
    }
    if (paused_) {
        showMessage(Info,
                    tr("Display paused: the graphs and values stay as they are. The measurement goes on (Leq and "
                       "sound level logs keep counting). Press ▶ Resume to see it live again."),
                    QString(), NoAction);
        return;
    }
    showMessage(Info, QString(), QString(), NoAction);
}

void MainWindow::showMessage(int severity, const QString &text, const QString &actionText, int action)
{
    if (text.isEmpty()) {
        // No message: an empty, quiet bar keeps its place.
        const QString quiet = QStringLiteral("#messageBar { background: transparent; border: none; }");
        if (messageBar_->styleSheet() != quiet)
            messageBar_->setStyleSheet(quiet);
        messageLabel_->clear();
        messageLabel_->setToolTip(QString());
        messageLabel_->hide();
        summaryLabel_->show();
        messageButton_->hide();
        messageAction_ = NoAction;
        return;
    }
    const QColor c = severity == Error ? theme::color::error
                     : severity == Warning ? theme::color::warning
                                           : theme::color::info;
    summaryLabel_->hide();
    messageLabel_->show();
    const QString style =
        QStringLiteral("#messageBar { background: rgba(%1, %2, %3, 0.14); border: 1px solid %4; border-radius: 8px; }")
            .arg(c.red()).arg(c.green()).arg(c.blue()).arg(c.name());
    if (messageBar_->styleSheet() != style)
        messageBar_->setStyleSheet(style);
    if (messageLabel_->text() != text) {
        messageLabel_->setText(text);
        messageLabel_->setToolTip(text);  // the whole text, should it not fit
    }
    messageButton_->setText(actionText);
    messageButton_->setVisible(action != NoAction);
    messageAction_ = action;
    messageBar_->show();
}

void MainWindow::runMessageAction()
{
    if (messageAction_ == OpenSettings)
        openAudioSettings();
    else if (messageAction_ == RestartAudio)
        startAudio();
}

void MainWindow::retranslateUi()
{
    updatePauseText();
    setWindowTitle(QStringLiteral("AudioProbe"));
    fileMenu_->setTitle(tr("&File"));
    quitAction_->setText(tr("&Quit"));
    openSessionAction_->setText(tr("&Open session…"));
    saveSessionAction_->setText(tr("&Save session…"));
    screenshotAction_->setText(tr("Save the graphs as &PNG…"));
    reportAction_->setText(tr("Save a &report as PDF…"));
    openSessionAction_->setToolTip(tr("Opens saved measurement settings, screen arrangement and traces."));
    saveSessionAction_->setToolTip(tr("Saves the measurement settings, the screen arrangement and the traces in one "
                                      "file, to continue later or on another computer."));
    screenshotAction_->setToolTip(tr("Saves the measurement area (tabs, settings and graphs) as a picture."));
    reportAction_->setToolTip(tr("Saves a PDF with everything measured: the date, the audio interface, the "
                                 "microphones and their calibration, and for each measurement its settings, graphs "
                                 "and all values."));
    settingsMenu_->setTitle(tr("&Settings"));
    audioSettingsAction_->setText(tr("&I/O setup…"));
    micsAction_->setText(tr("&Measurement mic settings…"));
    splAction_->setText(tr("&SPL calibration…"));
    compareAction_->setText(tr("&Comparison and relative calibration…"));
    languageMenu_->setTitle(tr("&Language"));
    setupGuideAction_->setText(tr("Set&up wizard…"));
    helpMenu_->setTitle(tr("&Help"));
    manualAction_->setText(tr("&User manual"));
    aboutAction_->setText(tr("&About AudioProbe"));
    toolsMenu_->setTitle(tr("&Tools"));
    timerAction_->setText(tr("&Timer…"));
    timerAction_->setToolTip(tr("Captures a measurement at a set interval, or records a sound level log at set times."));
    webAction_->setText(tr("&Web viewer…"));
    webAction_->setToolTip(tr("Shows the measurement in a browser on a phone, tablet or computer on the same network."));
    updateWebChip();
    toolsMenu_->setToolTipsVisible(true);
    updateTimerChip();

    settingsButton_->setText(tr("I/O setup…"));
    inputsTitle_->setText(tr("Inputs"));
    spectrumTab_->setText(tr("Spectrum"));
    transferTab_->setText(tr("Transfer function"));
    splTab_->setText(tr("Sound level"));
    impulseTab_->setText(tr("Impulse response"));
    customTab_->setText(tr("Custom"));
    purposeButton_->setText(tr("Choose by purpose…"));
    theme::fitText(purposeButton_);
    tracesTitle_->setText(tr("Traces"));
    captureButton_->setText(tr("＋  Capture"));
    captureButton_->setToolTip(tr("Keep the current result as a trace, to compare with later measurements."));
    viewMenu_->setTitle(tr("&View"));
    splWindowAction_->setText(tr("SPL meters in a separate window"));
    arrangeAction_->setText(tr("Order of the graphs on this screen…"));
    fullScreenAction_->setText(tr("&Full screen"));
    updateFullScreenText();
    // No status bar (room for the graphs): the version is in Help > About.
    statusBar()->hide();
    for (QAction *a : languageGroup_->actions())
        a->setChecked(a->data().toString() == language_->current());

    if (!inputs_.isEmpty())
        updateMeterLabels();
    updateSummary();
    updateMessage();
}

// The manual is installed next to the program (Windows: <exe>/manual) or in the
// shared data folder (Linux: <prefix>/share/audioprobe/manual). It opens in the
// default browser, in the language of the screens.
void MainWindow::openManual()
{
    const QString file = language_->current() == QLatin1String("ja") ? QStringLiteral("manual_ja.html")
                                                                      : QStringLiteral("manual_en.html");
    const QString app = QCoreApplication::applicationDirPath();
    const QStringList folders{app + QStringLiteral("/manual"), app + QStringLiteral("/../share/audioprobe/manual")};
    for (const QString &folder : folders) {
        const QString path = QDir(folder).absoluteFilePath(file);
        if (QFile::exists(path) && QDesktopServices::openUrl(QUrl::fromLocalFile(path)))
            return;
    }
    QMessageBox::warning(this, tr("User manual"),
                         tr("The user manual was not found. Install AudioProbe again to restore it."));
}

void MainWindow::showAbout()
{
    AboutDialog dlg(this);
    dlg.exec();
}

void MainWindow::openTimer()
{
    if (!timerDialog_) {
        auto *dlg = new TimerDialog(
            autoTimer_, [this](const TimerPlan &plan, QString *error) { return startTimerPlan(plan, error); }, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        timerDialog_ = dlg;
    }
    timerDialog_->show();
    timerDialog_->raise();
    timerDialog_->activateWindow();
}

bool MainWindow::startTimerPlan(const TimerPlan &plan, QString *error)
{
    auto fail = [&](const QString &why) {
        if (error)
            *error = why;
        return false;
    };
    if (!engine_.isRunning())
        return fail(tr("Start the measurement (▶ Measure) first."));
    bool mic = false;
    for (int ch : meterChannels_)
        mic = mic || inputs_[ch].role == InputRole::Mic;
    switch (plan.target) {
    case TimerTarget::Spectrum:
        if (meterChannels_.isEmpty())
            return fail(tr("No input is in use. Choose a use for an input in I/O setup."));
        break;
    case TimerTarget::Transfer:
        if (!transfer_->hasReference())
            return fail(tr("The transfer function needs an input set to \"Reference signal\" and one set to "
                           "\"Measurement mic\" (I/O setup)."));
        break;
    case TimerTarget::SoundLevel:
        if (!mic)
            return fail(tr("No input is set to \"Measurement mic\"."));
        break;
    case TimerTarget::Impulse: {
        if (!mic)
            return fail(tr("No input is set to \"Measurement mic\"."));
        if (engine_.info().outputChannels == 0)
            return fail(tr("No output: choose an output device in I/O setup."));
        // Sound comes out of the loudspeakers, also when nobody is there.
        const QString text =
            tr("The impulse response will be measured %n time(s). Each time, the sweep (or noise) is played at the "
               "output level of the signal generator, on its outputs:\n\n%1\n\nCheck the level and that nobody "
               "is near the loudspeakers with ear protection off. Start?",
               nullptr, plan.count)
                .arg(generator_->reportLine());
        if (QMessageBox::question(timerDialog_ ? static_cast<QWidget *>(timerDialog_) : this, tr("Timer"), text) !=
            QMessageBox::Yes)
            return fail(QString());
        break;
    }
    }
    if (!autoTimer_->start(plan, error))
        return false;
    switch (plan.target) {
    case TimerTarget::Spectrum: setMode(0); break;
    case TimerTarget::Transfer: setMode(1); break;
    case TimerTarget::Impulse: setMode(3); break;
    case TimerTarget::SoundLevel: break;
    }
    return true;
}

bool MainWindow::timerCapture(TimerTarget target, int run, const QString &folder, QString *error)
{
    const QString number = QStringLiteral("%1").arg(run, 3, 10, QLatin1Char('0'));
    if (target == TimerTarget::Transfer) {
        const QList<StoredTrace> added = transfer_->captureQuiet(tr("Timer %1").arg(run));
        if (added.isEmpty()) {
            if (error)
                *error = tr("There was no result to capture: is the signal generator on?");
            return false;
        }
        for (const StoredTrace &t : added) {
            QString name = t.mic;
            name.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>|]")), QStringLiteral("_"));
            if (!tracetools::exportTrace(QDir(folder).filePath(QStringLiteral("transfer-%1-%2.csv").arg(number, name)),
                                         t, true, error))
                return false;
        }
        return true;
    }
    // Spectrum: the band level tables in one CSV file.
    const QList<ReportTable> tables = rta_->bandTables();
    if (tables.isEmpty()) {
        if (error)
            *error = tr("There was no spectrum to save yet.");
        return false;
    }
    const auto field = [](QString s) {
        if (s.contains(QLatin1Char(',')) || s.contains(QLatin1Char('"')))
            s = QLatin1Char('"') + s.replace(QLatin1Char('"'), QStringLiteral("\"\"")) + QLatin1Char('"');
        return s;
    };
    QString text;
    QTextStream out(&text);
    out << "\xEF\xBB\xBF";  // byte order mark: spreadsheets then read UTF-8 names correctly
    out << field(tr("Spectrum, timer capture %1").arg(run)) << '\n';
    out << field(QDateTime::currentDateTime().toString(Qt::ISODate)) << '\n';
    for (const ReportTable &t : tables) {
        out << '\n' << field(t.title) << '\n';
        for (const QStringList &row : t.rows) {
            QStringList cells;
            for (const QString &c : row)
                cells << field(c == QStringLiteral("—") ? QString() : c);
            out << cells.join(QLatin1Char(',')) << '\n';
        }
    }
    out.flush();
    QSaveFile file(QDir(folder).filePath(QStringLiteral("spectrum-%1.csv").arg(number)));
    if (!file.open(QIODevice::WriteOnly) || file.write(text.toUtf8()) < 0 || !file.commit()) {
        if (error)
            *error = file.errorString();
        return false;
    }
    return true;
}

void MainWindow::updateTimerChip()
{
    const bool running = autoTimer_ && autoTimer_->isRunning();
    if (timerChip_) {
        timerChip_->setVisible(running);
        timerChipHelp_->setVisible(running);
        if (running)
            timerChip_->setText(tr("Timer: %1").arg(autoTimer_->statusText()));
        timerChip_->setToolTip(tr("The timer is running. Click to see or stop it."));
    }
}

void MainWindow::openWebViewer()
{
    if (!webDialog_) {
        auto *dlg = new WebViewerDialog(remote_, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        webDialog_ = dlg;
    }
    webDialog_->show();
    webDialog_->raise();
    webDialog_->activateWindow();
}

void MainWindow::updateWebChip()
{
    if (!webChip_)
        return;
    const bool on = remote_ && remote_->isRunning();
    webChip_->setVisible(on);
    webChipHelp_->setVisible(on);
    if (on)
        webChip_->setText(tr("Web viewer: %n browser(s)", nullptr, remote_->viewers()));
    webChip_->setToolTip(tr("The web viewer is on. Click to see the code or turn it off."));
}

namespace {
// The timer plan a browser starts: the settings last used on the timer screen.
TimerPlan savedTimerPlan()
{
    QSettings s;
    TimerPlan p;
    p.target = static_cast<TimerTarget>(s.value(QStringLiteral("timer/target"), static_cast<int>(TimerTarget::Transfer)).toInt());
    p.intervalSeconds = s.value(QStringLiteral("timer/interval"), 60).toInt();
    p.count = s.value(QStringLiteral("timer/count"), 10).toInt();
    p.folder = AutoTimer::folderFor(s.value(QStringLiteral("timer/folder"), AutoTimer::defaultBase()).toString(), p.target);
    return p;
}
bool browserMayStart(TimerTarget t) { return t == TimerTarget::Transfer || t == TimerTarget::Spectrum; }
}  // namespace

QJsonObject MainWindow::webState() const
{
    QJsonObject o;
    o[QStringLiteral("lang")] = language_->current();
    o[QStringLiteral("measuring")] = engine_.isRunning();
    o[QStringLiteral("device")] = engine_.isRunning() ? config_.inputDevice : QString();
    const bool timed = autoTimer_->isRunning();
    o[QStringLiteral("timer")] = QJsonObject{
        {QStringLiteral("running"), timed},
        {QStringLiteral("text"), timed ? AutoTimer::targetName(autoTimer_->plan().target) + QStringLiteral(" · ") +
                                             autoTimer_->statusText()
                                       : QString()},
        {QStringLiteral("message"), autoTimer_->lastMessage()},
        {QStringLiteral("canStart"), engine_.isRunning() && browserMayStart(savedTimerPlan().target)}};
    o[QStringLiteral("log")] = QJsonObject{{QStringLiteral("recording"), spl_->isRecording()},
                                           {QStringLiteral("canRecord"), spl_->hasMics()}};
    if (engine_.isRunning()) {
        o[QStringLiteral("spl")] = spl_->webState();
        o[QStringLiteral("spectrum")] = rta_->webState();
        o[QStringLiteral("transfer")] = transfer_->webState();
    }
    return o;
}

QJsonObject MainWindow::webAction(const QString &action)
{
    auto result = [](bool ok, const QString &message) {
        return QJsonObject{{QStringLiteral("ok"), ok}, {QStringLiteral("message"), message}};
    };
    if (action == QLatin1String("capture")) {
        const QList<StoredTrace> added = transfer_->captureQuiet(QString());
        if (added.isEmpty())
            return result(false, tr("There is no result to capture yet. Start the measurement and the signal "
                                    "generator first."));
        return result(true, tr("%n trace(s) captured.", nullptr, static_cast<int>(added.size())));
    }
    if (action == QLatin1String("logStart")) {
        if (!spl_->startRecordingQuiet())
            return result(false, tr("No input is set to \"Measurement mic\"."));
        return result(true, tr("The sound level log is recording."));
    }
    if (action == QLatin1String("logStop")) {
        spl_->stopRecording();
        return result(true, tr("The sound level log was stopped and saved."));
    }
    if (action == QLatin1String("timerStop")) {
        autoTimer_->stop();
        return result(true, autoTimer_->lastMessage());
    }
    if (action == QLatin1String("timerStart")) {
        const TimerPlan plan = savedTimerPlan();
        // Sound from the loudspeakers and times to choose: only at the computer.
        if (!browserMayStart(plan.target))
            return result(false, tr("This timer (%1) can only be started in AudioProbe.")
                                     .arg(AutoTimer::targetName(plan.target)));
        QString error;
        if (!startTimerPlan(plan, &error))
            return result(false, error);
        return result(true, AutoTimer::targetName(plan.target) + QStringLiteral(" · ") + autoTimer_->statusText());
    }
    return result(false, tr("Unknown request."));
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    if (event->type() == QEvent::WindowStateChange && fullScreenButton_)
        updateFullScreenText();
    QMainWindow::changeEvent(event);
}

}  // namespace ap::app
