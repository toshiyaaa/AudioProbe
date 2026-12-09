// SPDX-License-Identifier: GPL-3.0-only
#include "app/ImpulsePanel.h"

#include "analysis/Assessment.h"
#include "analysis/ImpulseResponse.h"
#include "app/FlowLayout.h"
#include "app/HelpButton.h"
#include "app/Report.h"
#include "app/Theme.h"
#include "app/GraphWindow.h"
#include "app/GraphZoom.h"
#include "app/TimeGraph.h"
#include "app/WaterfallView.h"
#include "analysis/Waterfall.h"
#include "app/WavFile.h"
#include "dsp/Generator.h"
#include "dsp/OctaveBands.h"

#include <QComboBox>
#include <QDate>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QScrollArea>
#include <QScrollBar>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QSettings>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QTableWidget>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {

QString key(const char *name) { return QStringLiteral("impulse/") + QLatin1String(name); }

QString bandName(double centerHz)
{
    return QString::fromStdString(dsp::nominalLabel(centerHz)) + QStringLiteral(" Hz");
}

QString hzText(double hz)
{
    if (hz >= 1000.0)
        return QString::number(hz / 1000.0, 'g', 3) + QStringLiteral("k");
    return QString::number(hz, 'g', 4);
}

QString bandName(const analysis::BandResult &b, bool custom)
{
    if (!custom)
        return bandName(b.centerHz);
    return hzText(b.lowHz) + QStringLiteral("–") + hzText(b.highHz) + QStringLiteral(" Hz");
}

// "100-400, 400-1.6k" -> bands. Empty on a mistake.
std::vector<std::pair<double, double>> parseBands(QString text)
{
    std::vector<std::pair<double, double>> out;
    text.replace(QChar(0x2013), QLatin1Char('-')).replace(QChar(0x301c), QLatin1Char('-')).replace(QChar(0xff5e), QLatin1Char('-'));
    const QStringList parts = text.split(QRegularExpression(QStringLiteral("[,;、\\n]+")), Qt::SkipEmptyParts);
    auto number = [](QString s, bool *ok) {
        s = s.trimmed().toLower();
        s.remove(QStringLiteral("hz"));
        double mul = 1;
        if (s.endsWith(QLatin1Char('k'))) {
            mul = 1000;
            s.chop(1);
        }
        return s.trimmed().toDouble(ok) * mul;
    };
    for (const QString &p : parts) {
        const QStringList lh = p.split(QLatin1Char('-'));
        if (lh.size() != 2)
            return {};
        bool ok1 = false, ok2 = false;
        const double lo = number(lh[0], &ok1), hi = number(lh[1], &ok2);
        if (!ok1 || !ok2 || lo < 10 || hi > 24000 || hi < lo * 1.1)
            return {};
        out.emplace_back(lo, hi);
    }
    return out;
}

QString bandsText(const std::vector<std::pair<double, double>> &bands)
{
    QStringList parts;
    for (const auto &[lo, hi] : bands)
        parts << hzText(lo) + QLatin1Char('-') + hzText(hi);
    return parts.join(QStringLiteral(", "));
}

}  // namespace

