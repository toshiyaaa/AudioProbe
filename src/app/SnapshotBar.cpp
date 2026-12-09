// SPDX-License-Identifier: GPL-3.0-only
#include "app/SnapshotBar.h"

#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QButtonGroup>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QVBoxLayout>

namespace ap::app {

namespace {
const char *kKeepId = "snapshot/keepId";
const char *kKeepMode = "snapshot/keepMode";

QString takenText(const Snapshot &s)
{
    return QLocale().toString(s.taken.toLocalTime(), QLocale::ShortFormat);
}

// What a snapshot holds, in words.
QString contentsText(const Snapshot &s)
{
    QStringList parts;
    if (!s.spectrum.isEmpty() || !s.reference.isEmpty())
        parts << SnapshotBar::tr("Spectrum");
    if (!s.magnitude.isEmpty())
        parts << SnapshotBar::tr("Transfer function");
    if (!s.readings.isEmpty())
        parts << SnapshotBar::tr("Sound level (%n meter(s))", nullptr, static_cast<int>(s.readings.size()));
    return parts.isEmpty() ? SnapshotBar::tr("Settings only") : parts.join(QStringLiteral(" · "));
}
}  // namespace

SnapshotBar::SnapshotBar(SnapshotStore *store, QWidget *parent) : QFrame(parent), store_(store)
{
    theme::card(this);
    // The button for the row of tabs.
    buttonRow_ = new QWidget(parent);
    {
        auto *h = new QHBoxLayout(buttonRow_);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(4);
        button_ = new QPushButton(buttonRow_);
        theme::secondary(button_);
        h->addWidget(button_);
        h->addWidget(new HelpButton(HelpTopic::Snapshot, buttonRow_));
        connect(button_, &QPushButton::clicked, this, &SnapshotBar::rebuildMenu);
    }

    // The bar shown while comparing.
    auto *h = new QHBoxLayout(this);
    h->setContentsMargins(12, 6, 8, 6);
    h->setSpacing(8);
    title_ = new QLabel(this);
    title_->setTextFormat(Qt::RichText);
    h->addWidget(title_);
    h->addSpacing(8);
    overlay_ = new QPushButton(this);
    difference_ = new QPushButton(this);
    ab_ = new QPushButton(this);
    modes_ = new QButtonGroup(this);
    modes_->setExclusive(true);
    int id = 0;
    for (QPushButton *b : {overlay_, difference_, ab_}) {
        theme::pill(b);
        b->setCheckable(true);
        modes_->addButton(b, id++);
        h->addWidget(b);
    }
    overlay_->setChecked(true);
    h->addWidget(new HelpButton(HelpTopic::SnapshotMode, this));
    abRow_ = new QWidget(this);
    {
        auto *a = new QHBoxLayout(abRow_);
        a->setContentsMargins(8, 0, 0, 0);
        a->setSpacing(4);
        aButton_ = new QPushButton(abRow_);
        bButton_ = new QPushButton(abRow_);
        auto *g = new QButtonGroup(this);
        g->setExclusive(true);
        for (QPushButton *b : {aButton_, bButton_}) {
            theme::pill(b);
            b->setCheckable(true);
            g->addButton(b);
            a->addWidget(b);
        }
        aButton_->setChecked(true);
        a->addWidget(new HelpButton(HelpTopic::SnapshotAB, abRow_));
        connect(bButton_, &QPushButton::toggled, this, [this](bool on) {
            showB_ = on;
            emitState();
        });
    }
    h->addWidget(abRow_);
    h->addStretch(1);
    restoreButton_ = new QPushButton(this);
    theme::secondary(restoreButton_);
    h->addWidget(restoreButton_);
    h->addWidget(new HelpButton(HelpTopic::SnapshotRestore, this));
    stopButton_ = new QPushButton(this);
    theme::secondary(stopButton_);
    h->addWidget(stopButton_);
    h->addWidget(new HelpButton(HelpTopic::SnapshotStop, this));

    connect(modes_, &QButtonGroup::idClicked, this, [this](int m) {
        mode_ = static_cast<CompareMode>(m);
        if (mode_ != CompareMode::AB && showB_) {
            const QSignalBlocker b(bButton_);
            aButton_->setChecked(true);
            showB_ = false;
        }
        emitState();
    });
    connect(restoreButton_, &QPushButton::clicked, this, [this] {
        if (comparing())
            emit restoreRequested(current_);
    });
    connect(stopButton_, &QPushButton::clicked, this, &SnapshotBar::stopCompare);
    connect(store_, &SnapshotStore::changed, this, &SnapshotBar::storeChanged);
    hide();
    retranslateUi();
}

void SnapshotBar::retranslateUi()
{
    button_->setText(tr("Snapshots"));
    theme::fitText(button_);
    overlay_->setText(tr("Overlay"));
    difference_->setText(tr("Difference"));
    ab_->setText(tr("A/B"));
    aButton_->setText(tr("A: live"));
    bButton_->setText(tr("B: snapshot"));
    restoreButton_->setText(tr("Restore its settings…"));
    stopButton_->setText(tr("End comparison"));
    for (QPushButton *b : {overlay_, difference_, ab_, aButton_, bButton_, restoreButton_, stopButton_})
        theme::fitText(b, 24);
    emitState();
}

void SnapshotBar::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QFrame::changeEvent(event);
}

