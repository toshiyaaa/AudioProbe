// SPDX-License-Identifier: GPL-3.0-only
#include "app/SplLogDialog.h"

#include "app/HelpButton.h"
#include "app/HelpTexts.h"
#include "app/Theme.h"

#include <QAbstractTableModel>
#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QFileDialog>
#include <QFileInfo>
#include <QFile>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPdfWriter>
#include <QPushButton>
#include <QSettings>
#include <QSplitter>
#include <QStandardPaths>
#include <QTableView>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {

using analysis::SplLogRow;
using analysis::SplLogValues;

const char *weightLetter(dsp::Weighting w)
{
    switch (w) {
    case dsp::Weighting::A: return "A";
    case dsp::Weighting::C: return "C";
    case dsp::Weighting::Z:
    default: return "Z";
    }
}

bool calibrated(const StoredLog &log, std::size_t c)
{
    return c < log.log.channels().size() && std::isfinite(log.log.channels()[c].offsetDb);
}
double offset(const StoredLog &log, std::size_t c) { return calibrated(log, c) ? log.log.channels()[c].offsetDb : 0.0; }
QString unit(const StoredLog &log, std::size_t c)
{
    return calibrated(log, c) ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
}
QString level(double v, double off)
{
    return std::isfinite(v) ? QLocale().toString(v + off, 'f', 1) : QStringLiteral("—");
}
QString channelName(const StoredLog &log, std::size_t c)
{
    return QString::fromStdString(log.log.channels()[c].name);
}

QString duration(double seconds)
{
    const auto s = static_cast<qint64>(std::llround(seconds));
    return QStringLiteral("%1:%2:%3")
        .arg(s / 3600)
        .arg((s / 60) % 60, 2, 10, QLatin1Char('0'))
        .arg(s % 60, 2, 10, QLatin1Char('0'));
}

QString intervalText(int seconds)
{
    if (seconds % 3600 == 0)
        return QCoreApplication::translate("ap::app::SplLogDialog", "%n hour(s)", nullptr, seconds / 3600);
    if (seconds % 60 == 0)
        return QCoreApplication::translate("ap::app::SplLogDialog", "%n min", nullptr, seconds / 60);
    return QCoreApplication::translate("ap::app::SplLogDialog", "%n s", nullptr, seconds);
}

QString timeText(qint64 ms, bool withDate)
{
    const QDateTime t = QDateTime::fromMSecsSinceEpoch(ms);
    return t.toString(withDate ? QStringLiteral("yyyy-MM-dd HH:mm:ss") : QStringLiteral("HH:mm:ss"));
}

// The symbol of a level as plain text, e.g. "LAeq", "LAFmax", "LCpeak".
QString symbol(const char *index, dsp::Weighting w, const char *after = "")
{
    return QStringLiteral("L%1%2%3").arg(QLatin1String(weightLetter(w)), QLatin1String(index), QLatin1String(after));
}

}  // namespace

// ---- table model: one row per interval ----

class LogRowModel : public QAbstractTableModel {
public:
    using QAbstractTableModel::QAbstractTableModel;
    void setLog(const StoredLog *log, dsp::Weighting w)
    {
        beginResetModel();
        log_ = log;
        w_ = w;
        endResetModel();
    }
    static constexpr int kPerChannel = 5;  // Leq, Fmax, Fmin, Cpeak, overload
    int rowCount(const QModelIndex &parent = {}) const override
    {
        return parent.isValid() || !log_ ? 0 : static_cast<int>(log_->log.rows().size());
    }
    int columnCount(const QModelIndex &parent = {}) const override
    {
        return parent.isValid() || !log_ ? 0 : 1 + kPerChannel * static_cast<int>(log_->log.channels().size());
    }
    QVariant data(const QModelIndex &index, int role) const override
    {
        if (!log_ || !index.isValid())
            return {};
        if (role == Qt::TextAlignmentRole)
            return index.column() == 0 ? QVariant(Qt::AlignLeft | Qt::AlignVCenter)
                                       : QVariant(Qt::AlignRight | Qt::AlignVCenter);
        if (role != Qt::DisplayRole)
            return {};
        const SplLogRow &r = log_->log.rows()[static_cast<std::size_t>(index.row())];
        if (index.column() == 0)
            return timeText(r.startMs, false);
        const auto c = static_cast<std::size_t>((index.column() - 1) / kPerChannel);
        const int k = (index.column() - 1) % kPerChannel;
        if (c >= r.channels.size())
            return {};
        const SplLogValues &v = r.channels[c];
        const auto w = static_cast<std::size_t>(w_);
        const double off = offset(*log_, c);
        switch (k) {
        case 0: return level(v.leq[w], off);
        case 1: return level(v.maxFast[w], off);
        case 2: return level(v.minFast[w], off);
        case 3: return level(v.peak[static_cast<std::size_t>(dsp::Weighting::C)], off);
        default: return v.overload ? QCoreApplication::translate("ap::app::SplLogDialog", "Overload") : QString();
        }
    }
    QVariant headerData(int section, Qt::Orientation o, int role) const override
    {
        if (o != Qt::Horizontal || role != Qt::DisplayRole || !log_)
            return QAbstractTableModel::headerData(section, o, role);
        if (section == 0)
            return QCoreApplication::translate("ap::app::SplLogDialog", "Time");
        const auto c = static_cast<std::size_t>((section - 1) / kPerChannel);
        const int k = (section - 1) % kPerChannel;
        const QString u = unit(*log_, c);
        QString what;
        switch (k) {
        case 0: what = symbol("eq", w_); break;
        case 1: what = symbol("Fmax", w_); break;
        case 2: what = symbol("Fmin", w_); break;
        case 3: what = symbol("peak", dsp::Weighting::C); break;
        default: return channelName(*log_, c) + QStringLiteral("\n") + QCoreApplication::translate("ap::app::SplLogDialog", "Overload");
        }
        return channelName(*log_, c) + QStringLiteral("\n") + what + QStringLiteral(" (") + u + QStringLiteral(")");
    }

private:
    const StoredLog *log_ = nullptr;
    dsp::Weighting w_ = dsp::Weighting::A;
};

