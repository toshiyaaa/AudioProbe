// SPDX-License-Identifier: GPL-3.0-only
#include "app/MicDialog.h"

#include "app/AudioSettings.h"
#include "app/HelpButton.h"
#include "app/HelpTexts.h"
#include "app/ResponseTracerDialog.h"
#include "app/SpectrumView.h"
#include "app/Theme.h"

#include <QCheckBox>
#include <QCloseEvent>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleValidator>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSettings>
#include <QStandardPaths>
#include <QVBoxLayout>

#include <cmath>

namespace ap::app {
namespace {
QString number(double v, int decimals = 2)
{
    if (!std::isfinite(v))
        return QString();
    return QString::number(v, 'f', decimals).remove(QRegularExpression(QStringLiteral("\\.?0+$")));
}

double parsed(const QLineEdit *e)
{
    QString t = e->text().trimmed();
    t.replace(QLatin1Char(','), QLatin1Char('.'));
    t.remove(QLatin1Char('+'));
    bool ok = false;
    const double v = t.toDouble(&ok);
    return ok && !t.isEmpty() ? v : NAN;
}

QLineEdit *numberEdit(QWidget *parent, int width = 90)
{
    auto *e = new QLineEdit(parent);
    e->setFixedWidth(width);
    e->setAlignment(Qt::AlignRight);
    return e;
}

QString lastFolder()
{
    return QSettings()
        .value(QStringLiteral("mics/lastFolder"), QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
        .toString();
}

void rememberFolder(const QString &path)
{
    QSettings().setValue(QStringLiteral("mics/lastFolder"), QFileInfo(path).absolutePath());
}

SpectrumView::Trace responseTrace(const std::vector<dsp::CorrectionPoint> &points, const QColor &color)
{
    SpectrumView::Trace t;
    t.color = color;
    t.points = true;
    t.fill = false;
    for (const auto &p : points) {
        t.hz.push_back(static_cast<float>(p.hz));
        t.db.push_back(static_cast<float>(p.db));
    }
    return t;
}

// Shows a calibration file before it is used: the columns that were
// guessed, the curve, and lets the user change them.
bool confirmCalibrationFile(QWidget *parent, const QString &path, const CalibrationText &text,
                            std::vector<dsp::CorrectionPoint> *points, double *sensitivity)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QCoreApplication::translate("ap::app::MicDialog", "Calibration file"));
    auto *v = new QVBoxLayout(&dlg);
    v->setContentsMargins(18, 16, 18, 16);
    v->setSpacing(10);
    auto *info = new QLabel(&dlg);
    info->setWordWrap(true);
    v->addWidget(info);
    auto *row = new QHBoxLayout;
    row->setSpacing(10);
    auto columnCombo = [&](bool optional) {
        auto *c = new QComboBox(&dlg);
        if (optional)
            c->addItem(QCoreApplication::translate("ap::app::MicDialog", "None"), -1);
        for (int i = 0; i < text.columns; ++i)
            c->addItem(QCoreApplication::translate("ap::app::MicDialog", "Column %1").arg(i + 1), i);
        theme::fitCombo(c);
        return c;
    };
    auto *fc = columnCombo(false), *dc = columnCombo(false), *pc = columnCombo(true);
    fc->setCurrentIndex(fc->findData(text.frequencyColumn));
    dc->setCurrentIndex(dc->findData(text.dbColumn));
    pc->setCurrentIndex(pc->findData(text.phaseColumn));
    for (auto [label, combo] : {std::pair<const char *, QComboBox *>{QT_TRANSLATE_NOOP("ap::app::MicDialog", "Frequency"), fc},
                                {QT_TRANSLATE_NOOP("ap::app::MicDialog", "Response (dB)"), dc},
                                {QT_TRANSLATE_NOOP("ap::app::MicDialog", "Phase"), pc}}) {
        row->addWidget(new QLabel(QCoreApplication::translate("ap::app::MicDialog", label), &dlg));
        row->addWidget(combo);
        row->addSpacing(8);
    }
    auto *invert = new QCheckBox(QCoreApplication::translate("ap::app::MicDialog",
                                                             "Values are corrections to add (reverse the sign)"),
                                 &dlg);
    row->addWidget(invert);
    row->addStretch(1);
    v->addLayout(row);
    auto *view = new SpectrumView(&dlg);
    view->setUnit(QStringLiteral("dB"));
    view->setLevelRange(-20.0f, 20.0f);
    view->setValueStep(10.0f);
    view->setFrequencyRange(10.0, 24000.0);
    view->setMinimumSize(760, 340);
    v->addWidget(view, 1);
    auto *buttons = new QHBoxLayout;
    buttons->addStretch(1);
    auto *cancel = new QPushButton(QCoreApplication::translate("ap::app::MicDialog", "Cancel"), &dlg);
    auto *ok = new QPushButton(QCoreApplication::translate("ap::app::MicDialog", "Use this file"), &dlg);
    theme::secondary(cancel);
    theme::secondary(ok);
    ok->setProperty("accent", true);
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    v->addLayout(buttons);
    QObject::connect(cancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(ok, &QPushButton::clicked, &dlg, &QDialog::accept);

    std::vector<dsp::CorrectionPoint> current;
    auto refresh = [&] {
        current = text.points(fc->currentData().toInt(), dc->currentData().toInt(), pc->currentData().toInt());
        if (invert->isChecked())
            for (auto &p : current) {
                p.db = -p.db;
                if (std::isfinite(p.phaseDeg))
                    p.phaseDeg = -p.phaseDeg;
            }
        view->setTraces({responseTrace(current, theme::color::accent)});
        QString s = QCoreApplication::translate("ap::app::MicDialog", "%1: %2 points from %3 Hz to %4 Hz.")
                        .arg(QFileInfo(path).fileName())
                        .arg(current.size())
                        .arg(current.empty() ? QString() : number(current.front().hz, 1))
                        .arg(current.empty() ? QString() : number(current.back().hz, 1));
        if (std::isfinite(text.sensitivityMvPerPa))
            s += QLatin1Char(' ') + QCoreApplication::translate("ap::app::MicDialog", "Sensitivity in the file: %1 mV/Pa.")
                                        .arg(number(text.sensitivityMvPerPa, 3));
        s += QLatin1Char(' ') + QCoreApplication::translate(
                                    "ap::app::MicDialog",
                                    "Check that the curve looks like the microphone's response (usually flat in the "
                                    "middle, falling at the ends).");
        info->setText(s);
        ok->setEnabled(current.size() >= 2);
    };
    for (QComboBox *c : {fc, dc, pc})
        QObject::connect(c, &QComboBox::currentIndexChanged, &dlg, refresh);
    QObject::connect(invert, &QCheckBox::toggled, &dlg, refresh);
    refresh();
    if (dlg.exec() != QDialog::Accepted)
        return false;
    *points = current;
    *sensitivity = text.sensitivityMvPerPa;
    return true;
}
}  // namespace

MicDialog::MicDialog(MicLibrary *library, QWidget *parent) : QDialog(parent), library_(library)
{
    auto *outer = new QHBoxLayout(this);
    outer->setContentsMargins(16, 16, 16, 16);
    outer->setSpacing(14);

    // ---- Left: the list ----
    auto *left = new QFrame(this);
    theme::card(left);
    left->setFixedWidth(280);
    auto *lv = new QVBoxLayout(left);
    lv->setContentsMargins(14, 12, 14, 14);
    lv->setSpacing(10);
    listTitle_ = new QLabel(left);
    listHelp_ = new HelpButton(HelpTopic::Mics, left);
    lv->addWidget(captionRow(left, listTitle_, listHelp_));
    theme::sectionTitle(listTitle_);
    list_ = new QListWidget(left);
    lv->addWidget(list_, 1);
    newButton_ = new QPushButton(left);
    theme::secondary(newButton_);
    newButton_->setProperty("accent", true);
{
        auto *hb = new QHBoxLayout;
        hb->setSpacing(6);
        hb->addWidget(newButton_, 1);
        hb->addWidget(new HelpButton(HelpTopic::MicNew, left), 0, Qt::AlignVCenter);
        lv->addLayout(hb);
    }
    auto *io = new QHBoxLayout;
    io->setSpacing(8);
    importButton_ = new QPushButton(left);
    exportButton_ = new QPushButton(left);
    theme::secondary(importButton_);
    theme::secondary(exportButton_);
    io->addWidget(importButton_);
    io->addWidget(new HelpButton(HelpTopic::MicImport, left), 0, Qt::AlignVCenter);
    io->addWidget(exportButton_);
    io->addWidget(new HelpButton(HelpTopic::MicExport, left), 0, Qt::AlignVCenter);
    lv->addLayout(io);
    removeButton_ = new QPushButton(left);
    theme::secondary(removeButton_);
{
        auto *hb = new QHBoxLayout;
        hb->setSpacing(6);
        hb->addWidget(removeButton_, 1);
        hb->addWidget(new HelpButton(HelpTopic::MicDelete, left), 0, Qt::AlignVCenter);
        lv->addLayout(hb);
    }
    outer->addWidget(left);

    // ---- Right: the form ----
    auto *rightBox = new QVBoxLayout;
    rightBox->setSpacing(12);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    form_ = new QWidget(scroll);
    auto *fv = new QVBoxLayout(form_);
    fv->setContentsMargins(0, 0, 8, 0);
    fv->setSpacing(14);
    scroll->setWidget(form_);
    rightBox->addWidget(scroll, 1);

    auto section = [&](QLabel **title, HelpButton *help) {
        auto *f = new QFrame(form_);
        theme::card(f);
        auto *v = new QVBoxLayout(f);
        v->setContentsMargins(16, 12, 16, 14);
        v->setSpacing(10);
        *title = new QLabel(f);
        theme::sectionTitle(*title);
        v->addWidget(help ? captionRow(f, *title, help) : *title);
        fv->addWidget(f);
        return v;
    };

    // Information.
    {
        auto *v = section(&infoTitle_, nullptr);
        auto *g = new QGridLayout;
        g->setHorizontalSpacing(12);
        g->setVerticalSpacing(8);
        nameLabel_ = new QLabel(form_);
        makerLabel_ = new QLabel(form_);
        modelLabel_ = new QLabel(form_);
        serialLabel_ = new QLabel(form_);
        name_ = new QLineEdit(form_);
        maker_ = new QLineEdit(form_);
        model_ = new QLineEdit(form_);
        serial_ = new QLineEdit(form_);
        g->addWidget(captionRow(form_, makerLabel_, new HelpButton(HelpTopic::MicMaker, form_)), 0, 0);
        g->addWidget(maker_, 0, 1);
        g->addWidget(captionRow(form_, modelLabel_, new HelpButton(HelpTopic::MicModel, form_)), 0, 2);
        g->addWidget(model_, 0, 3);
        g->addWidget(captionRow(form_, nameLabel_, new HelpButton(HelpTopic::MicName, form_)), 1, 0);
        g->addWidget(name_, 1, 1);
        g->addWidget(captionRow(form_, serialLabel_, new HelpButton(HelpTopic::MicSerial, form_)), 1, 2);
        g->addWidget(serial_, 1, 3);
        g->setColumnStretch(1, 1);
        g->setColumnStretch(3, 1);
        v->addLayout(g);
    }
    // Specifications.
    {
        specHelp_ = new HelpButton(HelpTopic::MicSpec, form_);
        auto *v = section(&specTitle_, specHelp_);
        auto *g = new QGridLayout;
        g->setHorizontalSpacing(12);
        g->setVerticalSpacing(8);
        typeLabel_ = new QLabel(form_);
        patternLabel_ = new QLabel(form_);
        rangeLabel_ = new QLabel(form_);
        toleranceLabel_ = new QLabel(form_);
        sensitivityLabel_ = new QLabel(form_);
        presenceLabel_ = new QLabel(form_);
        type_ = new QComboBox(form_);
        pattern_ = new QComboBox(form_);
        lowHz_ = numberEdit(form_);
        highHz_ = numberEdit(form_);
        tolerance_ = numberEdit(form_, 70);
        sensitivity_ = numberEdit(form_);
        sensitivityUnit_ = new QComboBox(form_);
        sensitivityUnit_->addItem(QStringLiteral("dBV/Pa"));
        sensitivityUnit_->addItem(QStringLiteral("mV/Pa"));
        presenceHz_ = numberEdit(form_);
        presenceDb_ = numberEdit(form_, 70);
        rangeDash_ = new QLabel(QStringLiteral("–"), form_);
        rangeUnit_ = new QLabel(QStringLiteral("Hz"), form_);
        toleranceUnit_ = new QLabel(QStringLiteral("dB"), form_);
        presenceAt_ = new QLabel(QStringLiteral("Hz"), form_);
        presenceUnit_ = new QLabel(QStringLiteral("dB"), form_);
        auto line = [&](std::initializer_list<QWidget *> ws) {
            auto *h = new QHBoxLayout;
            h->setSpacing(6);
            for (QWidget *w : ws)
                h->addWidget(w);
            h->addStretch(1);
            return h;
        };
        auto *tolPrefix = new QLabel(QStringLiteral("±"), form_);
        g->addWidget(captionRow(form_, typeLabel_, new HelpButton(HelpTopic::MicType, form_)), 0, 0);
        g->addWidget(type_, 0, 1, Qt::AlignLeft);
        g->addWidget(captionRow(form_, patternLabel_, new HelpButton(HelpTopic::MicPattern, form_)), 0, 2);
        g->addWidget(pattern_, 0, 3, Qt::AlignLeft);
        g->addWidget(captionRow(form_, rangeLabel_, new HelpButton(HelpTopic::MicRange, form_)), 1, 0);
        g->addLayout(line({lowHz_, rangeDash_, highHz_, rangeUnit_}), 1, 1);
        g->addWidget(captionRow(form_, toleranceLabel_, new HelpButton(HelpTopic::MicTolerance, form_)), 1, 2);
        g->addLayout(line({tolPrefix, tolerance_, toleranceUnit_}), 1, 3);
        g->addWidget(captionRow(form_, sensitivityLabel_, new HelpButton(HelpTopic::MicSensitivity, form_)), 2, 0);
        g->addLayout(line({sensitivity_, sensitivityUnit_}), 2, 1);
        g->addWidget(captionRow(form_, presenceLabel_, new HelpButton(HelpTopic::MicPresence, form_)), 2, 2);
        g->addLayout(line({presenceDb_, presenceUnit_, presenceAt_, presenceHz_}), 2, 3);
        g->setColumnStretch(1, 1);
        g->setColumnStretch(3, 1);
        v->addLayout(g);
        fromSpecButton_ = new QPushButton(form_);
        theme::secondary(fromSpecButton_);
        auto *h = new QHBoxLayout;
        h->addWidget(fromSpecButton_);
        h->addWidget(new HelpButton(HelpTopic::MicFromSpec, form_), 0, Qt::AlignVCenter);
        h->addStretch(1);
        v->addLayout(h);
        presenceAt_->setText(QStringLiteral("@"));
        auto *hzAfter = new QLabel(QStringLiteral("Hz"), form_);
        qobject_cast<QHBoxLayout *>(g->itemAtPosition(2, 3)->layout())->insertWidget(4, hzAfter);
    }
    // Response.
    {
        responseHelp_ = new HelpButton(HelpTopic::MicResponse, form_);
        auto *v = section(&responseTitle_, responseHelp_);
        auto *h = new QHBoxLayout;
        h->setSpacing(10);
        calFileButton_ = new QPushButton(form_);
        traceButton_ = new QPushButton(form_);
        theme::secondary(calFileButton_);
        theme::secondary(traceButton_);
        h->addWidget(calFileButton_);
        h->addWidget(new HelpButton(HelpTopic::MicCalFile, form_), 0, Qt::AlignVCenter);
        h->addSpacing(8);
        h->addWidget(traceButton_);
        h->addWidget(new HelpButton(HelpTopic::MicTraceButton, form_), 0, Qt::AlignVCenter);
        h->addStretch(1);
        v->addLayout(h);
        preview_ = new SpectrumView(form_);
        preview_->setUnit(QStringLiteral("dB"));
        preview_->setUnitLabelVisible(false);
        preview_->setLegendVisible(false);
        preview_->setLevelRange(-20.0f, 20.0f);
        preview_->setValueStep(10.0f);
        preview_->setFrequencyRange(20.0, 20000.0);
        preview_->setMinimumHeight(240);
        v->addWidget(preview_);
        auto *g = new QGridLayout;
        g->setHorizontalSpacing(12);
        g->setVerticalSpacing(8);
        methodLabel_ = new QLabel(form_);
        dateLabel_ = new QLabel(form_);
        sourceLabel_ = new QLabel(form_);
        method_ = new QComboBox(form_);
        date_ = new QDateEdit(form_);
        date_->setCalendarPopup(true);
        date_->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
        source_ = new QLineEdit(form_);
        methodHelp_ = new HelpButton(HelpTopic::MicMethod, form_);
        auto *mh = new QHBoxLayout;
        mh->setSpacing(6);
        mh->addWidget(method_);
        mh->addWidget(methodHelp_, 0, Qt::AlignVCenter);
        mh->addStretch(1);
        g->addWidget(methodLabel_, 0, 0);
        g->addLayout(mh, 0, 1);
        g->addWidget(captionRow(form_, dateLabel_, new HelpButton(HelpTopic::MicDate, form_)), 0, 2);
        g->addWidget(date_, 0, 3, Qt::AlignLeft);
        g->addWidget(captionRow(form_, sourceLabel_, new HelpButton(HelpTopic::MicSource, form_)), 1, 0);
        g->addWidget(source_, 1, 1, 1, 3);
        g->setColumnStretch(1, 1);
        v->addLayout(g);
    }
    fv->addStretch(1);

    emptyHint_ = new QLabel(this);
    emptyHint_->setWordWrap(true);
    emptyHint_->setAlignment(Qt::AlignCenter);
    rightBox->addWidget(emptyHint_, 1);

    auto *bottom = new QHBoxLayout;
    // When to suggest calibrating again (for every microphone and input).
    remindLabel_ = new QLabel(this);
    remind_ = new QComboBox(this);
    for (int months : {0, 6, 12, 24})
        remind_->addItem(QString(), months);
    remind_->setCurrentIndex(std::max(0, remind_->findData(AudioSettings::recalibrationMonths())));
    theme::fitCombo(remind_);
    bottom->addWidget(captionRow(this, remindLabel_, new HelpButton(HelpTopic::MicRemind, this)));
    bottom->addWidget(remind_);
    bottom->addStretch(1);
    closeButton_ = new QPushButton(this);
    saveButton_ = new QPushButton(this);
    theme::secondary(closeButton_);
    theme::secondary(saveButton_);
    saveButton_->setProperty("accent", true);
    bottom->addWidget(closeButton_);
    bottom->addWidget(saveButton_);
    bottom->addWidget(new HelpButton(HelpTopic::MicSave, this), 0, Qt::AlignVCenter);
    rightBox->addLayout(bottom);
    outer->addLayout(rightBox, 1);

    // ---- Connections ----
    connect(list_, &QListWidget::currentRowChanged, this, [this](int row) {
        if (loading_ || row < 0)
            return;
        const QString id = list_->item(row)->data(Qt::UserRole).toString();
        if (id == currentId_ && hasCurrent_)
            return;
        if (!confirmLeave()) {
            rebuildList();
            return;
        }
        select(id);
    });
    connect(newButton_, &QPushButton::clicked, this, &MicDialog::newMic);
    connect(removeButton_, &QPushButton::clicked, this, &MicDialog::removeMic);
    connect(importButton_, &QPushButton::clicked, this, &MicDialog::importProfile);
    connect(exportButton_, &QPushButton::clicked, this, &MicDialog::exportProfile);
    connect(calFileButton_, &QPushButton::clicked, this, &MicDialog::importCalibrationFile);
    connect(traceButton_, &QPushButton::clicked, this, &MicDialog::traceResponse);
    connect(fromSpecButton_, &QPushButton::clicked, this, &MicDialog::responseFromSpecs);
    connect(saveButton_, &QPushButton::clicked, this, &MicDialog::save);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::close);
    connect(remind_, &QComboBox::currentIndexChanged, this,
            [this] { AudioSettings::setRecalibrationMonths(remind_->currentData().toInt()); });
    for (QLineEdit *e : {name_, maker_, model_, serial_, lowHz_, highHz_, tolerance_, sensitivity_, presenceHz_,
                         presenceDb_, source_})
        connect(e, &QLineEdit::textEdited, this, &MicDialog::markDirty);
    for (QComboBox *c : {type_, pattern_, method_})
        connect(c, &QComboBox::currentIndexChanged, this, &MicDialog::markDirty);
    connect(date_, &QDateEdit::dateChanged, this, &MicDialog::markDirty);
    // Name follows maker + model until the user types a name of their own.
    auto autoName = [this] {
        const QString guess = (maker_->text().trimmed() + QLatin1Char(' ') + model_->text().trimmed()).trimmed();
        if (name_->property("auto").toBool() || name_->text().trimmed().isEmpty()) {
            name_->setText(guess);
            name_->setProperty("auto", true);
        }
    };
    connect(maker_, &QLineEdit::textEdited, this, autoName);
    connect(model_, &QLineEdit::textEdited, this, autoName);
    connect(name_, &QLineEdit::textEdited, this, [this] { name_->setProperty("auto", false); });
    // Sensitivity: switching the unit converts the value.
    connect(sensitivityUnit_, &QComboBox::currentIndexChanged, this, [this](int unit) {
        const double v = parsed(sensitivity_);
        if (!std::isfinite(v) || loading_)
            return;
        if (unit == 1 && v < 0)  // dBV/Pa -> mV/Pa
            sensitivity_->setText(number(1000.0 * std::pow(10.0, v / 20.0), 3));
        else if (unit == 0 && v > 0)  // mV/Pa -> dBV/Pa
            sensitivity_->setText(number(20.0 * std::log10(v / 1000.0), 1));
        markDirty();
    });