void SnapshotBar::rebuildMenu()
{
    QMenu menu(this);
    QAction *take = menu.addAction(tr("＋ Take a snapshot now"));
    connect(take, &QAction::triggered, this, &SnapshotBar::takeRequested);
    menu.addSeparator();
    const auto &list = store_->snapshots();
    if (list.isEmpty()) {
        menu.addAction(tr("No snapshots yet"))->setEnabled(false);
    } else {
        menu.addSection(tr("Compare with"));
        // The newest first.
        for (qsizetype i = list.size() - 1; i >= 0; --i) {
            const Snapshot &s = list[i];
            QAction *a = menu.addAction(s.name + QStringLiteral("   ") + takenText(s));
            a->setCheckable(true);
            a->setChecked(s.id == current_.id);
            a->setToolTip(contentsText(s));
            const QString id = s.id;
            connect(a, &QAction::triggered, this, [this, id] { startCompare(id); });
        }
    }
    menu.addSeparator();
    QAction *stop = menu.addAction(tr("End comparison"));
    stop->setEnabled(comparing());
    connect(stop, &QAction::triggered, this, &SnapshotBar::stopCompare);
    QAction *manageAction = menu.addAction(tr("Manage snapshots…"));
    connect(manageAction, &QAction::triggered, this, &SnapshotBar::manage);
    menu.exec(button_->mapToGlobal(QPoint(0, button_->height())));
}

void SnapshotBar::startCompare(const QString &id)
{
    const Snapshot *s = store_->find(id);
    if (!s)
        return;
    current_ = *s;
    show();
    emitState();
}

void SnapshotBar::stopCompare()
{
    current_ = Snapshot();
    hide();
    emitState();
}

void SnapshotBar::storeChanged()
{
    if (!comparing())
        return;
    const Snapshot *s = store_->find(current_.id);
    if (!s) {
        stopCompare();  // deleted
        return;
    }
    current_ = *s;  // e.g. renamed
    emitState();
}

void SnapshotBar::emitState()
{
    abRow_->setVisible(mode_ == CompareMode::AB);
    if (comparing())
        title_->setText(tr("Comparing with <b>%1</b>  <span style=\"color:%2\">%3</span>")
                            .arg(current_.name.toHtmlEscaped(), theme::color::muted.name(), takenText(current_)));
    emit compareChanged(comparing() ? &current_ : nullptr, mode_, showB_ && mode_ == CompareMode::AB);
}

void SnapshotBar::keepThroughRebuild() const
{
    QSettings s;
    s.setValue(QLatin1String(kKeepId), current_.id);
    s.setValue(QLatin1String(kKeepMode), static_cast<int>(mode_));
}

void SnapshotBar::restoreAfterRebuild()
{
    QSettings s;
    const QString id = s.value(QLatin1String(kKeepId)).toString();
    const int mode = s.value(QLatin1String(kKeepMode), 0).toInt();
    s.remove(QLatin1String(kKeepId));
    s.remove(QLatin1String(kKeepMode));
    if (id.isEmpty() || !store_->find(id))
        return;
    mode_ = static_cast<CompareMode>(std::clamp(mode, 0, 2));
    if (QAbstractButton *b = modes_->button(static_cast<int>(mode_)))
        b->setChecked(true);
    startCompare(id);
}