ImpulsePanel::ImpulsePanel(QWidget *parent) : QWidget(parent)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(8);

    auto makeRow = [&](FlowLayout **flow) {
        auto *box = new QWidget(this);
        *flow = new FlowLayout(box, 14, 8);
        (*flow)->setContentsMargins(0, 0, 0, 0);
        v->addWidget(box);
        return box;
    };
    FlowLayout *row1 = nullptr, *row2 = nullptr;
    QWidget *box1 = makeRow(&row1);
    auto group = [&](QWidget *box, FlowLayout *row, std::initializer_list<QWidget *> ws) {
        auto *w = new QWidget(box);
        auto *h = new QHBoxLayout(w);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        for (QWidget *x : ws) {
            x->setParent(w);
            h->addWidget(x, 0, Qt::AlignVCenter);
        }
        row->addWidget(w);
        return w;
    };
    auto combo = [&](QLabel **label, QComboBox **c) {
        *label = new QLabel(this);
        *c = new QComboBox(this);
    };

    combo(&signalLabel_, &signalCombo_);
    signalCombo_->addItem(QString(), 0);
    signalCombo_->addItem(QString(), 1);
    signalCombo_->setCurrentIndex(QSettings().value(key("signal"), 0).toInt() == 1 ? 1 : 0);
    combo(&sweepLabel_, &sweepCombo_);
    for (int s : {1, 2, 5, 10, 20})
        sweepCombo_->addItem(QString(), s);
    sweepCombo_->setCurrentIndex(std::max(0, sweepCombo_->findData(QSettings().value(key("sweepSeconds"), 5).toInt())));
    combo(&tailLabel_, &tailCombo_);
    for (int s : {1, 2, 4, 8})
        tailCombo_->addItem(QString(), s);
    tailCombo_->setCurrentIndex(std::max(0, tailCombo_->findData(QSettings().value(key("tailSeconds"), 2).toInt())));
    combo(&bandsLabel_, &bandsCombo_);
    bandsCombo_->addItem(QString(), 1);
    bandsCombo_->addItem(QString(), 3);
    bandsCombo_->addItem(QString(), 0);
    customBands_ = parseBands(QSettings().value(key("customBands"), QStringLiteral("100-400, 400-1.6k, 1.6k-6.4k")).toString());
    {
        int f = QSettings().value(key("fraction"), 1).toInt();
        if (f == 0 && customBands_.empty())
            f = 1;
        bandsCombo_->setCurrentIndex(std::max(0, bandsCombo_->findData(f)));
        lastBandsIndex_ = bandsCombo_->currentIndex();
    }
    measureButton_ = new QPushButton(this);
    theme::secondary(measureButton_);
    measureButton_->setProperty("accent", true);
    openButton_ = new QPushButton(this);
    theme::secondary(openButton_);
    saveButton_ = new QPushButton(this);
    theme::secondary(saveButton_);
    status_ = new QLabel(this);
    status_->setWordWrap(true);
    status_->setMinimumWidth(240);

    group(box1, row1, {captionRow(this, signalLabel_, new HelpButton(HelpTopic::ImpSignal, this)), signalCombo_});
    group(box1, row1, {captionRow(this, sweepLabel_, new HelpButton(HelpTopic::ImpSweep, this)), sweepCombo_});
    group(box1, row1, {captionRow(this, tailLabel_, new HelpButton(HelpTopic::ImpTail, this)), tailCombo_});
    group(box1, row1, {captionRow(this, bandsLabel_, new HelpButton(HelpTopic::ImpBands, this)), bandsCombo_});
    group(box1, row1, {measureButton_, new HelpButton(HelpTopic::ImpMeasure, this)});
    group(box1, row1, {openButton_, new HelpButton(HelpTopic::ImpOpen, this)});
    group(box1, row1, {saveButton_, new HelpButton(HelpTopic::ImpSave, this)});
    group(box1, row1, {status_});

    QWidget *box2 = makeRow(&row2);
    combo(&resultLabel_, &resultCombo_);
    combo(&viewLabel_, &viewCombo_);
    viewCombo_->addItem(QString(), 0);
    viewCombo_->addItem(QString(), 1);
    viewCombo_->addItem(QString(), 2);
    viewCombo_->setCurrentIndex(std::clamp(QSettings().value(key("view"), 0).toInt(), 0, 2));
    combo(&bandLabel_, &bandCombo_);
    summary_ = new QLabel(this);
    summary_->setTextFormat(Qt::RichText);
    group(box2, row2, {captionRow(this, resultLabel_, new HelpButton(HelpTopic::ImpResult, this)), resultCombo_});
    group(box2, row2, {captionRow(this, viewLabel_, new HelpButton(HelpTopic::ImpView, this)), viewCombo_});
    group(box2, row2, {captionRow(this, bandLabel_, new HelpButton(HelpTopic::ImpBand, this)), bandCombo_});
    group(box2, row2, {summary_, new HelpButton(HelpTopic::ImpSummary, this)});

    auto *split = new QSplitter(Qt::Vertical, this);
    split->setChildrenCollapsible(false);
    split->setHandleWidth(10);
    graphs_ = new QStackedWidget(split);
    graph_ = new TimeGraph(graphs_);
    graph_->setTitle(QString(), graphCorner(graph_, {new HelpButton(HelpTopic::ImpGraph, graph_), graph_->zoom()->buttons()}));
    graph_->setMinimumHeight(200);
    waterfall_ = new WaterfallView(graphs_);
    waterfall_->setTitle(QString(), new HelpButton(HelpTopic::ImpWaterfall, waterfall_));
    graphs_->addWidget(graph_);
    graphs_->addWidget(waterfall_);
    auto *tableBox = new QWidget(split);
    auto *tv = new QVBoxLayout(tableBox);
    tv->setContentsMargins(0, 0, 0, 0);
    tv->setSpacing(4);
    auto *tableHead = new QHBoxLayout;
    auto *tableTitle = new QLabel(tableBox);
    theme::sectionTitle(tableTitle);
    tableTitle->setObjectName(QStringLiteral("impTableTitle"));
    tableHead->addWidget(tableTitle);
    tableHead->addWidget(new HelpButton(HelpTopic::ImpTable, tableBox));
    tableHead->addStretch(1);
    tv->addLayout(tableHead);
    table_ = new QTableWidget(tableBox);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionMode(QAbstractItemView::NoSelection);
    table_->setMinimumHeight(150);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setMinimumSectionSize(64);
    // The table (as wide as its columns) and, beside it, what the values say.
    auto *tableRow = new QHBoxLayout;
    tableRow->setSpacing(10);
    tableRow->addWidget(table_, 3);
    auto *assessBox = new QFrame(tableBox);
    theme::card(assessBox);
    auto *av = new QVBoxLayout(assessBox);
    av->setContentsMargins(10, 6, 10, 6);
    av->setSpacing(4);
    auto *assessHead = new QHBoxLayout;
    assessmentTitle_ = new QLabel(assessBox);
    theme::sectionTitle(assessmentTitle_);
    assessHead->addWidget(assessmentTitle_);
    assessHead->addWidget(new HelpButton(HelpTopic::ImpAssessment, assessBox));
    assessHead->addStretch(1);
    av->addLayout(assessHead);
    auto *assessScroll = new QScrollArea(assessBox);
    assessScroll->setFrameShape(QFrame::NoFrame);
    assessScroll->setWidgetResizable(true);
    assessScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    assessment_ = new QLabel;
    assessment_->setTextFormat(Qt::RichText);
    assessment_->setWordWrap(true);
    assessment_->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    assessment_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    assessScroll->setWidget(assessment_);
    av->addWidget(assessScroll, 1);
    assessBox->setMinimumWidth(320);
    tableRow->addWidget(assessBox, 2);
    tv->addLayout(tableRow, 1);
    split->addWidget(graphs_);
    split->addWidget(tableBox);
    split->setStretchFactor(0, 3);
    split->setStretchFactor(1, 2);
    // The graph gets most of the height; the table scrolls.
    split->setSizes({3000, 1300});
    table_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Ignored);
    v->addWidget(split, 1);

    progress_ = new QTimer(this);
    progress_->setInterval(200);
    connect(progress_, &QTimer::timeout, this, [this] { updateUi(); });

    connect(measureButton_, &QPushButton::clicked, this, [this] {
        if (state_ == State::Recording)
            cancel();
        else
            startMeasurement();
    });
    connect(openButton_, &QPushButton::clicked, this, &ImpulsePanel::openFile);
    connect(saveButton_, &QPushButton::clicked, this, &ImpulsePanel::saveFile);
    connect(sweepCombo_, &QComboBox::currentIndexChanged, this,
            [this] { QSettings().setValue(key("sweepSeconds"), sweepCombo_->currentData()); });
    connect(tailCombo_, &QComboBox::currentIndexChanged, this,
            [this] { QSettings().setValue(key("tailSeconds"), tailCombo_->currentData()); });
    connect(signalCombo_, &QComboBox::currentIndexChanged, this, [this] {
        QSettings().setValue(key("signal"), signalCombo_->currentIndex());
        updateUi();
    });
    // The user's bands: asked for each time the item is chosen.
    connect(bandsCombo_, &QComboBox::activated, this, [this](int index) {
        if (bandsCombo_->itemData(index).toInt() != 0)
            return;
        if (!chooseCustomBands()) {
            const QSignalBlocker b(bandsCombo_);
            bandsCombo_->setCurrentIndex(lastBandsIndex_);
            return;
        }
        if (!results_.empty() && state_ == State::Idle) {
            std::vector<Result> again = results_;
            analyse(std::move(again));
        }
    });
    connect(bandsCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (bandsCombo_->currentData().toInt() == 0 && customBands_.empty())
            return;  // waits for chooseCustomBands()
        lastBandsIndex_ = bandsCombo_->currentIndex();
        QSettings().setValue(key("fraction"), bandsCombo_->currentData());
        // Analyse the responses again with the new bands.
        if (!results_.empty() && state_ == State::Idle) {
            std::vector<Result> again = results_;
            analyse(std::move(again));
        }
    });
    connect(resultCombo_, &QComboBox::currentIndexChanged, this, [this] {
        updateView();
        updateTable();
        updateUi();
    });
    connect(viewCombo_, &QComboBox::currentIndexChanged, this, [this] {
        QSettings().setValue(key("view"), viewCombo_->currentIndex());
        updateView();
    });
    connect(bandCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (allShown())
            updateCompareTable();
        updateView();
    });
    // A click on a column chooses its band (in the comparison of the mics, the
    // columns are the mics).
    connect(table_, &QTableWidget::cellClicked, this, [this](int, int column) {
        if (!allShown())
            bandCombo_->setCurrentIndex(column);
    });
    connect(table_->horizontalHeader(), &QHeaderView::sectionClicked, this, [this](int column) {
        if (!allShown())
            bandCombo_->setCurrentIndex(column);
    });

    retranslateUi();
}

ImpulsePanel::~ImpulsePanel()
{
    if (gen_ && state_ == State::Recording)
        gen_->cancelOneShot();
    if (worker_)
        worker_->wait();
}