    retranslateUi();
    rebuildList();
    if (list_->count() > 0) {
        list_->setCurrentRow(0);
    } else {
        form_->parentWidget()->parentWidget()->hide();
        emptyHint_->show();
    }
    theme::resizeWithinScreen(this, 1200, 860);
}

void MicDialog::retranslateUi()
{
    setWindowTitle(tr("Measurement mic settings"));
    listTitle_->setText(tr("Microphones"));
    newButton_->setText(tr("＋  New microphone"));
    importButton_->setText(tr("Import…"));
    exportButton_->setText(tr("Export…"));
    removeButton_->setText(tr("Delete"));
    infoTitle_->setText(tr("Microphone"));
    makerLabel_->setText(tr("Maker"));
    modelLabel_->setText(tr("Model"));
    nameLabel_->setText(tr("Name"));
    serialLabel_->setText(tr("Serial number"));
    specTitle_->setText(tr("Specifications (from the data sheet)"));
    typeLabel_->setText(tr("Type"));
    patternLabel_->setText(tr("Polar pattern"));
    rangeLabel_->setText(tr("Frequency range"));
    toleranceLabel_->setText(tr("Tolerance"));
    sensitivityLabel_->setText(tr("Sensitivity"));
    presenceLabel_->setText(tr("Rise in the highs"));
    fromSpecButton_->setText(tr("Make the response from these specifications"));
    responseTitle_->setText(tr("Frequency response"));
    calFileButton_->setText(tr("Read calibration file…"));
    traceButton_->setText(tr("Trace the data sheet graph / edit…"));
    methodLabel_->setText(tr("How it was made"));
    dateLabel_->setText(tr("Date"));
    sourceLabel_->setText(tr("Source"));
    source_->setPlaceholderText(tr("e.g. the calibration file or data sheet"));
    lowHz_->setPlaceholderText(QStringLiteral("50"));
    highHz_->setPlaceholderText(QStringLiteral("15000"));
    tolerance_->setPlaceholderText(tr("none"));
    sensitivity_->setPlaceholderText(QStringLiteral("-56.0"));
    presenceDb_->setPlaceholderText(QStringLiteral("+4"));
    presenceHz_->setPlaceholderText(QStringLiteral("5000"));
    saveButton_->setText(tr("Save"));
    closeButton_->setText(tr("Close"));
    remindLabel_->setText(tr("Suggest calibrating again"));
    {
        const QSignalBlocker block(remind_);
        remind_->setItemText(0, tr("Never"));
        remind_->setItemText(1, tr("After 6 months"));
        remind_->setItemText(2, tr("After 1 year"));
        remind_->setItemText(3, tr("After 2 years"));
    }
    theme::fitCombo(remind_);
    emptyHint_->setText(tr("No microphones yet. Press \"＋ New microphone\" to register one, or \"Import…\" to read "
                           "a microphone file."));
    const bool l = loading_;
    loading_ = true;
    auto fill = [](QComboBox *c, const QList<std::pair<QString, QString>> &items) {
        const QString cur = c->currentData().toString();
        c->clear();
        for (const auto &[key, text] : items)
            c->addItem(text, key);
        c->setCurrentIndex(std::max(0, c->findData(cur)));
        theme::fitCombo(c);
    };
    fill(type_, {{QString(), tr("Not known")},
                 {QStringLiteral("measurement"), tr("Measurement microphone")},
                 {QStringLiteral("condenser"), tr("Condenser")},
                 {QStringLiteral("electret"), tr("Electret condenser")},
                 {QStringLiteral("dynamic"), tr("Dynamic")},
                 {QStringLiteral("other"), tr("Other")}});
    fill(pattern_, {{QString(), tr("Not known")},
                    {QStringLiteral("omni"), tr("Omnidirectional")},
                    {QStringLiteral("cardioid"), tr("Cardioid")},
                    {QStringLiteral("supercardioid"), tr("Supercardioid")},
                    {QStringLiteral("hypercardioid"), tr("Hypercardioid")},
                    {QStringLiteral("figure8"), tr("Figure-8")},
                    {QStringLiteral("other"), tr("Other")}});
    QList<std::pair<QString, QString>> methods;
    for (MicCalibration c : {MicCalibration::None, MicCalibration::Maker, MicCalibration::Comparison,
                             MicCalibration::Relative, MicCalibration::Datasheet, MicCalibration::Specification,
                             MicCalibration::Typical})
        methods.append({calibrationKey(c), calibrationName(c)});
    fill(method_, methods);
    loading_ = l;
}

