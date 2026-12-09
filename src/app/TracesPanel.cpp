// SPDX-License-Identifier: GPL-3.0-only
#include "app/TracesPanel.h"
#include "app/ColorPicker.h"

#include "app/HelpButton.h"

#include "app/Theme.h"
#include "app/TraceFile.h"
#include "app/TraceTools.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QListWidget>
#include <QRadioButton>
#include <QSettings>
#include <QStandardPaths>

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QDir>
#include <QRegularExpression>

namespace ap::app {
TracesPanel::TracesPanel(TraceLibrary *library, QWidget *parent) : QWidget(parent), library_(library)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(6);
    // Import a trace, and make an average or a difference.
    auto *tools = new QHBoxLayout;
    tools->setSpacing(6);
    importButton_ = new QPushButton(this);
    theme::secondary(importButton_);
    mathButton_ = new QPushButton(this);
    theme::secondary(mathButton_);
    tools->addWidget(importButton_);
    tools->addWidget(new HelpButton(HelpTopic::TraceImport, this), 0, Qt::AlignVCenter);
    tools->addStretch(1);
    outer->addLayout(tools);
    // On a row of its own: the panel is narrow, and the whole label must show.
    auto *math = new QHBoxLayout;
    math->setSpacing(6);
    math->addWidget(mathButton_);
    math->addWidget(new HelpButton(HelpTopic::TraceMath, this), 0, Qt::AlignVCenter);
    math->addStretch(1);
    outer->addLayout(math);
    connect(importButton_, &QPushButton::clicked, this, &TracesPanel::importFile);
    connect(mathButton_, &QPushButton::clicked, this, &TracesPanel::calculate);
    list_ = new QVBoxLayout;
    list_->setSpacing(6);
    outer->addLayout(list_);
    empty_ = new QLabel(this);
    empty_->setWordWrap(true);
    theme::caption(empty_);
    outer->addWidget(empty_);
    outer->addStretch(1);
    connect(library_, &TraceLibrary::changed, this, [this] {
        // Rebuilding deletes the widget that sent the signal: do it later.
        QTimer::singleShot(0, this, &TracesPanel::rebuild);
    });
    rebuild();
}

void TracesPanel::rebuild()
{
    qDeleteAll(rows_);
    rows_.clear();
    const auto &traces = library_->traces();
    for (int i = traces.size() - 1; i >= 0; --i) {  // newest first
        const StoredTrace &t = traces[i];
        auto *row = new QWidget(this);
        row->setObjectName(QStringLiteral("traceRow"));
        row->setAttribute(Qt::WA_StyledBackground, true);
        row->setStyleSheet(QStringLiteral("#traceRow { background: %1; border-radius: 12px; }")
                               .arg(theme::color::field.name()));
        // Two lines: the whole name on top, the buttons below (names are never cut).
        auto *v = new QVBoxLayout(row);
        v->setContentsMargins(10, 6, 8, 8);
        v->setSpacing(4);
        auto *h = new QHBoxLayout;
        h->setSpacing(6);
        v->addLayout(h);
        auto *buttons = new QHBoxLayout;
        buttons->setSpacing(6);
        buttons->addStretch(1);
        v->addLayout(buttons);
        auto *colorButton = new ColorButton(t.color, false, false, row);
        connect(colorButton, &ColorButton::colorChosen, this, [this, id = t.id](const QColor &c) {
            QTimer::singleShot(0, this, [this, id, c] { library_->setColor(id, c); });
        });
        h->addWidget(colorButton);
        auto *name = new QLineEdit(t.name, row);
        name->setProperty("flat", true);
        name->setToolTip(tr("Click to rename."));
        name->setCursorPosition(0);
        const QString id = t.id;
        connect(name, &QLineEdit::editingFinished, this, [this, id, name] {
            const QString text = name->text();
            QTimer::singleShot(0, this, [this, id, text] { library_->rename(id, text); });
        });
        h->addWidget(name, 1);
        auto *show = new QPushButton(tr("Show"), row);
        theme::pill(show);
        show->setChecked(t.visible);
        connect(show, &QPushButton::toggled, this, [this, id](bool on) {
            QTimer::singleShot(0, this, [this, id, on] { library_->setVisible(id, on); });
        });
        buttons->addWidget(show);
        auto *exp = new QPushButton(tr("Export…"), row);
        theme::secondary(exp);
        connect(exp, &QPushButton::clicked, this, [this, id] { exportTrace(id); });
        buttons->addWidget(exp);
        auto *del = new QPushButton(tr("Delete"), row);
        theme::secondary(del);
        const QString traceName = t.name;
        connect(del, &QPushButton::clicked, this, [this, id, traceName] {
            if (QMessageBox::question(this, tr("Delete trace"), tr("Delete \"%1\"?").arg(traceName)) ==
                QMessageBox::Yes)
                library_->remove(id);
        });
        buttons->addWidget(del);
        buttons->addWidget(new HelpButton(HelpTopic::TraceRow, row), 0, Qt::AlignVCenter);
        QStringList info;
        info << t.measured.toLocalTime().toString(QStringLiteral("yyyy-MM-dd HH:mm"));
        if (!t.mic.isEmpty())
            info << t.mic;
        info << tr("delay %1 ms").arg(QLocale().toString(t.delayMs, 'f', 2));
        row->setToolTip(info.join(QStringLiteral("  ·  ")));
        list_->addWidget(row);
        rows_.append(row);
    }
    empty_->setText(tr("No traces yet. Press \"＋ Capture\" to keep the current result for comparison."));
    empty_->setVisible(rows_.isEmpty());
    importButton_->setText(tr("Import…"));
    mathButton_->setText(tr("Average / difference…"));
    mathButton_->setEnabled(!traces.isEmpty());
}