double ImpulsePanel::sweepSeconds() const { return sweepCombo_->currentData().toDouble(); }
double ImpulsePanel::tailSeconds() const { return tailCombo_->currentData().toDouble(); }
ReportSection ImpulsePanel::reportSection()
{
    ReportSection rep;
    rep.kind = ReportKind::Impulse;
    rep.title = tr("Impulse response");
    rep.lines << tr("Signal: %1 · Length: %2 · Decay time: %3")
                     .arg(signalCombo_->currentText(), sweepCombo_->currentText(), tailCombo_->currentText())
              << tr("Bands: %1").arg(fraction() == 0 ? bandsText(customBands_) : bandsCombo_->currentText());
    if (state_ != State::Idle || results_.empty())
        return rep;
    // Every result: switch the view to it, take the pictures, switch back.
    const int oldResult = resultCombo_->currentIndex(), oldView = viewCombo_->currentIndex(),
              oldBand = bandCombo_->currentIndex();
    auto num = [](double v, int digits) { return reportNumber(v, digits); };
    for (int ri = 0; ri < static_cast<int>(results_.size()); ++ri) {
        const Result &res = results_[static_cast<std::size_t>(ri)];
        const analysis::RoomResult &room = res.room;
        if (ri == 0)
            rep.findings << AssessmentText::impulsePeriod();
        if (results_.size() > 1)
            rep.findings << Finding{Finding::Heading, res.name};
        rep.findings << AssessmentText::room(analysis::assessRoom(room));
        ReportTable sum;
        sum.title = tr("%1: overall values").arg(res.name);
        sum.rows << QStringList{tr("Value"), res.name};
        sum.rows << QStringList{tr("Source"), res.source.isEmpty() ? QStringLiteral("—") : res.source}
                 << QStringList{tr("Sample rate (Hz)"), QString::number(res.sampleRate, 'f', 0)}
                 << QStringList{tr("Length (s)"), num(static_cast<double>(res.ir.size()) / res.sampleRate, 2)}
                 << QStringList{tr("STI (reverberation only)"), room.sti >= 0 ? num(room.sti, 2) : QStringLiteral("—")}
                 << QStringList{tr("STIPA (reverberation only)"), room.stipa >= 0 ? num(room.stipa, 2) : QStringLiteral("—")}
                 << QStringList{tr("Direct-to-reverberant ratio (dB)"), num(room.drr, 1)};
        rep.tables << sum;

        {
            const QSignalBlocker b1(resultCombo_), b2(viewCombo_), b3(bandCombo_);
            resultCombo_->setCurrentIndex(ri);
            updateTable();  // also fills the band list
            bandCombo_->setCurrentIndex(bandCombo_->count() - 1);  // all frequencies
            for (int view = 0; view < 3; ++view) {
                viewCombo_->setCurrentIndex(view);
                updateView();
                rep.pictures << ReportPicture{tr("%1: %2").arg(res.name, viewCombo_->itemText(view)),
                                              renderGraph(graphs_, QSize(1400, 560))};
            }
        }
        // The values per band: the table on the screen.
        ReportTable t;
        t.title = tr("%1: values per band").arg(res.name);
        QStringList heads{QString()};
        for (int col = 0; col < table_->columnCount(); ++col)
            heads << (table_->horizontalHeaderItem(col) ? table_->horizontalHeaderItem(col)->text() : QString());
        t.rows << heads;
        for (int row = 0; row < table_->rowCount(); ++row) {
            QStringList line{table_->verticalHeaderItem(row) ? table_->verticalHeaderItem(row)->text() : QString()};
            for (int col = 0; col < table_->columnCount(); ++col)
                line << (table_->item(row, col) ? table_->item(row, col)->text() : QString());
            t.rows << line;
        }
        rep.tables << t;
        // Modulation transfer per octave (for the STI).
        if (room.stiMti.size() == 7) {
            ReportTable m;
            m.title = tr("%1: modulation transfer index per octave band (STI)").arg(res.name);
            QStringList h{QString()}, v{tr("MTI")};
            const char *bands[] = {"125", "250", "500", "1k", "2k", "4k", "8k"};
            for (int b = 0; b < 7; ++b) {
                h << QLatin1String(bands[b]) + QStringLiteral(" Hz");
                v << num(room.stiMti[static_cast<std::size_t>(b)], 2);
            }
            m.rows << h << v;
            rep.tables << m;
        }
    }
    // Several mics: their decay curves together and a table comparing them.
    if (results_.size() >= 2) {
        {
            const QSignalBlocker b1(resultCombo_), b2(viewCombo_), b3(bandCombo_);
            resultCombo_->setCurrentIndex(static_cast<int>(results_.size()));
            viewCombo_->setCurrentIndex(0);
            bandCombo_->setCurrentIndex(-1);
            updateTable();
            bandCombo_->setCurrentIndex(bandCombo_->count() - 1);
            updateTable();
            updateView();
        }
        rep.pictures << ReportPicture{tr("All mics: decay curves"), renderGraph(graphs_, QSize(1400, 560))};
        ReportTable t;
        t.title = tr("All mics compared (all frequencies)");
        QStringList heads{QString()};
        for (int col = 0; col < table_->columnCount(); ++col)
            heads << (table_->horizontalHeaderItem(col) ? table_->horizontalHeaderItem(col)->text() : QString());
        t.rows << heads;
        for (int row = 0; row < table_->rowCount(); ++row) {
            QStringList line{table_->verticalHeaderItem(row) ? table_->verticalHeaderItem(row)->text() : QString()};
            for (int col = 0; col < table_->columnCount(); ++col)
                line << (table_->item(row, col) ? table_->item(row, col)->text() : QString());
            t.rows << line;
        }
        rep.tables << t;
    }
    {
        const QSignalBlocker b1(resultCombo_), b2(viewCombo_), b3(bandCombo_);
        resultCombo_->setCurrentIndex(oldResult);
        viewCombo_->setCurrentIndex(oldView);
        updateTable();
        bandCombo_->setCurrentIndex(std::clamp(oldBand, 0, bandCombo_->count() - 1));
    }
    updateView();
    rep.notes << tr("Values in parentheses: not reliable (too little decay above the background noise, or a decay "
                    "that is not straight). Dynamic range: decay above the background noise. STI and STIPA from the "
                    "impulse response: reverberation only, without background noise and level.");
    return rep;
}

int ImpulsePanel::fraction() const { return bandsCombo_->currentData().toInt(); }
bool ImpulsePanel::noise() const { return signalCombo_->currentData().toInt() == 1; }