void SnapshotBar::manage()
{
    QDialog dlg(window());
    dlg.setWindowTitle(tr("Snapshots"));
    auto *v = new QVBoxLayout(&dlg);
    auto *top = new QHBoxLayout;
    auto *intro = new QLabel(tr("Snapshots kept on this computer. Each holds the measurement settings and the results "
                                "of one moment."),
                             &dlg);
    intro->setWordWrap(true);
    top->addWidget(intro, 1);
    top->addWidget(new HelpButton(HelpTopic::SnapshotManage, &dlg), 0, Qt::AlignTop);
    v->addLayout(top);
    auto *list = new QListWidget(&dlg);
    v->addWidget(list, 1);
    auto fill = [&] {
        const QString keep = list->currentItem() ? list->currentItem()->data(Qt::UserRole).toString() : QString();
        list->clear();
        const auto &all = store_->snapshots();
        for (qsizetype i = all.size() - 1; i >= 0; --i) {
            const Snapshot &s = all[i];
            auto *item = new QListWidgetItem(s.name + QStringLiteral("    ") + takenText(s) + QStringLiteral("\n") +
                                             contentsText(s));
            item->setData(Qt::UserRole, s.id);
            list->addItem(item);
            if (s.id == keep)
                list->setCurrentItem(item);
        }
        if (!list->currentItem() && list->count())
            list->setCurrentRow(0);
    };
    fill();
    auto *buttons = new QHBoxLayout;
    auto make = [&](const QString &text) {
        auto *b = new QPushButton(text, &dlg);
        theme::secondary(b);
        theme::fitText(b, 24);
        buttons->addWidget(b);
        return b;
    };
    QPushButton *compare = make(tr("Compare"));
    QPushButton *rename = make(tr("Rename…"));
    QPushButton *remove = make(tr("Delete"));
    QPushButton *restore = make(tr("Restore its settings…"));
    buttons->addStretch(1);
    QPushButton *close = make(tr("Close"));
    v->addLayout(buttons);
    auto selected = [&]() -> QString { return list->currentItem() ? list->currentItem()->data(Qt::UserRole).toString() : QString(); };
    auto enable = [&] {
        const bool on = !selected().isEmpty();
        for (QPushButton *b : {compare, rename, remove, restore})
            b->setEnabled(on);
    };
    enable();
    connect(list, &QListWidget::currentItemChanged, &dlg, enable);
    connect(compare, &QPushButton::clicked, &dlg, [&] {
        startCompare(selected());
        dlg.accept();
    });
    connect(list, &QListWidget::itemDoubleClicked, &dlg, [&] {
        startCompare(selected());
        dlg.accept();
    });
    connect(rename, &QPushButton::clicked, &dlg, [&] {
        const Snapshot *s = store_->find(selected());
        if (!s)
            return;
        bool ok = false;
        const QString name = QInputDialog::getText(&dlg, tr("Rename snapshot"), tr("Name:"), QLineEdit::Normal, s->name, &ok);
        if (ok && !name.trimmed().isEmpty()) {
            store_->rename(s->id, name);
            fill();
        }
    });
    connect(remove, &QPushButton::clicked, &dlg, [&] {
        const Snapshot *s = store_->find(selected());
        if (!s)
            return;
        if (QMessageBox::question(&dlg, tr("Delete snapshot"), tr("Delete \"%1\"? This cannot be undone.").arg(s->name)) !=
            QMessageBox::Yes)
            return;
        store_->remove(s->id);
        fill();
        enable();
    });
    connect(restore, &QPushButton::clicked, &dlg, [&] {
        const Snapshot *s = store_->find(selected());
        if (!s)
            return;
        const Snapshot copy = *s;
        dlg.accept();
        emit restoreRequested(copy);
    });
    connect(close, &QPushButton::clicked, &dlg, &QDialog::reject);
    dlg.resize(560, 420);
    dlg.exec();
}

}  // namespace ap::app