void MicDialog::rebuildList()
{
    loading_ = true;
    list_->clear();
    int row = -1;
    for (const MicProfile &m : library_->mics()) {
        auto *item = new QListWidgetItem(m.name.isEmpty() ? tr("(no name)") : m.name, list_);
        item->setData(Qt::UserRole, m.id);
        item->setToolTip(calibrationName(m.calibration));
        if (m.id == currentId_)
            row = list_->count() - 1;
    }
    if (hasCurrent_ && currentId_.isEmpty()) {
        auto *item = new QListWidgetItem(name_->text().isEmpty() ? tr("(new)") : name_->text(), list_);
        item->setData(Qt::UserRole, QString());
        row = list_->count() - 1;
    }
    list_->setCurrentRow(row);
    exportButton_->setEnabled(hasCurrent_ && !currentId_.isEmpty());
    removeButton_->setEnabled(hasCurrent_);
    loading_ = false;
}

void MicDialog::select(const QString &id)
{
    const MicProfile *m = library_->find(id);
    if (!m)
        return;
    showProfile(*m);
    currentId_ = id;
    rebuildList();
}

void MicDialog::showProfile(const MicProfile &m)
{
    loading_ = true;
    base_ = m;
    hasCurrent_ = true;
    form_->parentWidget()->parentWidget()->show();
    emptyHint_->hide();
    name_->setText(m.name);
    name_->setProperty("auto", m.name.isEmpty() || m.name == (m.maker + QLatin1Char(' ') + m.model).trimmed());
    maker_->setText(m.maker);
    model_->setText(m.model);
    serial_->setText(m.serial);
    type_->setCurrentIndex(std::max(0, type_->findData(m.spec.type)));
    pattern_->setCurrentIndex(std::max(0, pattern_->findData(m.spec.pattern)));
    lowHz_->setText(number(m.spec.lowHz, 1));
    highHz_->setText(number(m.spec.highHz, 1));
    tolerance_->setText(number(m.spec.toleranceDb, 1));
    presenceHz_->setText(number(m.spec.presenceHz, 0));
    presenceDb_->setText(number(m.spec.presenceDb, 1));
    sensitivityUnit_->setCurrentIndex(0);
    sensitivity_->setText(std::isfinite(m.sensitivityMvPerPa) && m.sensitivityMvPerPa > 0
                              ? number(20.0 * std::log10(m.sensitivityMvPerPa / 1000.0), 1)
                              : QString());
    method_->setCurrentIndex(std::max(0, method_->findData(calibrationKey(m.calibration))));
    date_->setDate(m.calibrated.isValid() ? m.calibrated : QDate::currentDate());
    source_->setText(m.source);
    response_ = m.response;
    loading_ = false;
    dirty_ = false;
    saveButton_->setEnabled(false);
    updatePreview();
}