bool ImpulsePanel::chooseCustomBands()
{
    bool ok = false;
    QString text = bandsText(customBands_);
    for (;;) {
        text = QInputDialog::getText(this, tr("Your own bands"),
                                     tr("Bands as lowest–highest frequency in Hz, separated by commas.\n"
                                        "Example: 100-400, 400-1.6k, 1.6k-6.4k"),
                                     QLineEdit::Normal, text, &ok);
        if (!ok)
            return false;
        const auto bands = parseBands(text);
        if (!bands.empty()) {
            customBands_ = bands;
            QSettings().setValue(key("customBands"), bandsText(bands));
            QSettings().setValue(key("fraction"), 0);
            lastBandsIndex_ = bandsCombo_->findData(0);
            return true;
        }
        QMessageBox::warning(this, tr("Your own bands"),
                             tr("Write each band as two frequencies with a hyphen (for example 100-400), the higher one "
                                "at least 10 % above the lower one, between 10 Hz and 24 kHz."));
    }
}

void ImpulsePanel::setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels)
{
    if (state_ == State::Recording)
        cancel();
    channels_ = channels;
    sampleRate_ = sampleRate;
    totalChannels_ = totalChannels;
    updateUi();
}

void ImpulsePanel::updateColors(const QList<AnalysisChannel> &channels)
{
    for (auto &c : channels_)
        for (const auto &n : channels)
            if (n.input == c.input)
                c.color = n.color;
    bool changed = false;
    for (auto &r : results_)
        for (const auto &n : channels)
            if (r.input >= 0 && n.input == r.input && r.color != n.shownColor()) {
                r.color = n.shownColor();
                changed = true;
            }
    if (changed)
        showResults();
}

void ImpulsePanel::setGenerator(dsp::Generator *generator)
{
    if (!generator && state_ == State::Recording)
        cancel();
    gen_ = generator;
    updateUi();
}

void ImpulsePanel::cancel()
{
    if (state_ != State::Recording)
        return;
    if (gen_)
        gen_->cancelOneShot();
    state_ = State::Idle;
    progress_->stop();
    recorded_.clear();
    status_->setText(tr("The measurement was stopped."));
    updateUi();
    emit measurementEnded(false);
}

bool ImpulsePanel::startTimed(QString *error)
{
    if (state_ != State::Idle) {
        if (error)
            *error = tr("A measurement is still running.");
        return false;
    }
    status_->clear();
    startMeasurement();
    if (state_ == State::Recording)
        return true;
    if (error)
        *error = status_->text().isEmpty() ? tr("The measurement could not start.") : status_->text();
    return false;
}

bool ImpulsePanel::exportResults(const QString &dir, int run, const QString &summaryCsv, QString *error) const
{
    if (results_.empty()) {
        if (error)
            *error = tr("There is no result.");
        return false;
    }
    const bool header = !QFileInfo::exists(summaryCsv);
    QFile csv(summaryCsv);
    if (!csv.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        if (error)
            *error = csv.errorString();
        return false;
    }
    QTextStream out(&csv);
    if (header) {
        out << "\xEF\xBB\xBF";  // byte order mark: spreadsheets then read UTF-8 names correctly
        out << "Run,Time,Input,Signal,File,EDT (s),T20 (s),T30 (s),C50 (dB),C80 (dB),D50 (%),"
               "D/R (dB),STI,STIPA,Dynamic range (dB)\n";
    }
    const auto quoted = [](QString s) { return QLatin1Char('"') + s.replace(QLatin1Char('"'), QStringLiteral("\"\"")) + QLatin1Char('"'); };
    const auto rt = [](const analysis::ReverbTime &t) {
        return t.seconds > 0 ? QString::number(t.seconds, 'f', 3) : QString();
    };
    const QString time = QDateTime::currentDateTime().toString(Qt::ISODate);
    for (const Result &r : results_) {
        QString name = r.name;
        name.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>|]")), QStringLiteral("_"));
        const QString file = QStringLiteral("ir-%1-%2.wav").arg(run, 3, 10, QLatin1Char('0')).arg(name);
        QString wavError;
        if (!wav::write(QDir(dir).filePath(file), r.ir, r.sampleRate, &wavError)) {
            if (error)
                *error = wavError;
            return false;
        }
        const analysis::BandResult &b = r.room.broadband;
        out << run << ',' << time << ',' << quoted(r.name) << ',' << quoted(r.source) << ',' << quoted(file) << ','
            << rt(b.edt) << ',' << rt(b.t20) << ',' << rt(b.t30) << ',' << QString::number(b.c50, 'f', 2) << ','
            << QString::number(b.c80, 'f', 2) << ',' << QString::number(b.d50 * 100.0, 'f', 1) << ','
            << QString::number(r.room.drr, 'f', 2) << ','
            << (r.room.sti >= 0 ? QString::number(r.room.sti, 'f', 3) : QString()) << ','
            << (r.room.stipa >= 0 ? QString::number(r.room.stipa, 'f', 3) : QString()) << ','
            << QString::number(b.peakToNoiseDb, 'f', 1) << '\n';
    }
    out.flush();
    return true;
}

void ImpulsePanel::startMeasurement()
{
    if (state_ != State::Idle)
        return;
    recordInputs_.clear();
    referenceSlot_ = -1;
    for (const AnalysisChannel &c : channels_)
        if (c.role == InputRole::Mic)
            recordInputs_.push_back(c.input);
    if (!gen_ || recordInputs_.empty()) {
        updateUi();
        return;
    }
    for (const AnalysisChannel &c : channels_)
        if (c.role == InputRole::Reference) {
            referenceSlot_ = static_cast<int>(recordInputs_.size());
            recordInputs_.push_back(c.input);
            break;
        }
    emit generatorStopRequested();

    analysis::SweepSpec spec;
    spec.sampleRate = sampleRate_;
    spec.startHz = 20.0;
    spec.endHz = std::min(20000.0, sampleRate_ * 0.45);
    spec.seconds = sweepSeconds();
    sweep_ = noise() ? analysis::makeNoise(spec) : analysis::makeSweep(spec);
    needFrames_ = sweep_.size() + static_cast<std::size_t>((tailSeconds() + 0.5) * sampleRate_);
    gotFrames_ = 0;
    recorded_.assign(recordInputs_.size(), {});
    for (auto &r : recorded_)
        r.reserve(needFrames_);
    if (!gen_->playOnce(sweep_.data(), sweep_.size())) {
        status_->setText(tr("The output is busy. Try again in a moment."));
        return;
    }
    state_ = State::Recording;
    progress_->start();
    updateUi();
}

void ImpulsePanel::feed(const float *interleaved, std::size_t frames)
{
    if (state_ != State::Recording || totalChannels_ <= 0)
        return;
    const std::size_t take = std::min(frames, needFrames_ - gotFrames_);
    for (std::size_t s = 0; s < recordInputs_.size(); ++s) {
        const auto ch = static_cast<std::size_t>(recordInputs_[s]);
        if (ch >= static_cast<std::size_t>(totalChannels_))
            continue;
        auto &r = recorded_[s];
        for (std::size_t f = 0; f < take; ++f)
            r.push_back(interleaved[f * static_cast<std::size_t>(totalChannels_) + ch]);
    }
    gotFrames_ += take;
    if (gotFrames_ >= needFrames_)
        QTimer::singleShot(0, this, &ImpulsePanel::finishRecording);
}

