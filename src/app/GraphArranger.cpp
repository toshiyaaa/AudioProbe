// SPDX-License-Identifier: GPL-3.0-only
#include "app/GraphArranger.h"

#include "app/GraphWindow.h"
#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSettings>
#include <QSplitter>
#include <QVBoxLayout>

namespace ap::app {

GraphArranger::GraphArranger(QSplitter *splitter, const QString &settingsKey, QList<Graph> graphs,
                             std::function<QString(const QString &)> title, bool keepSizes, QObject *parent)
    : QObject(parent), splitter_(splitter), key_(settingsKey), graphs_(std::move(graphs)), title_(std::move(title)),
      keepSizes_(keepSizes)
{
    if (keepSizes_)
        connect(splitter_, &QSplitter::splitterMoved, this, [this] { saveSizes(); });
}

QStringList GraphArranger::currentOrder() const
{
    QList<std::pair<int, QString>> at;
    for (const Graph &g : graphs_)
        at.append({splitter_->indexOf(g.window->graph()), g.id});
    std::sort(at.begin(), at.end());
    QStringList ids;
    for (const auto &p : at)
        ids << p.second;
    return ids;
}

void GraphArranger::applyOrder(const QStringList &ids)
{
    // Only while every graph is in its place (not in a window, not lent).
    for (const Graph &g : graphs_)
        if (splitter_->indexOf(g.window->graph()) < 0)
            return;
    // The positions the graphs hold now, refilled in the new order (other
    // widgets of the splitter keep theirs).
    QList<int> places;
    for (const Graph &g : graphs_)
        places << splitter_->indexOf(g.window->graph());
    std::sort(places.begin(), places.end());
    QStringList order = ids;
    for (const Graph &g : graphs_)
        if (!order.contains(g.id))
            order << g.id;
    int k = 0;
    for (const QString &id : order) {
        for (const Graph &g : graphs_)
            if (g.id == id && k < places.size())
                splitter_->insertWidget(places[k++], g.window->graph());
    }
}

void GraphArranger::restore()
{
    QSettings s;
    const QStringList order = s.value(key_ + QStringLiteral("/order")).toStringList();
    if (!order.isEmpty()) {
        applyOrder(order);
        emit orderChanged();
    }
    if (keepSizes_) {
        const QByteArray state = s.value(key_ + QStringLiteral("/sizes")).toByteArray();
        if (!state.isEmpty())
            splitter_->restoreState(state);
    }
}

void GraphArranger::saveSizes() const
{
    QSettings().setValue(key_ + QStringLiteral("/sizes"), splitter_->saveState());
}

void GraphArranger::openDialog(QWidget *parent)
{
    // Graphs in a window of their own come back first, so that all can be moved.
    for (const Graph &g : graphs_)
        if (g.window->isDetached())
            g.window->attach();

    QDialog dlg(parent);
    dlg.setWindowTitle(tr("Order of the graphs"));
    auto *v = new QVBoxLayout(&dlg);
    auto *top = new QHBoxLayout;
    auto *intro = new QLabel(tr("The graphs of this screen from top to bottom. Choose one and move it up or down.<br>"
                                "Sizes: drag the border between two graphs (AudioProbe keeps them). Shown or not: "
                                "the buttons above the graphs."),
                             &dlg);
    intro->setWordWrap(true);
    intro->setTextFormat(Qt::RichText);
    top->addWidget(intro, 1);
    top->addWidget(new HelpButton(HelpTopic::ArrangeGraphs, &dlg), 0, Qt::AlignTop);
    v->addLayout(top);
    auto *row = new QHBoxLayout;
    auto *list = new QListWidget(&dlg);
    auto fill = [&](const QStringList &ids) {
        list->clear();
        for (const QString &id : ids) {
            auto *item = new QListWidgetItem(title_(id));
            item->setData(Qt::UserRole, id);
            list->addItem(item);
        }
    };
    fill(currentOrder());
    list->setCurrentRow(0);
    row->addWidget(list, 1);
    auto *buttons = new QVBoxLayout;
    auto make = [&](const QString &text) {
        auto *b = new QPushButton(text, &dlg);
        theme::secondary(b);
        theme::fitText(b, 24);
        buttons->addWidget(b);
        return b;
    };
    QPushButton *up = make(tr("▲ Up"));
    QPushButton *down = make(tr("▼ Down"));
    buttons->addSpacing(12);
    QPushButton *reset = make(tr("Default order"));
    buttons->addStretch(1);
    row->addLayout(buttons);
    v->addLayout(row, 1);
    auto move = [&](int by) {
        const int r = list->currentRow();
        const int to = r + by;
        if (r < 0 || to < 0 || to >= list->count())
            return;
        QListWidgetItem *item = list->takeItem(r);
        list->insertItem(to, item);
        list->setCurrentRow(to);
    };
    connect(up, &QPushButton::clicked, &dlg, [&] { move(-1); });
    connect(down, &QPushButton::clicked, &dlg, [&] { move(1); });
    connect(reset, &QPushButton::clicked, &dlg, [&] {
        QStringList ids;
        for (const Graph &g : graphs_)
            ids << g.id;
        fill(ids);
        list->setCurrentRow(0);
    });
    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    box->button(QDialogButtonBox::Ok)->setText(tr("OK"));
    box->button(QDialogButtonBox::Cancel)->setText(tr("Cancel"));
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    v->addWidget(box);
    dlg.resize(460, 360);
    if (dlg.exec() != QDialog::Accepted)
        return;
    QStringList ids;
    for (int i = 0; i < list->count(); ++i)
        ids << list->item(i)->data(Qt::UserRole).toString();
    const QList<int> sizes = splitter_->sizes();
    // The sizes go with the graphs.
    QHash<QString, int> sizeOf;
    for (const Graph &g : graphs_) {
        const int i = splitter_->indexOf(g.window->graph());
        if (i >= 0 && i < sizes.size())
            sizeOf[g.id] = sizes[i];
    }
    applyOrder(ids);
    QList<int> after = splitter_->sizes();
    for (const Graph &g : graphs_) {
        const int i = splitter_->indexOf(g.window->graph());
        if (i >= 0 && i < after.size() && sizeOf.contains(g.id))
            after[i] = sizeOf[g.id];
    }
    splitter_->setSizes(after);
    QSettings().setValue(key_ + QStringLiteral("/order"), ids);
    if (keepSizes_)
        saveSizes();
    emit orderChanged();
}

}  // namespace ap::app