MicProfile MicDialog::profileFromForm() const
{
    MicProfile m = base_;
    m.id = currentId_;
    m.name = name_->text().trimmed();
    m.maker = maker_->text().trimmed();
    m.model = model_->text().trimmed();
    m.serial = serial_->text().trimmed();
    if (m.name.isEmpty())
        m.name = (m.maker + QLatin1Char(' ') + m.model).trimmed();
    m.spec.type = type_->currentData().toString();
    m.spec.pattern = pattern_->currentData().toString();
    m.spec.lowHz = parsed(lowHz_);
    m.spec.highHz = parsed(highHz_);
    m.spec.toleranceDb = std::abs(parsed(tolerance_));
    m.spec.presenceHz = parsed(presenceHz_);
    m.spec.presenceDb = parsed(presenceDb_);
    const double s = parsed(sensitivity_);
    if (!std::isfinite(s))
        m.sensitivityMvPerPa = NAN;
    else if (sensitivityUnit_->currentIndex() == 0)
        m.sensitivityMvPerPa = 1000.0 * std::pow(10.0, -std::abs(s) / 20.0);  // dBV/Pa are negative
    else
        m.sensitivityMvPerPa = std::abs(s);
    m.calibration = calibrationFromKey(method_->currentData().toString());
    m.calibrated = date_->date();
    m.source = source_->text().trimmed();
    m.response = response_;
    if (m.response.empty())
        m.calibration = MicCalibration::None;
    return m;
}