// ---- graph ----

LogGraph::LogGraph(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(160);
}

void LogGraph::setLog(const StoredLog *log, dsp::Weighting weighting)
{
    log_ = log;
    weighting_ = weighting;
    update();
}

void LogGraph::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    if (!log_) {
        p.fillRect(rect(), theme::color::plot);
        return;
    }
    paintGraph(p, QRectF(rect()), *log_, weighting_, false);
}

void LogGraph::paintGraph(QPainter &p, const QRectF &area, const StoredLog &log, dsp::Weighting weighting,
                          bool print)
{
    const double px = p.device() ? p.device()->logicalDpiX() / 96.0 : 1.0;  // one screen pixel
    const QColor bg = print ? QColor(Qt::white) : theme::color::plot;
    const QColor grid = print ? QColor(0xd0, 0xd4, 0xdc) : theme::color::border;
    const QColor text = print ? QColor(0x20, 0x24, 0x2c) : theme::color::text;
    p.save();
    p.fillRect(area, bg);
    QFont f = p.font();
    f.setPointSizeF(8.5);
    p.setFont(f);
    const QFontMetricsF fm(f, p.device());
    const QRectF r = area.adjusted(fm.horizontalAdvance(QStringLiteral("-000")) + 10 * px, 8 * px, -10 * px,
                                   -(fm.height() + 8 * px));
    const auto &rows = log.log.rows();
    const auto w = static_cast<std::size_t>(weighting);
    const std::size_t nCh = log.log.channels().size();

    // Level range from the data (10 dB steps).
    double lo = 1e9, hi = -1e9;
    for (const auto &row : rows)
        for (std::size_t c = 0; c < nCh && c < row.channels.size(); ++c) {
            const double off = offset(log, c);
            for (double v : {row.channels[c].leq[w], row.channels[c].maxFast[w], row.channels[c].minFast[w]})
                if (std::isfinite(v)) {
                    lo = std::min(lo, v + off);
                    hi = std::max(hi, v + off);
                }
        }
    if (lo > hi) {
        lo = 0;
        hi = 100;
    }
    lo = std::floor((lo - 3) / 10) * 10;
    hi = std::ceil((hi + 3) / 10) * 10;
    if (hi - lo < 30)
        lo = hi - 30;
    const double t0 = static_cast<double>(log.log.startMs());
    const double t1 = t0 + std::max(1.0, log.log.seconds()) * 1000.0;
    auto xOf = [&](double ms) { return r.left() + (ms - t0) / (t1 - t0) * r.width(); };
    auto yOf = [&](double db) { return r.bottom() - (db - lo) / (hi - lo) * r.height(); };

    // Grid and level labels.
    p.setPen(QPen(grid, 1 * px));
    for (double db = lo; db <= hi + 0.01; db += 10) {
        const double y = yOf(db);
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
    }
    p.setPen(text);
    for (double db = lo; db <= hi + 0.01; db += 10) {
        const double y = yOf(db);
        p.drawText(QRectF(area.left(), y - fm.height() / 2, r.left() - area.left() - 6 * px, fm.height()),
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(static_cast<int>(db)));
    }
    // Time labels: a round step giving at most about 8 labels.
    const double span = (t1 - t0) / 1000.0;
    double step = 21600;
    for (double s : {1., 2., 5., 10., 15., 30., 60., 120., 300., 600., 900., 1800., 3600., 7200., 10800., 21600.})
        if (span / s <= 8) {
            step = s;
            break;
        }
    const QString fmt = step < 60 ? QStringLiteral("HH:mm:ss") : QStringLiteral("HH:mm");
    const QDateTime startLocal = QDateTime::fromMSecsSinceEpoch(log.log.startMs());
    // First label on a whole step of the local clock.
    const qint64 localStartSec = startLocal.toSecsSinceEpoch() + startLocal.offsetFromUtc();
    const auto stepSec = static_cast<qint64>(step);
    qint64 first = (localStartSec + stepSec - 1) / stepSec * stepSec - startLocal.offsetFromUtc();
    for (qint64 s = first; static_cast<double>(s) * 1000.0 <= t1; s += stepSec) {
        const double x = xOf(static_cast<double>(s) * 1000.0);
        p.setPen(QPen(grid, 1 * px));
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
        p.setPen(text);
        const QString label = QDateTime::fromSecsSinceEpoch(s).toString(fmt);
        const double tw = fm.horizontalAdvance(label);
        p.drawText(QRectF(x - tw / 2 - 2, r.bottom() + 4 * px, tw + 4, fm.height()), Qt::AlignCenter, label);
    }
    // Lines: Fast maximum (faint) under Leq.
    p.setClipRect(r);
    for (int pass = 0; pass < 2; ++pass)
        for (std::size_t c = 0; c < nCh; ++c) {
            QColor col = theme::channelColor(static_cast<int>(c));
            if (print)
                col = col.darker(130);
            if (pass == 0)
                col.setAlpha(90);
            QPainterPath path;
            bool started = false;
            const double off = offset(log, c);
            for (const auto &row : rows) {
                if (c >= row.channels.size())
                    continue;
                const double v = pass == 0 ? row.channels[c].maxFast[w] : row.channels[c].leq[w];
                if (!std::isfinite(v)) {
                    started = false;
                    continue;
                }
                const QPointF pt(xOf(static_cast<double>(row.startMs) + row.seconds * 500.0), yOf(v + off));
                if (started)
                    path.lineTo(pt);
                else
                    path.moveTo(pt);
                started = true;
            }
            p.setPen(QPen(col, (pass == 0 ? 1.0 : 1.8) * px, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.setBrush(Qt::NoBrush);
            p.drawPath(path);
        }
    p.setClipping(false);
    // Legend (top right): channel names in their colours.
    double x = r.right() - 6 * px;
    for (int c = static_cast<int>(nCh) - 1; c >= 0; --c) {
        const QString name = channelName(log, static_cast<std::size_t>(c));
        const double tw = fm.horizontalAdvance(name);
        x -= tw;
        p.setPen(text);
        p.drawText(QPointF(x, r.top() + fm.ascent() + 4 * px), name);
        QColor col = theme::channelColor(c);
        if (print)
            col = col.darker(130);
        p.setPen(Qt::NoPen);
        p.setBrush(col);
        p.drawEllipse(QPointF(x - 8 * px, r.top() + fm.ascent() / 2 + 5 * px), 3.5 * px, 3.5 * px);
        x -= 22 * px;
    }
    p.restore();
}

// ---- dialog ----

SplLogDialog::SplLogDialog(const QString &select, QWidget *parent) : QDialog(parent)
{
    auto *outer = new QHBoxLayout(this);
    outer->setContentsMargins(16, 16, 16, 16);
    outer->setSpacing(14);

    // Left: stored logs.
    auto *left = new QFrame(this);
    theme::card(left);
    left->setFixedWidth(260);
    auto *lv = new QVBoxLayout(left);
    lv->setContentsMargins(14, 12, 14, 14);
    lv->setSpacing(10);
    listTitle_ = new QLabel(left);
    theme::sectionTitle(listTitle_);
    lv->addWidget(captionRow(left, listTitle_, new HelpButton(HelpTopic::SplLogList, left)));
    list_ = new QListWidget(left);
    lv->addWidget(list_, 1);
    removeButton_ = new QPushButton(left);
    theme::secondary(removeButton_);
    {
        auto *h = new QHBoxLayout;
        h->setSpacing(6);
        h->addWidget(removeButton_, 1);
        h->addWidget(new HelpButton(HelpTopic::SplLogDelete, left), 0, Qt::AlignVCenter);
        lv->addLayout(h);
    }
    outer->addWidget(left);

    // Right: the selected log.
    auto *right = new QVBoxLayout;
    right->setSpacing(10);
    view_ = new QFrame(this);
    theme::card(view_);
    auto *v = new QVBoxLayout(view_);
    v->setContentsMargins(16, 12, 16, 14);
    v->setSpacing(10);
    auto *head = new QHBoxLayout;
    head->setSpacing(12);
    auto *names = new QVBoxLayout;
    names->setSpacing(2);
    title_ = new QLabel(view_);
    theme::sectionTitle(title_);
    details_ = new QLabel(view_);
    theme::caption(details_);
    details_->setWordWrap(true);
    names->addWidget(title_);
    names->addWidget(details_);
    head->addLayout(names, 1);
    weightingLabel_ = new QLabel(view_);
    weightingCombo_ = new QComboBox(view_);
    for (dsp::Weighting w : {dsp::Weighting::A, dsp::Weighting::C, dsp::Weighting::Z})
        weightingCombo_->addItem(QString(), static_cast<int>(w));
    head->addWidget(inlineField(view_, weightingLabel_, new HelpButton(HelpTopic::SplLogWeighting, view_),
                                weightingCombo_),
                    0, Qt::AlignTop);
    v->addLayout(head);

    summaryTitle_ = new QLabel(view_);
    theme::caption(summaryTitle_);
    v->addWidget(captionRow(view_, summaryTitle_, new HelpButton(HelpTopic::SplLogSummary, view_)));
    summary_ = new QTableWidget(view_);
    summary_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    summary_->setSelectionMode(QAbstractItemView::NoSelection);
    summary_->verticalHeader()->hide();
    summary_->setFocusPolicy(Qt::NoFocus);
    summary_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    summary_->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    v->addWidget(summary_);

    auto *split = new QSplitter(Qt::Vertical, view_);
    split->setChildrenCollapsible(false);
    auto *graphBox = new QWidget(split);
    auto *gv = new QVBoxLayout(graphBox);
    gv->setContentsMargins(0, 0, 0, 0);
    gv->setSpacing(6);
    graphTitle_ = new QLabel(graphBox);
    theme::caption(graphTitle_);
    gv->addWidget(captionRow(graphBox, graphTitle_, new HelpButton(HelpTopic::SplLogGraph, graphBox)));
    graph_ = new LogGraph(graphBox);
    gv->addWidget(graph_, 1);
    auto *tableBox = new QWidget(split);
    auto *tv = new QVBoxLayout(tableBox);
    tv->setContentsMargins(0, 6, 0, 0);
    tv->setSpacing(6);
    tableTitle_ = new QLabel(tableBox);
    theme::caption(tableTitle_);
    tv->addWidget(captionRow(tableBox, tableTitle_, new HelpButton(HelpTopic::SplLogTable, tableBox)));
    table_ = new QTableView(tableBox);
    model_ = new LogRowModel(this);
    table_->setModel(model_);
    table_->verticalHeader()->hide();
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    tv->addWidget(table_, 1);
    split->addWidget(graphBox);
    split->addWidget(tableBox);
    split->setSizes({260, 260});
    v->addWidget(split, 1);
    emptyLabel_ = new QLabel(this);
    emptyLabel_->setWordWrap(true);
    emptyLabel_->setAlignment(Qt::AlignCenter);
    right->addWidget(view_, 1);
    right->addWidget(emptyLabel_, 1);

    auto *bottom = new QHBoxLayout;
    bottom->setSpacing(8);
    csvButton_ = new QPushButton(this);
    reportButton_ = new QPushButton(this);
    closeButton_ = new QPushButton(this);
    for (QPushButton *b : {csvButton_, reportButton_, closeButton_})
        theme::secondary(b);
    bottom->addWidget(csvButton_);
    bottom->addWidget(new HelpButton(HelpTopic::SplLogCsv, this), 0, Qt::AlignVCenter);
    bottom->addSpacing(6);
    bottom->addWidget(reportButton_);
    bottom->addWidget(new HelpButton(HelpTopic::SplLogReport, this), 0, Qt::AlignVCenter);
    bottom->addStretch(1);
    bottom->addWidget(closeButton_);
    right->addLayout(bottom);
    outer->addLayout(right, 1);

    connect(list_, &QListWidget::currentRowChanged, this, &SplLogDialog::showLog);
    connect(weightingCombo_, &QComboBox::currentIndexChanged, this, &SplLogDialog::updateView);
    connect(removeButton_, &QPushButton::clicked, this, &SplLogDialog::removeLog);
    connect(csvButton_, &QPushButton::clicked, this, &SplLogDialog::exportCsv);
    connect(reportButton_, &QPushButton::clicked, this, &SplLogDialog::saveReport);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::close);

    retranslateUi();
    reloadList(select);
    theme::resizeWithinScreen(this, 1180, 800);
}

SplLogDialog::~SplLogDialog() = default;

dsp::Weighting SplLogDialog::weighting() const
{
    return static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
}

void SplLogDialog::retranslateUi()
{
    setWindowTitle(tr("Sound level logs"));
    listTitle_->setText(tr("Logs"));
    removeButton_->setText(tr("Delete"));
    weightingLabel_->setText(tr("Weighting"));
    weightingCombo_->setItemText(0, QStringLiteral("A"));
    weightingCombo_->setItemText(1, QStringLiteral("C"));
    weightingCombo_->setItemText(2, QStringLiteral("Z"));
    theme::fitCombo(weightingCombo_);
    summaryTitle_->setText(tr("Whole log"));
    graphTitle_->setText(tr("Level over time"));
    tableTitle_->setText(tr("Every interval"));
    csvButton_->setText(tr("Export CSV…"));
    reportButton_->setText(tr("Save report (PDF)…"));
    closeButton_->setText(tr("Close"));
    emptyLabel_->setText(tr("No logs yet. On the Sound level tab, press \"● Record\" to start one."));
}

void SplLogDialog::reloadList(const QString &select)
{
    entries_ = logfile::list();
    const QSignalBlocker block(list_);
    list_->clear();
    int row = entries_.isEmpty() ? -1 : 0;
    for (int i = 0; i < entries_.size(); ++i) {
        const auto &e = entries_[i];
        const QString when = e.start.toLocalTime().toString(QStringLiteral("yyyy-MM-dd HH:mm"));
        list_->addItem(when + QStringLiteral("\n") + duration(e.seconds));
        if (e.id == select)
            row = i;
    }
    list_->setCurrentRow(row);
    showLog(row);
}

void SplLogDialog::showLog(int row)
{
    loaded_ = false;
    if (row >= 0 && row < entries_.size()) {
        QString error;
        log_ = StoredLog{};
        loaded_ = logfile::read(entries_[row].path, &log_, &error);
        if (!loaded_)
            QMessageBox::warning(this, windowTitle(), tr("The log could not be read: %1").arg(error));
    }
    updateView();
}

void SplLogDialog::updateView()
{
    const bool has = loaded_;
    view_->setVisible(has);
    emptyLabel_->setVisible(!has && entries_.isEmpty());
    removeButton_->setEnabled(has);
    csvButton_->setEnabled(has);
    reportButton_->setEnabled(has);
    if (!has) {
        model_->setLog(nullptr, weighting());
        graph_->setLog(nullptr, weighting());
        return;
    }
    const auto &l = log_.log;
    const qint64 endMs = l.startMs() + static_cast<qint64>(l.seconds() * 1000.0);
    title_->setText(timeText(l.startMs(), true) + QStringLiteral(" – ") + timeText(endMs, false));
    QStringList info;
    info << tr("Length %1").arg(duration(l.seconds())) << tr("Interval %1").arg(intervalText(l.intervalSeconds()));
    if (!log_.device.isEmpty())
        info << log_.device;
    QStringList chans;
    for (std::size_t c = 0; c < l.channels().size(); ++c) {
        const auto &ch = l.channels()[c];
        QString s = channelName(log_, c);
        if (!ch.mic.empty())
            s += QStringLiteral(": ") + QString::fromStdString(ch.mic);
        if (!ch.calibration.empty())
            s += QStringLiteral(" (") + QString::fromStdString(ch.calibration) + QStringLiteral(")");
        if (!calibrated(log_, c))
            s += QStringLiteral(" · ") + tr("not calibrated: dBFS");
        chans << s;
    }
    details_->setText(info.join(QStringLiteral("  ·  ")) + QStringLiteral("\n") + chans.join(QStringLiteral("\n")));

    // Summary: one row per channel.
    const dsp::Weighting w = weighting();
    const auto wi = static_cast<std::size_t>(w);
    const QStringList heads = {tr("Input"),
                               symbol("eq", w),
                               symbol("Fmax", w),
                               symbol("Fmin", w),
                               symbol("peak", dsp::Weighting::C),
                               QStringLiteral("LAF10"),
                               QStringLiteral("LAF50"),
                               QStringLiteral("LAF90"),
                               tr("Overload")};
    summary_->clear();
    summary_->setColumnCount(heads.size());
    summary_->setHorizontalHeaderLabels(heads);
    summary_->setRowCount(static_cast<int>(l.channels().size()));
    for (std::size_t c = 0; c < l.channels().size(); ++c) {
        const auto s = l.summary(static_cast<int>(c));
        const double off = offset(log_, c);
        const QString u = QStringLiteral(" ") + unit(log_, c);
        const QStringList cells = {channelName(log_, c),
                                   level(s.leq[wi], off) + u,
                                   level(s.maxFast[wi], off) + u,
                                   level(s.minFast[wi], off) + u,
                                   level(s.peak[static_cast<std::size_t>(dsp::Weighting::C)], off) + u,
                                   level(s.l10, off) + u,
                                   level(s.l50, off) + u,
                                   level(s.l90, off) + u,
                                   s.overload ? tr("Yes") : tr("No")};
        for (int k = 0; k < cells.size(); ++k) {
            auto *item = new QTableWidgetItem(cells[k]);
            item->setTextAlignment(k == 0 ? Qt::AlignLeft | Qt::AlignVCenter : Qt::AlignRight | Qt::AlignVCenter);
            summary_->setItem(static_cast<int>(c), k, item);
        }
    }
    summary_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    summary_->resizeRowsToContents();
    int h = summary_->horizontalHeader()->height() + 4;
    for (int r = 0; r < summary_->rowCount(); ++r)
        h += summary_->rowHeight(r);
    summary_->setFixedHeight(h);

    graph_->setLog(&log_, w);
    model_->setLog(&log_, w);
    table_->resizeColumnsToContents();
}

void SplLogDialog::exportCsv()
{
    QSettings st;
    const QString dir = st.value(QStringLiteral("logs/lastFolder"),
                                 QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                            .toString();
    const QString name = QDateTime::fromMSecsSinceEpoch(log_.log.startMs()).toString(QStringLiteral("yyyyMMdd-HHmm"));
    const QString path = QFileDialog::getSaveFileName(this, tr("Export CSV"),
                                                      dir + QStringLiteral("/sound-level-") + name +
                                                          QStringLiteral(".csv"),
                                                      tr("CSV (*.csv)"));
    if (path.isEmpty())
        return;
    st.setValue(QStringLiteral("logs/lastFolder"), QFileInfo(path).absolutePath());
    QString error;
    if (!logfile::writeCsv(path, log_, &error))
        QMessageBox::warning(this, windowTitle(), tr("The file could not be saved: %1").arg(error));
}

void SplLogDialog::saveReport()
{
    QSettings st;
    const QString dir = st.value(QStringLiteral("logs/lastFolder"),
                                 QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                            .toString();
    const QString name = QDateTime::fromMSecsSinceEpoch(log_.log.startMs()).toString(QStringLiteral("yyyyMMdd-HHmm"));
    const QString path = QFileDialog::getSaveFileName(this, tr("Save report"),
                                                      dir + QStringLiteral("/sound-level-report-") + name +
                                                          QStringLiteral(".pdf"),
                                                      tr("PDF (*.pdf)"));
    if (path.isEmpty())
        return;
    st.setValue(QStringLiteral("logs/lastFolder"), QFileInfo(path).absolutePath());
    QString error;
    if (writeReport(path, log_, weighting(), &error))
        QMessageBox::information(this, windowTitle(), tr("The report was saved:\n%1").arg(path));
    else
        QMessageBox::warning(this, windowTitle(), tr("The file could not be saved: %1").arg(error));
}

bool SplLogDialog::writeReport(const QString &path, const StoredLog &log_, dsp::Weighting w, QString *error)
{
    const auto &l = log_.log;
    const auto wi = static_cast<std::size_t>(w);
    // Table rows: the shortest grouping that keeps the report short.
    int group = l.intervalSeconds();
    for (int s : {1, 10, 60, 300, 900, 3600, 21600})
        if (s >= l.intervalSeconds() && s % l.intervalSeconds() == 0 && l.seconds() / s <= 400) {
            group = s;
            break;
        }
    const auto rows = l.grouped(group);

    QPdfWriter pdf(path);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);
    pdf.setResolution(300);
    pdf.setTitle(tr("Sound level report"));
    pdf.setCreator(QStringLiteral("AudioProbe"));
    QPainter p(&pdf);
    if (!p.isActive()) {
        if (error)
            *error = path;
        return false;
    }
    p.setRenderHint(QPainter::Antialiasing, true);
    const double px = 300.0 / 96.0;
    const double W = pdf.width(), H = pdf.height();
    const QColor ink(0x20, 0x24, 0x2c), rule(0xc0, 0xc4, 0xcc);
    QFont base = QApplication::font();
    auto setSize = [&](double pt, bool bold) {
        QFont f = base;
        f.setPointSizeF(pt);
        f.setBold(bold);
        p.setFont(f);
        return QFontMetricsF(f, &pdf);
    };
    int page = 1;
    const int perPage = 52;
    const int pages = 1 + static_cast<int>((rows.size() + perPage - 1) / perPage);
    auto footer = [&] {
        const QFontMetricsF fm = setSize(8, false);
        p.setPen(ink);
        p.drawText(QRectF(0, H - fm.height(), W, fm.height()), Qt::AlignRight,
                   QStringLiteral("AudioProbe · %1 / %2").arg(page).arg(pages));
    };

    // Page 1: conditions, summary and graph.
    double y = 0;
    QFontMetricsF fm = setSize(16, true);
    p.setPen(ink);
    p.drawText(QPointF(0, y + fm.ascent()), tr("Sound level report"));
    y += fm.height() + 10 * px;
    fm = setSize(10, false);
    const qint64 endMs = l.startMs() + static_cast<qint64>(l.seconds() * 1000.0);
    QStringList lines;
    lines << tr("Start: %1").arg(timeText(l.startMs(), true)) << tr("End: %1").arg(timeText(endMs, true))
          << tr("Length: %1").arg(duration(l.seconds()))
          << tr("Logging interval: %1").arg(intervalText(l.intervalSeconds()));
    if (!log_.device.isEmpty())
        lines << tr("Audio interface: %1").arg(log_.device);
    for (std::size_t c = 0; c < l.channels().size(); ++c) {
        const auto &ch = l.channels()[c];
        QString s = channelName(log_, c) + QStringLiteral(": ");
        s += ch.mic.empty() ? tr("no microphone registered") : QString::fromStdString(ch.mic);
        if (!ch.calibration.empty())
            s += QStringLiteral(" · ") + QString::fromStdString(ch.calibration);
        s += QStringLiteral(" · ") + unit(log_, c);
        lines << s;
    }
    for (const QString &s : lines) {
        p.drawText(QPointF(0, y + fm.ascent()), s);
        y += fm.height() * 1.2;
    }
    y += 10 * px;

    // Summary table.
    fm = setSize(11, true);
    p.drawText(QPointF(0, y + fm.ascent()), tr("Whole log"));
    y += fm.height() + 4 * px;
    const QStringList heads = {tr("Input"),
                               symbol("eq", w),
                               symbol("Fmax", w),
                               symbol("Fmin", w),
                               symbol("peak", dsp::Weighting::C),
                               QStringLiteral("LAF10"),
                               QStringLiteral("LAF50"),
                               QStringLiteral("LAF90"),
                               tr("Overload")};
    fm = setSize(9, false);
    const double rowH = fm.height() * 1.5;
    const double firstW = W * 0.2, colW = (W - firstW) / (heads.size() - 1);
    auto cellRect = [&](int k, double top) {
        return k == 0 ? QRectF(0, top, firstW, rowH) : QRectF(firstW + (k - 1) * colW, top, colW, rowH);
    };
    setSize(9, true);
    for (int k = 0; k < heads.size(); ++k)
        p.drawText(cellRect(k, y).adjusted(4 * px, 0, -4 * px, 0),
                   (k == 0 ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, heads[k]);
    y += rowH;
    p.setPen(QPen(rule, 1 * px));
    p.drawLine(QPointF(0, y), QPointF(W, y));
    setSize(9, false);
    for (std::size_t c = 0; c < l.channels().size(); ++c) {
        const auto s = l.summary(static_cast<int>(c));
        const double off = offset(log_, c);
        const QStringList cells = {channelName(log_, c) + QStringLiteral(" (") + unit(log_, c) + QStringLiteral(")"),
                                   level(s.leq[wi], off),
                                   level(s.maxFast[wi], off),
                                   level(s.minFast[wi], off),
                                   level(s.peak[static_cast<std::size_t>(dsp::Weighting::C)], off),
                                   level(s.l10, off),
                                   level(s.l50, off),
                                   level(s.l90, off),
                                   s.overload ? tr("Yes") : tr("No")};
        p.setPen(ink);
        for (int k = 0; k < cells.size(); ++k)
            p.drawText(cellRect(k, y).adjusted(4 * px, 0, -4 * px, 0),
                       (k == 0 ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, cells[k]);
        y += rowH;
        p.setPen(QPen(rule, 1 * px));
        p.drawLine(QPointF(0, y), QPointF(W, y));
    }
    y += 14 * px;

    // Graph.
    fm = setSize(11, true);
    p.setPen(ink);
    p.drawText(QPointF(0, y + fm.ascent()),
               tr("Level over time: %1 per row (line), %2 (faint line)").arg(symbol("eq", w), symbol("Fmax", w)));
    y += fm.height() + 4 * px;
    const double graphH = std::min(H * 0.38, H - y - 40 * px);
    LogGraph::paintGraph(p, QRectF(0, y, W, graphH), log_, w, true);
    y += graphH + 10 * px;
    fm = setSize(8, false);
    p.setPen(ink);
    p.drawText(QRectF(0, y, W, H - y - 20 * px), Qt::TextWordWrap,
               tr("Fast and Slow time weighting, A, C and Z frequency weighting as in sound level meter "
                  "standards. LAF10, LAF50 and LAF90: the A-weighted Fast level exceeded 10, 50 and 90 % of the "
                  "time. Levels in dB SPL come from the SPL calibration of each input; levels in dBFS are not "
                  "calibrated."));
    footer();

    // Table pages.
    const int nCh = static_cast<int>(l.channels().size());
    const int cols = 1 + 3 * nCh;
    const double timeW = W * 0.16, valW = (W - timeW) / std::max(1, cols - 1);
    auto colRect = [&](int k, double top, double h) {
        return k == 0 ? QRectF(0, top, timeW, h) : QRectF(timeW + (k - 1) * valW, top, valW, h);
    };
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (i % perPage == 0) {
            pdf.newPage();
            ++page;
            y = 0;
            fm = setSize(11, true);
            p.setPen(ink);
            p.drawText(QPointF(0, y + fm.ascent()), tr("Levels every %1").arg(intervalText(group)));
            y += fm.height() + 6 * px;
            fm = setSize(8, true);
            const double hh = fm.height() * 2.4;
            for (int k = 0; k < cols; ++k) {
                QString h;
                if (k == 0) {
                    h = tr("Start");
                } else {
                    const auto c = static_cast<std::size_t>((k - 1) / 3);
                    const int what = (k - 1) % 3;
                    h = channelName(log_, c) + QStringLiteral("\n") +
                        (what == 0   ? symbol("eq", w)
                         : what == 1 ? symbol("Fmax", w)
                                     : symbol("peak", dsp::Weighting::C));
                }
                p.drawText(colRect(k, y, hh).adjusted(3 * px, 0, -3 * px, 0),
                           (k == 0 ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, h);
            }
            y += hh;
            p.setPen(QPen(rule, 1 * px));
            p.drawLine(QPointF(0, y), QPointF(W, y));
            fm = setSize(8, false);
        }
        const SplLogRow &r = rows[i];
        const double rh = fm.height() * 1.35;
        p.setPen(ink);
        p.drawText(colRect(0, y, rh).adjusted(3 * px, 0, 0, 0), Qt::AlignLeft | Qt::AlignVCenter,
                   timeText(r.startMs, group >= 3600 || rows.front().startMs / 86400000 != rows.back().startMs / 86400000));
        for (int c = 0; c < nCh && c < static_cast<int>(r.channels.size()); ++c) {
            const auto &v = r.channels[static_cast<std::size_t>(c)];
            const double off = offset(log_, static_cast<std::size_t>(c));
            const QString cells[3] = {level(v.leq[wi], off), level(v.maxFast[wi], off),
                                      level(v.peak[static_cast<std::size_t>(dsp::Weighting::C)], off) +
                                          (v.overload ? QStringLiteral(" !") : QString())};
            for (int k = 0; k < 3; ++k)
                p.drawText(colRect(1 + 3 * c + k, y, rh).adjusted(0, 0, -3 * px, 0), Qt::AlignRight | Qt::AlignVCenter,
                           cells[k]);
        }
        y += rh;
        if (i % perPage == perPage - 1 || i + 1 == rows.size()) {
            fm = setSize(7.5, false);
            p.setPen(ink);
            p.drawText(QPointF(0, y + 8 * px + fm.ascent()),
                       tr("Units as on page 1. \"!\": the input was overloaded in this row."));
            footer();
            fm = setSize(8, false);
        }
    }
    p.end();
    return true;
}

void SplLogDialog::removeLog()
{
    const int row = list_->currentRow();
    if (row < 0 || row >= entries_.size())
        return;
    if (QMessageBox::question(this, windowTitle(), tr("Delete the log \"%1\"?").arg(list_->currentItem()->text().split(
                                                                                         QLatin1Char('\n')).first())) !=
        QMessageBox::Yes)
        return;
    QFile::remove(entries_[row].path);
    reloadList(QString());
}

}  // namespace ap::app