void ImpulsePanel::finishRecording()
{
    if (state_ != State::Recording)
        return;
    progress_->stop();
    std::vector<Result> out;
    bool clipped = false;
    const std::size_t irLength = static_cast<std::size_t>((tailSeconds() + 0.5) * sampleRate_);
    const std::vector<float> &played = referenceSlot_ >= 0 ? recorded_[static_cast<std::size_t>(referenceSlot_)] : sweep_;
    for (std::size_t s = 0; s < recordInputs_.size(); ++s) {
        if (static_cast<int>(s) == referenceSlot_)
            continue;
        Result r;
        r.input = recordInputs_[s];
        for (int i = 0; i < channels_.size(); ++i)
            if (channels_[i].input == r.input) {
                r.name = channels_[i].name;
                r.color = channels_[i].shownColor();
            }
        r.sampleRate = sampleRate_;
        r.source = noise() ? tr("Noise %1 s").arg(sweepSeconds()) : tr("Sweep %1 s").arg(sweepSeconds());
        for (float x : recorded_[s])
            clipped = clipped || std::abs(x) >= 0.999f;
        r.ir = analysis::deconvolve(played, recorded_[s], sampleRate_, 20.0, std::min(20000.0, sampleRate_ * 0.45), irLength);
        // Start the stored response 10 ms before the direct sound.
        const std::size_t start = analysis::findStart(r.ir);
        const auto pre = static_cast<std::size_t>(0.01 * sampleRate_);
        if (start > pre)
            r.ir.erase(r.ir.begin(), r.ir.begin() + static_cast<std::ptrdiff_t>(start - pre));
        out.push_back(std::move(r));
    }
    // `played` may be one of the recordings: look at it before they are freed.
    double refPeak = 0;
    if (referenceSlot_ >= 0)
        for (float x : played)
            refPeak = std::max(refPeak, static_cast<double>(std::abs(x)));
    recorded_.clear();
    QString note;
    if (clipped)
        note = tr("The input was overloaded during the sweep: turn the generator or the input gain down and measure again.");
    else if (referenceSlot_ >= 0 && refPeak < 0.001)
        note = tr("No signal on the reference input: check its connection. The result may be wrong.");
    state_ = State::Idle;
    if (out.empty()) {
        updateUi();
        emit measurementEnded(false);
        return;
    }
    endPending_ = true;
    analyse(std::move(out));
    if (!note.isEmpty())
        status_->setText(note);
}

void ImpulsePanel::analyse(std::vector<Result> results)
{
    if (results.empty())
        return;
    state_ = State::Analysing;
    status_->setText(tr("Calculating…"));
    updateUi();
    const int frac = fraction();
    const auto custom = customBands_;
    QPointer<ImpulsePanel> self(this);
    worker_ = QThread::create([self, frac, custom, results = std::move(results)]() mutable {
        for (Result &r : results)
            r.room = frac == 0 ? analysis::analyseRoom(r.ir, r.sampleRate, custom)
                               : analysis::analyseRoom(r.ir, r.sampleRate, frac);
        QMetaObject::invokeMethod(
            self.data(),
            [self, results = std::move(results)]() mutable {
                if (!self)
                    return;
                const QString note = self->status_->text();
                self->results_ = std::move(results);
                self->state_ = State::Idle;
                self->status_->clear();
                if (note != tr("Calculating…"))
                    self->status_->setText(note);
                self->showResults();
                if (self->endPending_) {
                    self->endPending_ = false;
                    emit self->measurementEnded(true);
                }
            },
            Qt::QueuedConnection);
    });
    connect(worker_, &QThread::finished, worker_, &QObject::deleteLater);
    worker_->start();
}

void ImpulsePanel::showResults()
{
    {
        const QSignalBlocker b(resultCombo_);
        const QString current = resultCombo_->currentText();
        resultCombo_->clear();
        for (const Result &r : results_)
            resultCombo_->addItem(r.name);
        if (results_.size() >= 2)
            resultCombo_->addItem(tr("All mics (overlaid)"));
        // A new measurement with several mics shows them all at first.
        const int i = resultCombo_->findText(current);
        resultCombo_->setCurrentIndex(i >= 0 ? i : (results_.size() >= 2 ? resultCombo_->count() - 1 : 0));
        theme::fitCombo(resultCombo_);
    }
    updateTable();
    updateView();
    updateUi();
}

bool ImpulsePanel::allShown() const
{
    return results_.size() >= 2 && resultCombo_->currentIndex() == static_cast<int>(results_.size());
}

void ImpulsePanel::updateTable()
{
    fillTable();
    // The table only as wide as its columns: the rest of the row is for the assessment.
    table_->resizeColumnsToContents();
    int w = table_->verticalHeader()->sizeHint().width();
    for (int c = 0; c < table_->columnCount(); ++c)
        w += table_->columnWidth(c);
    w += 2 * table_->frameWidth() + table_->verticalScrollBar()->sizeHint().width() + 4;
    table_->setMaximumWidth(std::max(w, 200));
    updateAssessment();
}

void ImpulsePanel::updateAssessment()
{
    assessmentTitle_->setText(AssessmentText::title());
    QList<Finding> findings;
    const int ri = resultCombo_->currentIndex();
    if (ri >= 0 && ri < static_cast<int>(results_.size())) {
        findings = AssessmentText::room(analysis::assessRoom(results_[static_cast<std::size_t>(ri)].room));
    } else if (allShown()) {
        for (const Result &r : results_) {
            findings << Finding{Finding::Heading, r.name};
            findings << AssessmentText::room(analysis::assessRoom(r.room));
        }
    }
    if (findings.isEmpty()) {
        assessment_->setText(tr("After a measurement, what its values say about the measurement and the space "
                                "appears here."));
        return;
    }
    assessment_->setText(AssessmentText::html(findings) +
                         QStringLiteral("<p style=\"margin-top:8px\"><small>%1</small></p>")
                             .arg(AssessmentText::caveat().toHtmlEscaped()));
}