void MicDialog::markDirty()
{
    if (loading_ || !hasCurrent_)
        return;
    dirty_ = true;
    saveButton_->setEnabled(true);
}

bool MicDialog::confirmLeave()
{
    if (!dirty_)
        return true;
    const auto answer = QMessageBox::question(
        this, windowTitle(), tr("Save the changes to \"%1\"?").arg(name_->text()),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
    if (answer == QMessageBox::Cancel)
        return false;
    if (answer == QMessageBox::Save)
        return save();
    dirty_ = false;
    if (currentId_.isEmpty())
        hasCurrent_ = false;
    return true;
}

bool MicDialog::save()
{
    MicProfile m = profileFromForm();
    if (m.name.isEmpty()) {
        QMessageBox::information(this, windowTitle(), tr("Enter the maker and model, or a name."));
        return false;
    }
    QString error;
    const QString id = library_->save(m, &error);
    if (id.isEmpty()) {
        QMessageBox::warning(this, windowTitle(), tr("The microphone could not be saved: %1").arg(error));
        return false;
    }
    currentId_ = id;
    if (const MicProfile *saved = library_->find(id))
        base_ = *saved;
    dirty_ = false;
    saveButton_->setEnabled(false);
    rebuildList();
    return true;
}

void MicDialog::updatePreview()
{
    QList<SpectrumView::Trace> traces;
    if (!response_.empty())
        traces.append(responseTrace(response_, theme::color::accent));
    preview_->setTraces(traces);
    preview_->setEmptyText(response_.empty() ? tr("No response yet: measurements with this microphone are not "
                                                  "corrected. Read a calibration file, trace the data sheet "
                                                  "graph, or make it from the specifications.")
                                             : QString());
}

void MicDialog::newMic()
{
    if (!confirmLeave())
        return;
    MicProfile m;
    m.calibrated = QDate::currentDate();
    currentId_.clear();
    showProfile(m);
    dirty_ = true;
    saveButton_->setEnabled(true);
    rebuildList();
    maker_->setFocus();
}

void MicDialog::removeMic()
{
    if (!hasCurrent_)
        return;
    QString question = tr("Delete the microphone \"%1\"?").arg(name_->text());
    const int used = AudioSettings::inputsUsingMic(currentId_);
    if (used > 0)
        question += QStringLiteral("\n\n") +
                    tr("It is used on %n input(s). It is taken off those inputs, and their sound pressure "
                       "calibration made with it is removed too.",
                       nullptr, used);
    if (QMessageBox::question(this, windowTitle(), question) != QMessageBox::Yes)
        return;
    if (!currentId_.isEmpty()) {
        AudioSettings::forgetMic(currentId_);
        library_->remove(currentId_);
    }
    currentId_.clear();
    hasCurrent_ = false;
    dirty_ = false;
    rebuildList();
    if (list_->count() > 0) {
        select(list_->item(0)->data(Qt::UserRole).toString());
    } else {
        form_->parentWidget()->parentWidget()->hide();
        emptyHint_->show();
    }
}

void MicDialog::importProfile()
{
    if (!confirmLeave())
        return;
    const QString path = QFileDialog::getOpenFileName(this, tr("Import microphone"), lastFolder(),
                                                      tr("AudioProbe microphone (*.apmic)"));
    if (path.isEmpty())
        return;
    rememberFolder(path);
    MicProfile m;
    QString error;
    if (!micfile::read(path, &m, &error)) {
        QMessageBox::warning(this, windowTitle(), tr("The file could not be read: %1").arg(error));
        return;
    }
    m.id.clear();  // a new entry in this library
    const QString id = library_->save(m, &error);
    if (id.isEmpty()) {
        QMessageBox::warning(this, windowTitle(), tr("The microphone could not be saved: %1").arg(error));
        return;
    }
    currentId_ = id;
    select(id);
}

void MicDialog::exportProfile()
{
    if (!confirmLeave() || currentId_.isEmpty())
        return;
    const MicProfile *m = library_->find(currentId_);
    if (!m)
        return;
    QString base = m->name;
    base.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>|]")), QStringLiteral("_"));
    const QString path = QFileDialog::getSaveFileName(this, tr("Export microphone"),
                                                      lastFolder() + QLatin1Char('/') + base + QStringLiteral(".apmic"),
                                                      tr("AudioProbe microphone (*.apmic)"));
    if (path.isEmpty())
        return;
    rememberFolder(path);
    QString error;
    if (!micfile::write(path, *m, &error))
        QMessageBox::warning(this, windowTitle(), tr("The file could not be written: %1").arg(error));
}