namespace {
QString folder()
{
    return QSettings().value(QStringLiteral("traces/folder"),
                             QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
}
}  // namespace

void TracesPanel::importFile()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Import a trace"), folder(),
                                                      tr("Text and CSV files (*.txt *.csv *.frd *.dat);;All files (*)"));
    if (path.isEmpty())
        return;
    QSettings().setValue(QStringLiteral("traces/folder"), QFileInfo(path).absolutePath());
    StoredTrace t;
    QString error;
    if (!tracetools::importTrace(path, &t, &error)) {
        QMessageBox::warning(this, tr("Import a trace"), tr("The file could not be read: %1").arg(error));
        return;
    }
    t.color = library_->nextColor();
    library_->add(std::move(t));
}

void TracesPanel::exportTrace(const QString &id)
{
    const StoredTrace *t = nullptr;
    for (const StoredTrace &x : library_->traces())
        if (x.id == id)
            t = &x;
    if (!t)
        return;
    QString name = t->name;
    name.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>|]")), QStringLiteral("_"));
    const QString csvFilter = tr("CSV (*.csv)"), textFilter = tr("Text (*.txt)");
    QString selected = csvFilter;
    const QString path = QFileDialog::getSaveFileName(this, tr("Export the trace"), QDir(folder()).filePath(name + QStringLiteral(".csv")),
                                                      csvFilter + QStringLiteral(";;") + textFilter, &selected);
    if (path.isEmpty())
        return;
    QSettings().setValue(QStringLiteral("traces/folder"), QFileInfo(path).absolutePath());
    const bool csv = selected == csvFilter && !path.endsWith(QStringLiteral(".txt"), Qt::CaseInsensitive);
    QString error;
    if (!tracetools::exportTrace(path, *t, csv, &error))
        QMessageBox::warning(this, tr("Export the trace"), tr("The file could not be saved: %1").arg(error));
}

void TracesPanel::calculate()
{
    const auto &traces = library_->traces();
    if (traces.isEmpty())
        return;
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Average / difference"));
    auto *v = new QVBoxLayout(&dlg);
    v->setContentsMargins(18, 16, 18, 14);
    v->setSpacing(10);
    auto *avg = new QRadioButton(tr("Average of the ticked traces"), &dlg);
    auto *diff = new QRadioButton(tr("Difference of two traces"), &dlg);
    avg->setChecked(true);
    auto *list = new QListWidget(&dlg);
    for (const StoredTrace &t : traces) {
        auto *item = new QListWidgetItem(t.name, list);
        item->setData(Qt::UserRole, t.id);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(t.visible ? Qt::Checked : Qt::Unchecked);
    }
    list->setMinimumHeight(140);
    auto *aCombo = new QComboBox(&dlg);
    auto *bCombo = new QComboBox(&dlg);
    for (const StoredTrace &t : traces) {
        aCombo->addItem(t.name, t.id);
        bCombo->addItem(t.name, t.id);
    }
    if (traces.size() > 1)
        bCombo->setCurrentIndex(1);
    auto *diffBox = new QWidget(&dlg);
    auto *dl = new QHBoxLayout(diffBox);
    dl->setContentsMargins(24, 0, 0, 0);
    dl->addWidget(aCombo, 1);
    dl->addWidget(new QLabel(QStringLiteral("−"), diffBox));
    dl->addWidget(bCombo, 1);
    auto *note = new QLabel(tr("The result is added as a new trace. The difference shows how much the first trace is "
                               "above the second (dB) at each frequency."),
                            &dlg);
    note->setWordWrap(true);
    theme::caption(note);
    v->addWidget(avg);
    v->addWidget(list);
    v->addWidget(diff);
    v->addWidget(diffBox);
    v->addWidget(note);
    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    box->button(QDialogButtonBox::Ok)->setText(tr("Add the trace"));
    v->addWidget(box);
    auto update = [&] {
        list->setEnabled(avg->isChecked());
        diffBox->setEnabled(diff->isChecked());
    };
    connect(avg, &QRadioButton::toggled, &dlg, update);
    update();
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    dlg.resize(460, dlg.sizeHint().height());
    if (dlg.exec() != QDialog::Accepted)
        return;
    auto find = [&](const QString &id) -> const StoredTrace * {
        for (const StoredTrace &t : traces)
            if (t.id == id)
                return &t;
        return nullptr;
    };
    StoredTrace result;
    if (avg->isChecked()) {
        QList<StoredTrace> chosen;
        for (int i = 0; i < list->count(); ++i)
            if (list->item(i)->checkState() == Qt::Checked)
                if (const StoredTrace *t = find(list->item(i)->data(Qt::UserRole).toString()))
                    chosen.append(*t);
        if (chosen.size() < 2) {
            QMessageBox::information(this, tr("Average / difference"), tr("Tick at least two traces."));
            return;
        }
        result = tracetools::average(chosen);
    } else {
        const StoredTrace *a = find(aCombo->currentData().toString()), *b = find(bCombo->currentData().toString());
        if (!a || !b || a == b) {
            QMessageBox::information(this, tr("Average / difference"), tr("Choose two different traces."));
            return;
        }
        result = tracetools::difference(*a, *b);
    }
    result.color = library_->nextColor();
    library_->add(std::move(result));
}

void TracesPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        rebuild();
    QWidget::changeEvent(event);
}

}  // namespace ap::app