void ImpulsePanel::fillTable()
{
    if (allShown()) {
        updateCompareTable();
        return;
    }
    if (auto *t = findChild<QLabel *>(QStringLiteral("impTableTitle")))
        t->setText(tr("Values per band"));
    const int ri = resultCombo_->currentIndex();
    const QSignalBlocker bb(bandCombo_);
    const int bandIndex = bandCombo_->count() <= 1 ? -1 : bandCombo_->currentIndex();  // no result yet: all frequencies
    bandCombo_->clear();
    table_->clear();
    table_->setRowCount(0);
    table_->setColumnCount(0);
    if (ri < 0 || ri >= static_cast<int>(results_.size())) {
        bandCombo_->addItem(tr("All frequencies"));
        theme::fitCombo(bandCombo_);
        return;
    }
    const analysis::RoomResult &room = results_[static_cast<std::size_t>(ri)].room;
    QStringList heads;
    std::vector<const analysis::BandResult *> cols;
    for (const auto &b : room.bands) {
        heads << bandName(b, fraction() == 0);
        cols.push_back(&b);
    }
    heads << tr("All");
    cols.push_back(&room.broadband);
    for (const QString &h : heads)
        bandCombo_->addItem(h == tr("All") ? tr("All frequencies") : h);
    bandCombo_->setCurrentIndex(bandIndex >= 0 && bandIndex < bandCombo_->count() ? bandIndex : bandCombo_->count() - 1);
    theme::fitCombo(bandCombo_);

    const QStringList rows = {tr("EDT (s)"), tr("T20 (s)"), tr("T30 (s)"), tr("C50 (dB)"), tr("C80 (dB)"),
                              tr("D50 (%)"), tr("Dynamic range (dB)")};
    table_->setColumnCount(static_cast<int>(heads.size()));
    table_->setRowCount(static_cast<int>(rows.size()));
    table_->setHorizontalHeaderLabels(heads);
    table_->setVerticalHeaderLabels(rows);
    auto rt = [](const analysis::ReverbTime &t) {
        if (t.seconds <= 0)
            return QStringLiteral("—");
        const QString s = QString::number(t.seconds, 'f', 2);
        return t.valid ? s : QStringLiteral("(") + s + QStringLiteral(")");
    };
    for (int c = 0; c < static_cast<int>(cols.size()); ++c) {
        const analysis::BandResult &b = *cols[static_cast<std::size_t>(c)];
        const bool clear = b.peakToNoiseDb >= 20.0;
        auto num = [&](double v, int digits) {
            const QString s = QString::number(v, 'f', digits);
            return clear ? s : QStringLiteral("(") + s + QStringLiteral(")");
        };
        const QStringList cells = {rt(b.edt), rt(b.t20), rt(b.t30), num(b.c50, 1), num(b.c80, 1),
                                   num(b.d50 * 100.0, 0), QString::number(b.peakToNoiseDb, 'f', 0)};
        for (int r = 0; r < cells.size(); ++r) {
            auto *item = new QTableWidgetItem(cells[r]);
            item->setTextAlignment(Qt::AlignCenter);
            table_->setItem(r, c, item);
        }
    }
}

void ImpulsePanel::updateCompareTable()
{
    if (auto *t = findChild<QLabel *>(QStringLiteral("impTableTitle")))
        t->setText(tr("Values per mic"));
    // The bands of the first result (all results of a measurement have the same).
    const analysis::RoomResult &first = results_.front().room;
    {
        const QSignalBlocker bb(bandCombo_);
        const int bandIndex = bandCombo_->count() <= 1 ? -1 : bandCombo_->currentIndex();
        bandCombo_->clear();
        for (const auto &b : first.bands)
            bandCombo_->addItem(bandName(b, fraction() == 0));
        bandCombo_->addItem(tr("All frequencies"));
        bandCombo_->setCurrentIndex(bandIndex >= 0 && bandIndex < bandCombo_->count() ? bandIndex
                                                                                      : bandCombo_->count() - 1);
        theme::fitCombo(bandCombo_);
    }
    const int bi = bandCombo_->currentIndex();
    auto bandOf = [&](const Result &r) -> const analysis::BandResult & {
        return bi >= 0 && bi < static_cast<int>(r.room.bands.size()) ? r.room.bands[static_cast<std::size_t>(bi)]
                                                                     : r.room.broadband;
    };

    QStringList heads;
    for (const Result &r : results_)
        heads << r.name;
    heads << tr("Average");
    const QStringList rows = {tr("EDT (s)"), tr("T20 (s)"), tr("T30 (s)"), tr("C50 (dB)"), tr("C80 (dB)"),
                              tr("D50 (%)"), tr("Dynamic range (dB)")};
    table_->clear();
    table_->setColumnCount(static_cast<int>(heads.size()));
    table_->setRowCount(static_cast<int>(rows.size()));
    table_->setHorizontalHeaderLabels(heads);
    table_->setVerticalHeaderLabels(rows);
    // Per row: the value of a band, whether it is reliable, and the digits.
    auto value = [](const analysis::BandResult &b, int row, bool *ok) -> double {
        const bool clear = b.peakToNoiseDb >= 20.0;
        auto rt = [&](const analysis::ReverbTime &t) {
            *ok = t.valid && t.seconds > 0;
            return t.seconds;
        };
        switch (row) {
        case 0: return rt(b.edt);
        case 1: return rt(b.t20);
        case 2: return rt(b.t30);
        case 3: *ok = clear; return b.c50;
        case 4: *ok = clear; return b.c80;
        case 5: *ok = clear; return b.d50 * 100.0;
        default: *ok = true; return b.peakToNoiseDb;
        }
    };
    const int digits[] = {2, 2, 2, 1, 1, 0, 0};
    for (int row = 0; row < rows.size(); ++row) {
        double sum = 0.0;
        int n = 0;
        for (int c = 0; c < static_cast<int>(results_.size()); ++c) {
            bool ok = false;
            const double v = value(bandOf(results_[static_cast<std::size_t>(c)]), row, &ok);
            const bool none = row <= 2 && v <= 0;
            QString s = none ? QStringLiteral("—") : QString::number(v, 'f', digits[row]);
            if (!none && !ok)
                s = QStringLiteral("(") + s + QStringLiteral(")");
            if (!none && ok) {
                sum += v;
                ++n;
            }
            auto *item = new QTableWidgetItem(s);
            item->setTextAlignment(Qt::AlignCenter);
            item->setForeground(results_[static_cast<std::size_t>(c)].color);
            table_->setItem(row, c, item);
        }
        // The average of the reliable values (the usual way to describe a room
        // from several mic positions).
        auto *avg = new QTableWidgetItem(n > 0 ? QString::number(sum / n, 'f', digits[row]) : QStringLiteral("—"));
        avg->setTextAlignment(Qt::AlignCenter);
        QFont f = avg->font();
        f.setBold(true);
        avg->setFont(f);
        table_->setItem(row, static_cast<int>(results_.size()), avg);
    }
}

void ImpulsePanel::updateCompareView()
{
    const int bi = bandCombo_->currentIndex();
    const bool waveform = viewCombo_->currentIndex() == 1;
    QList<TimeGraph::Series> series;
    double endS = 0.1, startMax = 0.0, noise = 0.0, length = 0.0;
    QString bandText = tr("all frequencies");
    for (const Result &res : results_) {
        const analysis::RoomResult &room = res.room;
        const bool broadband = bi < 0 || bi >= static_cast<int>(room.bands.size());
        const analysis::BandResult &band = broadband ? room.broadband : room.bands[static_cast<std::size_t>(bi)];
        if (!broadband)
            bandText = bandName(band, fraction() == 0);
        const analysis::Decay &d = band.decay;
        const double fs = res.sampleRate;
        const double startS = static_cast<double>(d.start) / fs;
        endS = std::max(endS, static_cast<double>(d.truncation - d.start) / fs);
        startMax = std::max(startMax, startS);
        noise = std::min(noise, d.noiseDb);
        TimeGraph::Series s;
        s.color = res.color;
        s.name = res.name;
        if (waveform) {
            std::vector<float> w = broadband ? res.ir : analysis::bandFilterRange(res.ir, fs, band.lowHz, band.highHz);
            float peak = 0;
            for (float x : w)
                peak = std::max(peak, std::abs(x));
            if (peak > 0)
                for (float &x : w)
                    x /= peak;
            length = std::max(length, static_cast<double>(w.size()) / fs - startS);
            s.values = std::move(w);
            s.startSeconds = -startS;  // the direct sound of every mic at 0
            s.stepSeconds = 1.0 / fs;
            s.width = 1.2;
        } else {
            s.values = d.edcDb;
            length = std::max(length, static_cast<double>(d.edcDb.size()) / 1000.0);
            s.width = 2.0;
        }
        series << s;
    }
    if (waveform) {
        graph_->setTitle(tr("Impulse response, all mics (%1)").arg(bandText));
        graph_->setAxisNote(tr("Vertical: amplitude (peak = 1) · Horizontal: time from the arrival of the direct sound"));
        graph_->setRange(-0.005, std::min(endS, length), -1.0, 1.0);
        graph_->setValueStep(0.5);
    } else {
        graph_->setTitle(tr("Decay curves, all mics (dB, %1)").arg(bandText));
        graph_->setAxisNote(tr("Vertical: decay curve in dB (0 dB = all the sound energy still to come) · Horizontal: time from the arrival of the direct sound"));
        const double bottom = std::max(-100.0, std::min(-60.0, std::floor((noise - 10.0) / 10.0) * 10.0));
        graph_->setRange(0.0, std::min(endS * 1.4 + 0.05, length), bottom, 5.0);
        graph_->setValueStep(10.0);
    }
    graph_->setSeries(series);
    graph_->setMarkers({});
}