void MicDialog::importCalibrationFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, tr("Read calibration file"), lastFolder(),
        tr("Calibration files (*.txt *.cal *.frd *.csv *.mic);;All files (*)"));
    if (path.isEmpty())
        return;
    rememberFolder(path);
    CalibrationText text;
    QString error;
    if (!readCalibrationFile(path, &text, &error)) {
        QMessageBox::warning(this, windowTitle(), error);
        return;
    }
    std::vector<dsp::CorrectionPoint> points;
    double sensitivity = NAN;
    if (!confirmCalibrationFile(this, path, text, &points, &sensitivity))
        return;
    response_ = points;
    loading_ = true;
    method_->setCurrentIndex(method_->findData(calibrationKey(MicCalibration::Maker)));
    source_->setText(QFileInfo(path).fileName());
    date_->setDate(QFileInfo(path).lastModified().date());
    if (std::isfinite(sensitivity) && !std::isfinite(parsed(sensitivity_))) {  // field empty
        sensitivityUnit_->setCurrentIndex(1);
        sensitivity_->setText(number(sensitivity, 3));
    }
    loading_ = false;
    markDirty();
    updatePreview();
}

void MicDialog::traceResponse()
{
    ResponseTracerDialog dlg(response_, this);
    if (dlg.exec() != QDialog::Accepted || !dlg.changed())
        return;  // unchanged: keep the response as it is (full detail and phase)
    response_ = dlg.points();
    loading_ = true;
    if (dlg.traced()) {
        method_->setCurrentIndex(method_->findData(calibrationKey(MicCalibration::Datasheet)));
        source_->setText(dlg.sourceName());
        date_->setDate(QDate::currentDate());
    }
    loading_ = false;
    markDirty();
    updatePreview();
}

void MicDialog::responseFromSpecs()
{
    MicSpec spec = profileFromForm().spec;
    if (!std::isfinite(spec.lowHz) && !std::isfinite(spec.highHz)) {
        QMessageBox::information(this, windowTitle(),
                                 tr("Enter the frequency range from the data sheet first (for example 50 – 15000 Hz)."));
        lowHz_->setFocus();
        return;
    }
    if (!response_.empty() &&
        QMessageBox::question(this, windowTitle(), tr("Replace the present response with one made from the "
                                                      "specifications?")) != QMessageBox::Yes)
        return;
    response_ = responseFromSpec(spec);
    loading_ = true;
    method_->setCurrentIndex(method_->findData(calibrationKey(MicCalibration::Specification)));
    date_->setDate(QDate::currentDate());
    if (source_->text().isEmpty())
        source_->setText(tr("Specifications"));
    loading_ = false;
    markDirty();
    updatePreview();
}

void MicDialog::closeEvent(QCloseEvent *event)
{
    if (!confirmLeave()) {
        event->ignore();
        return;
    }
    QDialog::closeEvent(event);
}

}  // namespace ap::app
