// SPDX-License-Identifier: GPL-3.0-only
#include "app/GraphWindow.h"

#include "app/GraphIcons.h"
#include "app/Theme.h"

#include <QCloseEvent>
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QSplitter>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>

namespace ap::app {

GraphWindow::GraphWindow(QWidget *graph, QSplitter *home) : QObject(graph), graph_(graph), home_(home)
{
    button_ = new QToolButton(graph);
    theme::iconButton(button_);
    button_->setIcon(graphIcon(GraphIcon::Window));
    connect(button_, &QToolButton::clicked, this, [this] { isDetached() ? attach() : detach(); });
    graph->installEventFilter(this);  // language changes
    retranslate();
}

GraphWindow::~GraphWindow()
{
    if (window_)
        window_->deleteLater();
}

QWidget *graphCorner(QWidget *parent, std::initializer_list<QWidget *> widgets)
{
    auto *w = new QWidget(parent);
    auto *h = new QHBoxLayout(w);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(4);
    bool first = true;
    for (QWidget *x : widgets) {
        if (!x)
            continue;
        if (!first)
            h->addSpacing(4);
        first = false;
        x->setParent(w);
        h->addWidget(x, 0, Qt::AlignVCenter);
    }
    w->adjustSize();
    return w;
}

QWidget *GraphWindow::corner(QWidget *help, QWidget *zoomButtons)
{
    return graphCorner(graph_, {help, zoomButtons, button_});
}

void GraphWindow::setTitle(const QString &title)
{
    title_ = title;
    if (window_)
        window_->setWindowTitle(QStringLiteral("AudioProbe – ") + title_);
}

void GraphWindow::retranslate()
{
    // In its own window the button is hidden: closing the window puts the graph back.
    button_->setVisible(!isDetached() && !lent_);
    button_->setToolTip(tr("Shows the graph in a window of its own, to see it large or on another screen. Close "
                           "that window to put the graph back."));
    if (backButton_)
        backButton_->setText(tr("Put it back here"));
    if (placeholder_)
        if (auto *l = placeholder_->findChild<QLabel *>())
            l->setText(tr("This graph is shown in a window of its own."));
}

void GraphWindow::setShown(bool shown)
{
    if (lent_) {
        if (lentPlace_)
            lentPlace_->setVisible(shown);
        return;
    }
    if (isDetached()) {
        if (placeholder_)
            placeholder_->setVisible(shown);
    } else {
        graph_->setVisible(shown);
    }
}

void GraphWindow::detach()
{
    if (isDetached() || lent_)
        return;
    const int index = home_->indexOf(graph_);
    if (index < 0)
        return;
    sizes_ = home_->sizes();

    // The place in the main window: a note and a button to bring the graph back.
    auto *place = new QWidget;
    auto *pl = new QHBoxLayout(place);
    pl->setContentsMargins(12, 8, 12, 8);
    auto *label = new QLabel(place);
    theme::caption(label);
    backButton_ = new QPushButton(place);
    theme::secondary(backButton_);
    connect(backButton_, &QPushButton::clicked, this, &GraphWindow::attach);
    pl->addWidget(label);
    pl->addWidget(backButton_);
    pl->addStretch(1);
    place->setVisible(graph_->isVisibleTo(home_));
    home_->insertWidget(index, place);
    placeholder_ = place;

    // The window: owned by the main window, so it closes with it.
    auto *win = new QWidget(home_->window(), Qt::Window);
    win->setAttribute(Qt::WA_DeleteOnClose, false);
    auto *wl = new QVBoxLayout(win);
    wl->setContentsMargins(12, 12, 12, 12);
    wl->addWidget(graph_);
    graph_->setVisible(true);
    win->resize(std::max(900, graph_->width()), std::max(520, graph_->height() * 2));
    win->installEventFilter(this);
    window_ = win;
    setTitle(title_);
    retranslate();
    win->show();
    win->raise();
    emit detachedChanged(true);
    emit placeChanged();
}

void GraphWindow::attach()
{
    if (!isDetached())
        return;
    QWidget *win = window_;
    window_ = nullptr;
    const int index = placeholder_ ? home_->indexOf(placeholder_) : home_->count();
    const bool shown = placeholder_ ? placeholder_->isVisibleTo(home_) : true;
    home_->insertWidget(index, graph_);
    graph_->setVisible(shown);
    if (placeholder_) {
        placeholder_->hide();
        placeholder_->setParent(nullptr);
        placeholder_->deleteLater();
    }
    placeholder_ = nullptr;
    backButton_ = nullptr;
    if (!sizes_.isEmpty())
        home_->setSizes(sizes_);
    win->removeEventFilter(this);
    win->hide();
    win->deleteLater();
    retranslate();
    emit detachedChanged(false);
    emit placeChanged();
}

bool GraphWindow::lend(QWidget *into)
{
    if (lent_ || isDetached() || !into || !into->layout())
        return false;
    const int index = home_->indexOf(graph_);
    if (index < 0)
        return false;
    lentSizes_ = home_->sizes();
    auto *place = new QWidget;
    place->setVisible(graph_->isVisibleTo(home_));
    home_->insertWidget(index, place);
    lentPlace_ = place;
    into->layout()->addWidget(graph_);
    graph_->setVisible(true);
    button_->hide();  // a window from the custom screen: not offered
    lent_ = true;
    emit placeChanged();
    return true;
}

void GraphWindow::takeBack()
{
    if (!lent_)
        return;
    lent_ = false;
    const int index = lentPlace_ ? home_->indexOf(lentPlace_) : home_->count();
    const bool shown = lentPlace_ ? lentPlace_->isVisibleTo(home_) : true;
    home_->insertWidget(std::max(0, index), graph_);
    graph_->setVisible(shown);
    if (lentPlace_) {
        lentPlace_->hide();
        lentPlace_->setParent(nullptr);
        lentPlace_->deleteLater();
    }
    lentPlace_ = nullptr;
    if (!lentSizes_.isEmpty())
        home_->setSizes(lentSizes_);
    retranslate();  // the window button again
    emit placeChanged();
}

bool GraphWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == window_ && event->type() == QEvent::Close) {
        attach();  // closing the window puts the graph back
        return true;
    }
    if (watched == graph_ && event->type() == QEvent::LanguageChange)
        retranslate();
    return QObject::eventFilter(watched, event);
}

}  // namespace ap::app