void ImpulsePanel::updateView()
{
    if (allShown() && viewCombo_->currentIndex() != 2) {
        graphs_->setCurrentWidget(graph_);
        bandCombo_->setEnabled(true);
        updateCompareView();
        return;
    }
    const bool water = viewCombo_->currentIndex() == 2;
    graphs_->setCurrentWidget(water ? static_cast<QWidget *>(waterfall_) : graph_);
    bandCombo_->setEnabled(!water);
    // The waterfall shows one mic: with all mics, the first one.
    const int ri = allShown() ? 0 : resultCombo_->currentIndex();
    if (water) {
        if (ri < 0 || ri >= static_cast<int>(results_.size())) {
            waterfall_->setData({}, theme::color::accent);
            waterfall_->setTitle(tr("Waterfall (dB)"));
            return;
        }
        const Result &res = results_[static_cast<std::size_t>(ri)];
        // Time covered: about half the reverberation time, slices of a quarter of that.
        const double t = res.room.broadband.t30.seconds > 0 ? res.room.broadband.t30.seconds
                                                            : std::max(0.2, res.room.broadband.edt.seconds);
        const double duration = std::clamp(t * 0.5, 0.05, 1.5);
        const double window = std::clamp(duration / 4.0, 0.02, 0.3);
        waterfall_->setData(analysis::makeWaterfall(res.ir, res.sampleRate, res.room.broadband.decay.start, duration, 12,
                                                    window, 6),
                            res.color);
        waterfall_->setTitle(allShown() ? tr("Waterfall (dB, slices of %1 ms): %2").arg(qRound(window * 1000.0)).arg(res.name)
                                        : tr("Waterfall (dB, slices of %1 ms)").arg(qRound(window * 1000.0)));
        return;
    }
    if (ri < 0 || ri >= static_cast<int>(results_.size())) {
        graph_->setSeries({});
        graph_->setMarkers({});
        graph_->setTitle(viewCombo_->currentIndex() == 1 ? tr("Impulse response") : tr("Decay (dB)"));
        graph_->setAxisNote(QString());
        return;
    }
    const Result &res = results_[static_cast<std::size_t>(ri)];
    const analysis::RoomResult &room = res.room;
    const int bi = bandCombo_->currentIndex();
    const bool broadband = bi < 0 || bi >= static_cast<int>(room.bands.size());
    const analysis::BandResult &band = broadband ? room.broadband : room.bands[static_cast<std::size_t>(bi)];
    const analysis::Decay &d = band.decay;
    const double fs = res.sampleRate;
    const double startS = static_cast<double>(d.start) / fs;
    const double endS = std::max(0.1, static_cast<double>(d.truncation - d.start) / fs);
    const QString bandText = broadband ? tr("all frequencies") : bandName(band, fraction() == 0);

    if (viewCombo_->currentIndex() == 1) {
        // Waveform, normalised to the peak, from just before the direct sound.
        std::vector<float> w = broadband ? res.ir : analysis::bandFilterRange(res.ir, fs, band.lowHz, band.highHz);
        float peak = 0;
        for (float x : w)
            peak = std::max(peak, std::abs(x));
        if (peak > 0)
            for (float &x : w)
                x /= peak;
        TimeGraph::Series s;
        s.values = std::move(w);
        s.startSeconds = -startS;
        s.stepSeconds = 1.0 / fs;
        s.color = res.color;
        s.width = 1.2;
        graph_->setTitle(tr("Impulse response (%1)").arg(bandText));
        graph_->setAxisNote(tr("Vertical: amplitude (peak = 1) · Horizontal: time from the arrival of the direct sound"));
        graph_->setRange(-0.005, std::min(endS, static_cast<double>(res.ir.size()) / fs - startS), -1.0, 1.0);
        graph_->setValueStep(0.5);
        graph_->setSeries({s});
        graph_->setMarkers({});
        return;
    }
    TimeGraph::Series etc;
    etc.values = d.envelopeDb;
    etc.color = res.color;
    etc.faint = true;
    etc.width = 1.0;
    etc.name = tr("Energy");
    TimeGraph::Series edc;
    edc.values = d.edcDb;
    edc.color = theme::color::text;
    edc.width = 2.4;
    edc.name = tr("Decay curve");
    graph_->setTitle(tr("Decay (dB, %1)").arg(bandText));
    graph_->setAxisNote(tr("Vertical: level in dB · Horizontal: time from the arrival of the direct sound · White: decay curve (0 dB = all the sound energy still to come) · Green: energy at each moment (0 dB = its peak) · Dashed: background noise"));
    const double bottom = std::max(-100.0, std::min(-60.0, std::floor((d.noiseDb - 10.0) / 10.0) * 10.0));
    graph_->setRange(0.0, std::min(endS * 1.4 + 0.05, static_cast<double>(d.envelopeDb.size()) / 1000.0), bottom, 5.0);
    graph_->setValueStep(10.0);
    graph_->setSeries({etc, edc});
    graph_->setMarkers({{d.noiseDb, tr("Background noise")}});
}

void ImpulsePanel::updateUi()
{
    const bool running = !channels_.isEmpty();
    bool mics = false;
    for (const AnalysisChannel &c : channels_)
        mics = mics || c.role == InputRole::Mic;
    measureButton_->setText(state_ == State::Recording ? tr("■  Stop the measurement")
                            : noise()                   ? tr("●  Measure with noise")
                                                        : tr("●  Measure with a sweep"));
    signalCombo_->setEnabled(state_ == State::Idle);
    graph_->setEmptyText(noise() ? tr("Press ● Measure with noise, or open a WAV file of an impulse response.")
                                 : tr("Press ● Measure with a sweep, or open a WAV file of an impulse response."));
    measureButton_->setEnabled(state_ == State::Recording || (state_ == State::Idle && running && mics && gen_));
    openButton_->setEnabled(state_ == State::Idle);
    saveButton_->setEnabled(state_ == State::Idle && resultCombo_->currentIndex() >= 0 && !results_.empty() &&
                            !allShown());
    bandsCombo_->setEnabled(state_ == State::Idle);
    sweepCombo_->setEnabled(state_ == State::Idle);
    tailCombo_->setEnabled(state_ == State::Idle);

    if (state_ == State::Recording) {
        const double left = static_cast<double>(needFrames_ - std::min(needFrames_, gotFrames_)) / sampleRate_;
        status_->setText(tr("Measuring… keep quiet: %1 s").arg(std::ceil(left)));
    } else if (state_ == State::Idle && status_->text().isEmpty()) {
        if (!running)
            status_->setText(tr("Press ▶ Measure to start."));
        else if (!mics)
            status_->setText(tr("Set an input to \"Measurement mic\" (I/O setup)."));
        else if (!gen_)
            status_->setText(tr("No output: choose an output device in I/O setup."));
    }
    if (status_->text() == tr("Press ▶ Measure to start.") && running && mics && gen_)
        status_->clear();

    // The values of the whole response.
    const int ri = resultCombo_->currentIndex();
    if (allShown()) {
        // Each mic in its color: T30 and STI of the whole response.
        QStringList parts;
        for (const Result &res : results_) {
            QString p = QStringLiteral("<span style=\"color:%1\"><b>%2</b></span>").arg(res.color.name(), res.name.toHtmlEscaped());
            if (res.room.broadband.t30.seconds > 0)
                p += tr(" T30 %1 s").arg(res.room.broadband.t30.seconds, 0, 'f', 2);
            if (res.room.sti >= 0)
                p += tr(" STI %1").arg(res.room.sti, 0, 'f', 2);
            parts << p;
        }
        summary_->setText(parts.join(QStringLiteral(" &nbsp;·&nbsp; ")));
    } else if (ri >= 0 && ri < static_cast<int>(results_.size())) {
        const analysis::RoomResult &r = results_[static_cast<std::size_t>(ri)].room;
        QStringList parts;
        if (r.sti >= 0)
            parts << tr("<b>STI</b> %1").arg(r.sti, 0, 'f', 2) << tr("<b>STIPA</b> %1").arg(r.stipa, 0, 'f', 2);
        parts << tr("<b>D/R</b> %1 dB").arg(r.drr, 0, 'f', 1);
        if (r.broadband.t30.seconds > 0)
            parts << tr("<b>T30</b> %1 s").arg(r.broadband.t30.seconds, 0, 'f', 2);
        summary_->setText(parts.join(QStringLiteral(" &nbsp;·&nbsp; ")));
    } else {
        summary_->setText(tr("No result yet"));
    }
    // The rows wrap: their height changes with the texts.
    for (QWidget *w = summary_; w && w != this; w = w->parentWidget())
        w->updateGeometry();
    if (layout())
        layout()->invalidate();
}

void ImpulsePanel::openFile()
{
    const QString dir = QSettings().value(key("folder"), QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
    const QString path = QFileDialog::getOpenFileName(this, tr("Open an impulse response"), dir, tr("WAV files (*.wav)"));
    if (path.isEmpty())
        return;
    QSettings().setValue(key("folder"), QFileInfo(path).absolutePath());
    std::vector<std::vector<float>> chans;
    double fs = 0;
    QString error;
    if (!wav::read(path, &chans, &fs, &error)) {
        status_->setText(tr("The file could not be read: %1").arg(error));
        return;
    }
    std::vector<Result> out;
    const QString base = QFileInfo(path).completeBaseName();
    for (std::size_t c = 0; c < chans.size() && c < 8; ++c) {
        Result r;
        r.input = -1;
        r.name = chans.size() > 1 ? tr("%1 (channel %2)").arg(base).arg(c + 1) : base;
        r.color = theme::channelColor(static_cast<int>(c));
        r.sampleRate = fs;
        r.source = QFileInfo(path).fileName();
        r.ir = std::move(chans[c]);
        out.push_back(std::move(r));
    }
    status_->clear();
    analyse(std::move(out));
}

void ImpulsePanel::saveFile()
{
    const int ri = resultCombo_->currentIndex();
    if (ri < 0 || ri >= static_cast<int>(results_.size()))
        return;
    const Result &r = results_[static_cast<std::size_t>(ri)];
    const QString dir = QSettings().value(key("folder"), QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
    QString name = r.name;
    name.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>|]")), QStringLiteral("_"));
    const QString suggested = QDir(dir).filePath(QStringLiteral("%1 %2.wav").arg(name, QDate::currentDate().toString(Qt::ISODate)));
    const QString path = QFileDialog::getSaveFileName(this, tr("Save the impulse response"), suggested, tr("WAV files (*.wav)"));
    if (path.isEmpty())
        return;
    QSettings().setValue(key("folder"), QFileInfo(path).absolutePath());
    QString error;
    if (!wav::write(path, r.ir, r.sampleRate, &error))
        status_->setText(tr("The file could not be saved: %1").arg(error));
    else
        status_->setText(tr("Saved: %1").arg(QFileInfo(path).fileName()));
}

void ImpulsePanel::retranslateUi()
{
    signalLabel_->setText(tr("Signal"));
    sweepLabel_->setText(tr("Length"));
    signalCombo_->setItemText(0, tr("Sweep"));
    signalCombo_->setItemText(1, tr("Pink noise"));
    tailLabel_->setText(tr("Decay time"));
    bandsLabel_->setText(tr("Bands"));
    openButton_->setText(tr("Open WAV…"));
    saveButton_->setText(tr("Save as WAV…"));
    resultLabel_->setText(tr("Result"));
    viewLabel_->setText(tr("Show"));
    bandLabel_->setText(tr("Band"));
    if (auto *t = findChild<QLabel *>(QStringLiteral("impTableTitle")))
        t->setText(allShown() ? tr("Values per mic") : tr("Values per band"));
    for (int i = 0; i < sweepCombo_->count(); ++i)
        sweepCombo_->setItemText(i, tr("%1 s").arg(sweepCombo_->itemData(i).toInt()));
    for (int i = 0; i < tailCombo_->count(); ++i)
        tailCombo_->setItemText(i, tr("%1 s").arg(tailCombo_->itemData(i).toInt()));
    bandsCombo_->setItemText(0, tr("Octave"));
    bandsCombo_->setItemText(1, tr("1/3 octave"));
    bandsCombo_->setItemText(2, tr("Your own…"));
    viewCombo_->setItemText(0, tr("Decay"));
    viewCombo_->setItemText(1, tr("Waveform"));
    viewCombo_->setItemText(2, tr("Waterfall"));
    for (QComboBox *c : {signalCombo_, sweepCombo_, tailCombo_, bandsCombo_, viewCombo_})
        theme::fitCombo(c);
    status_->clear();
    updateTable();
    updateView();
    updateUi();
}

void ImpulsePanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

}  // namespace ap::app
