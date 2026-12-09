// SPDX-License-Identifier: GPL-3.0-only
#include "app/CustomPanel.h"

#include "app/GraphWindow.h"
#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QComboBox>
#include <QEvent>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {
constexpr int kColumns = 12;
constexpr int kRowHeight = 44;
constexpr int kGap = 8;
constexpr int kMinW = 2, kMinH = 3;
const char *kLayoutsKey = "custom/layouts";
const char *kCurrentKey = "custom/current";
}  // namespace

QString CustomPanel::instrumentTitle(const QString &id)
{
    if (id == QLatin1String("rta.level"))
        return tr("Spectrum: level");
    if (id == QLatin1String("rta.reference"))
        return tr("Spectrum: reference");
    if (id == QLatin1String("rta.spectrogram"))
        return tr("Spectrogram");
    if (id == QLatin1String("transfer.magnitude"))
        return tr("Transfer function: magnitude");
    if (id == QLatin1String("transfer.phase"))
        return tr("Transfer function: phase");
    if (id == QLatin1String("transfer.coherence"))
        return tr("Transfer function: coherence");
    if (id == QLatin1String("transfer.impulse"))
        return tr("Transfer function: impulse response");
    if (id == QLatin1String("transfer.rta"))
        return tr("Transfer function: spectrum");
    if (id == QLatin1String("spl.meters"))
        return tr("SPL: meters");
    if (id == QLatin1String("spl.graphs"))
        return tr("SPL: level over time and bands");
    return id;
}

CustomPanel::CustomPanel(QWidget *parent) : QWidget(parent)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(8);
    auto *bar = new QHBoxLayout;
    bar->setSpacing(6);
    layoutLabel_ = new QLabel(this);
    layoutCombo_ = new QComboBox(this);
    layoutCombo_->setMinimumWidth(200);
    bar->addWidget(inlineField(this, layoutLabel_, new HelpButton(HelpTopic::CustomLayout, this), layoutCombo_));
    bar->addSpacing(8);
    addButton_ = new QPushButton(this);
    theme::secondary(addButton_);
    bar->addWidget(addButton_);
    bar->addWidget(new HelpButton(HelpTopic::CustomAdd, this));
    bar->addStretch(1);
    saveAsButton_ = new QPushButton(this);
    theme::secondary(saveAsButton_);
    bar->addWidget(saveAsButton_);
    bar->addWidget(new HelpButton(HelpTopic::CustomSaveAs, this));
    deleteButton_ = new QPushButton(this);
    theme::secondary(deleteButton_);
    bar->addWidget(deleteButton_);
    bar->addWidget(new HelpButton(HelpTopic::CustomDelete, this));
    v->addLayout(bar);

    scroll_ = new QScrollArea(this);
    scroll_->setFrameShape(QFrame::NoFrame);
    scroll_->setWidgetResizable(false);
    scroll_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    canvas_ = new QWidget;
    scroll_->setWidget(canvas_);
    scroll_->viewport()->installEventFilter(this);
    empty_ = new QLabel(canvas_);
    empty_->setAlignment(Qt::AlignCenter);
    empty_->setWordWrap(true);
    theme::caption(empty_);
    v->addWidget(scroll_, 1);

    connect(layoutCombo_, &QComboBox::activated, this, [this](int i) { showLayout(layoutCombo_->itemText(i)); });
    connect(addButton_, &QPushButton::clicked, this, &CustomPanel::openAddMenu);
    connect(saveAsButton_, &QPushButton::clicked, this, &CustomPanel::saveAs);
    connect(deleteButton_, &QPushButton::clicked, this, &CustomPanel::deleteLayout);
    retranslateUi();
}

CustomPanel::~CustomPanel() = default;  // the owner gives the graphs back first (deactivate)

void CustomPanel::retranslateUi()
{
    layoutLabel_->setText(tr("Layout"));
    addButton_->setText(tr("＋ Add"));
    saveAsButton_->setText(tr("Save as…"));
    deleteButton_->setText(tr("Delete layout"));
    for (QPushButton *b : {addButton_, saveAsButton_, deleteButton_})
        theme::fitText(b, 24);
    empty_->setText(tr("Put graphs and meters of different measurements side by side: press ＋ Add.\n"
                       "Drag a tile's title to move it, its corner to resize it."));
    for (Tile &t : tiles_) {
        if (t.title)
            t.title->setText(instrumentTitle(t.id));
    }
    if (active_)
        lendAll();  // the notes again
}

void CustomPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

void CustomPanel::setInstruments(const QList<Instrument> &instruments)
{
    instruments_ = instruments;
    loadLayouts();
    rebuildTiles();
}

GraphWindow *CustomPanel::windowFor(const QString &id) const
{
    for (const Instrument &i : instruments_)
        if (i.id == id)
            return i.window;
    return nullptr;
}

// ------------------------------------------------------------- layouts

void CustomPanel::loadLayouts()
{
    layouts_.clear();
    QSettings s;
    const QJsonArray all = QJsonDocument::fromJson(s.value(QLatin1String(kLayoutsKey)).toString().toUtf8()).array();
    for (const QJsonValue &lv : all) {
        const QJsonObject lo = lv.toObject();
        QList<std::pair<QString, QRect>> tiles;
        for (const QJsonValue &tv : lo.value(QStringLiteral("tiles")).toArray()) {
            const QJsonArray a = tv.toArray();
            if (a.size() != 5)
                continue;
            QRect r(a[1].toInt(), a[2].toInt(), a[3].toInt(), a[4].toInt());
            r.setWidth(std::clamp(r.width(), kMinW, kColumns));
            r.setHeight(std::max(r.height(), kMinH));
            r.moveLeft(std::clamp(r.x(), 0, kColumns - r.width()));
            r.moveTop(std::max(0, r.y()));
            tiles.append({a[0].toString(), r});
        }
        const QString name = lo.value(QStringLiteral("name")).toString();
        if (!name.isEmpty())
            layouts_.append({name, tiles});
    }
    if (layouts_.isEmpty()) {
        // A first layout: spectrum and meters above, transfer function and the level over time below.
        layouts_.append({tr("Standard"),
                         {{QStringLiteral("rta.level"), QRect(0, 0, 6, 7)},
                          {QStringLiteral("transfer.magnitude"), QRect(6, 0, 6, 7)},
                          {QStringLiteral("spl.meters"), QRect(0, 7, 4, 9)},
                          {QStringLiteral("spl.graphs"), QRect(4, 7, 8, 9)}}});
    }
    current_ = s.value(QLatin1String(kCurrentKey)).toString();
    if (std::none_of(layouts_.begin(), layouts_.end(), [&](const auto &l) { return l.first == current_; }))
        current_ = layouts_.first().first;
    layoutCombo_->clear();
    for (const auto &l : layouts_)
        layoutCombo_->addItem(l.first);
    layoutCombo_->setCurrentText(current_);
    deleteButton_->setEnabled(layouts_.size() > 1);
}

void CustomPanel::saveLayouts() const
{
    QJsonArray all;
    for (const auto &l : layouts_) {
        QJsonArray tiles;
        for (const auto &t : l.second)
            tiles.append(QJsonArray{t.first, t.second.x(), t.second.y(), t.second.width(), t.second.height()});
        all.append(QJsonObject{{QStringLiteral("name"), l.first}, {QStringLiteral("tiles"), tiles}});
    }
    QSettings s;
    s.setValue(QLatin1String(kLayoutsKey), QString::fromUtf8(QJsonDocument(all).toJson(QJsonDocument::Compact)));
    s.setValue(QLatin1String(kCurrentKey), current_);
}

void CustomPanel::storeCurrent()
{
    for (auto &l : layouts_)
        if (l.first == current_) {
            l.second.clear();
            for (const Tile &t : tiles_)
                l.second.append({t.id, t.cells});
        }
    saveLayouts();
}

void CustomPanel::showLayout(const QString &name)
{
    if (name == current_)
        return;
    current_ = name;
    saveLayouts();
    rebuildTiles();
}

void CustomPanel::saveAs()
{
    bool ok = false;
    const QString name =
        QInputDialog::getText(this, tr("Save the layout as"), tr("Name:"), QLineEdit::Normal, current_, &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    QList<std::pair<QString, QRect>> tiles;
    for (const Tile &t : tiles_)
        tiles.append({t.id, t.cells});
    bool replaced = false;
    for (auto &l : layouts_)
        if (l.first == name) {
            if (QMessageBox::question(this, tr("Save the layout as"),
                                      tr("A layout named \"%1\" exists. Replace it?").arg(name)) != QMessageBox::Yes)
                return;
            l.second = tiles;
            replaced = true;
        }
    if (!replaced)
        layouts_.append({name, tiles});
    current_ = name;
    saveLayouts();
    layoutCombo_->clear();
    for (const auto &l : layouts_)
        layoutCombo_->addItem(l.first);
    layoutCombo_->setCurrentText(current_);
    deleteButton_->setEnabled(layouts_.size() > 1);
}

void CustomPanel::deleteLayout()
{
    if (layouts_.size() <= 1)
        return;
    if (QMessageBox::question(this, tr("Delete layout"), tr("Delete the layout \"%1\"?").arg(current_)) !=
        QMessageBox::Yes)
        return;
    layouts_.removeIf([&](const auto &l) { return l.first == current_; });
    current_ = layouts_.first().first;
    saveLayouts();
    layoutCombo_->clear();
    for (const auto &l : layouts_)
        layoutCombo_->addItem(l.first);
    layoutCombo_->setCurrentText(current_);
    deleteButton_->setEnabled(layouts_.size() > 1);
    rebuildTiles();
}

// --------------------------------------------------------------- tiles

void CustomPanel::rebuildTiles()
{
    const bool wasActive = active_;
    takeBackAll();
    for (Tile &t : tiles_)
        if (t.frame)
            t.frame->deleteLater();
    tiles_.clear();
    QList<std::pair<QString, QRect>> layout;
    for (const auto &l : layouts_)
        if (l.first == current_)
            layout = l.second;
    for (const auto &e : layout) {
        if (!windowFor(e.first))
            continue;  // not offered (any more)
        Tile t;
        t.id = e.first;
        t.cells = e.second;
        auto *frame = new QFrame(canvas_);
        theme::card(frame);
        auto *fv = new QVBoxLayout(frame);
        fv->setContentsMargins(6, 4, 6, 6);
        fv->setSpacing(2);
        auto *header = new QWidget(frame);
        header->setCursor(Qt::OpenHandCursor);
        auto *hh = new QHBoxLayout(header);
        hh->setContentsMargins(4, 0, 0, 0);
        hh->setSpacing(4);
        auto *title = new QLabel(instrumentTitle(t.id), header);
        theme::caption(title);
        hh->addWidget(title, 1);
        hh->addWidget(new HelpButton(HelpTopic::CustomTile, header));
        auto *close = new QToolButton(header);
        theme::iconButton(close);
        close->setText(QStringLiteral("×"));
        close->setToolTip(tr("Take this tile off the layout"));
        hh->addWidget(close);
        fv->addWidget(header);
        auto *body = new QWidget(frame);
        auto *bl = new QVBoxLayout(body);
        bl->setContentsMargins(0, 0, 0, 0);
        auto *note = new QLabel(body);
        note->setWordWrap(true);
        note->setAlignment(Qt::AlignCenter);
        theme::caption(note);
        bl->addWidget(note);
        fv->addWidget(body, 1);
        auto *grip = new QLabel(QStringLiteral("◢"), frame);
        grip->setCursor(Qt::SizeFDiagCursor);
        grip->setToolTip(tr("Drag to resize the tile"));
        theme::caption(grip);
        grip->adjustSize();
        header->installEventFilter(this);
        grip->installEventFilter(this);
        t.frame = frame;
        t.header = header;
        t.grip = grip;
        t.title = title;
        t.note = note;
        t.body = body;
        tiles_.append(t);
        const QString id = t.id;
        connect(close, &QToolButton::clicked, this, [this, id] {
            for (int i = 0; i < tiles_.size(); ++i)
                if (tiles_[i].id == id) {
                    removeTile(i);
                    return;
                }
        });
        frame->show();
    }
    placeTiles();
    if (wasActive) {
        active_ = true;
        lendAll();
        growToMinimum();
        placeTiles();
    }
}

void CustomPanel::lendAll()
{
    for (Tile &t : tiles_) {
        GraphWindow *w = windowFor(t.id);
        if (!t.lent && w && t.body)
            t.lent = w->lend(t.body);
        // The least height the tile needs for what it holds.
        if (t.frame)
            t.minRows = std::max(kMinH, static_cast<int>(std::ceil((t.frame->minimumSizeHint().height() + kGap) /
                                                                   double(kRowHeight))));
        if (t.note) {
            t.note->setVisible(!t.lent);
            t.note->setText(w && w->isDetached() ? tr("This graph is shown in a window of its own. Close that "
                                                      "window, then open this screen again.")
                                                 : tr("Not available."));
        }
    }
}

void CustomPanel::takeBackAll()
{
    for (Tile &t : tiles_) {
        if (!t.lent)
            continue;
        if (GraphWindow *w = windowFor(t.id))
            w->takeBack();
        t.lent = false;
    }
}

void CustomPanel::activate()
{
    if (active_)
        return;
    active_ = true;
    lendAll();
    growToMinimum();
    placeTiles();
}

void CustomPanel::growToMinimum()
{
    // A tile lower than its content needs grows if there is room below it.
    bool changed = false;
    for (int i = 0; i < tiles_.size(); ++i) {
        QRect r = tiles_[i].cells;
        while (r.height() < tiles_[i].minRows) {
            QRect taller = r;
            taller.setHeight(r.height() + 1);
            if (!fits(taller, i))
                break;
            r = taller;
        }
        if (r != tiles_[i].cells) {
            tiles_[i].cells = r;
            changed = true;
        }
    }
    if (changed)
        storeCurrent();
}

void CustomPanel::deactivate()
{
    if (!active_)
        return;
    takeBackAll();
    active_ = false;
}

QRect CustomPanel::cellRect(const QRect &cells) const
{
    const double cw = (canvas_->width() - kGap) / double(kColumns);
    const int x = kGap + static_cast<int>(std::lround(cells.x() * cw));
    const int right = kGap + static_cast<int>(std::lround((cells.x() + cells.width()) * cw)) - kGap;
    return QRect(x, kGap + cells.y() * kRowHeight, right - x, cells.height() * kRowHeight - kGap);
}

void CustomPanel::placeTiles()
{
    const int width = scroll_->viewport()->width();
    int rows = 0;
    for (const Tile &t : tiles_)
        rows = std::max(rows, t.cells.y() + t.cells.height());
    // Room below the last tile, to drag tiles there.
    const int height = std::max(scroll_->viewport()->height(), (rows + 2) * kRowHeight + kGap);
    canvas_->resize(width, height);
    for (const Tile &t : tiles_) {
        if (!t.frame)
            continue;
        const QRect r = cellRect(t.cells);
        t.frame->setGeometry(r);
        if (t.grip)
            t.grip->move(r.width() - t.grip->width() - 3, r.height() - t.grip->height() - 1);
        if (t.grip)
            t.grip->raise();
    }
    empty_->setGeometry(0, 0, width, std::min(height, 200));
    empty_->setVisible(tiles_.isEmpty());
}

void CustomPanel::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    QTimer::singleShot(0, this, &CustomPanel::placeTiles);
}

bool CustomPanel::fits(const QRect &cells, int except) const
{
    if (cells.x() < 0 || cells.y() < 0 || cells.x() + cells.width() > kColumns || cells.width() < kMinW ||
        cells.height() < kMinH)
        return false;
    for (int i = 0; i < tiles_.size(); ++i)
        if (i != except && tiles_[i].cells.intersects(cells))
            return false;
    return true;
}

QRect CustomPanel::freeSpot(int w, int h) const
{
    for (int y = 0;; ++y)
        for (int x = 0; x + w <= kColumns; ++x) {
            const QRect r(x, y, w, h);
            if (fits(r, -1))
                return r;
        }
}

void CustomPanel::addInstrument(const QString &id)
{
    for (const Tile &t : tiles_)
        if (t.id == id)
            return;
    for (auto &l : layouts_)
        if (l.first == current_) {
            QList<std::pair<QString, QRect>> keep;
            for (const Tile &t : tiles_)
                keep.append({t.id, t.cells});
            keep.append({id, freeSpot(6, 6)});
            l.second = keep;
        }
    saveLayouts();
    rebuildTiles();
}

void CustomPanel::removeTile(int index)
{
    if (index < 0 || index >= tiles_.size())
        return;
    Tile t = tiles_.takeAt(index);
    if (t.lent)
        if (GraphWindow *w = windowFor(t.id))
            w->takeBack();
    if (t.frame)
        t.frame->deleteLater();
    storeCurrent();
    placeTiles();
}

void CustomPanel::openAddMenu()
{
    QMenu menu(this);
    for (const Instrument &i : instruments_) {
        QAction *a = menu.addAction(instrumentTitle(i.id));
        const bool placed = std::any_of(tiles_.begin(), tiles_.end(), [&](const Tile &t) { return t.id == i.id; });
        a->setEnabled(!placed);
        const QString id = i.id;
        connect(a, &QAction::triggered, this, [this, id] { addInstrument(id); });
    }
    menu.exec(addButton_->mapToGlobal(QPoint(0, addButton_->height())));
}

bool CustomPanel::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == scroll_->viewport() && event->type() == QEvent::Resize) {
        QTimer::singleShot(0, this, &CustomPanel::placeTiles);
        return false;
    }
    int index = -1;
    bool grip = false;
    for (int i = 0; i < tiles_.size(); ++i) {
        if (watched == tiles_[i].header)
            index = i;
        else if (watched == tiles_[i].grip) {
            index = i;
            grip = true;
        }
    }
    if (index < 0)
        return QWidget::eventFilter(watched, event);
    auto *me = static_cast<QMouseEvent *>(event);
    switch (event->type()) {
    case QEvent::MouseButtonPress:
        if (me->button() != Qt::LeftButton)
            break;
        dragTile_ = index;
        resizing_ = grip;
        dragStart_ = me->globalPosition().toPoint();
        dragFrom_ = tiles_[index].cells;
        if (!grip)
            tiles_[index].header->setCursor(Qt::ClosedHandCursor);
        tiles_[index].frame->raise();
        return true;
    case QEvent::MouseMove: {
        if (dragTile_ != index)
            break;
        const QPoint d = me->globalPosition().toPoint() - dragStart_;
        const double cw = (canvas_->width() - kGap) / double(kColumns);
        const int dx = static_cast<int>(std::lround(d.x() / cw));
        const int dy = static_cast<int>(std::lround(d.y() / double(kRowHeight)));
        QRect want = dragFrom_;
        if (resizing_) {
            want.setWidth(std::clamp(dragFrom_.width() + dx, kMinW, kColumns - dragFrom_.x()));
            want.setHeight(std::max(tiles_[index].minRows, dragFrom_.height() + dy));
        } else {
            want.moveLeft(std::clamp(dragFrom_.x() + dx, 0, kColumns - dragFrom_.width()));
            want.moveTop(std::max(0, dragFrom_.y() + dy));
        }
        // Tiles never overlap: a place that is taken is not used.
        if (want != tiles_[index].cells && fits(want, index)) {
            tiles_[index].cells = want;
            placeTiles();
        }
        return true;
    }
    case QEvent::MouseButtonRelease:
        if (dragTile_ != index)
            break;
        dragTile_ = -1;
        if (!grip)
            tiles_[index].header->setCursor(Qt::OpenHandCursor);
        if (tiles_[index].cells != dragFrom_)
            storeCurrent();
        return true;
    default:
        break;
    }
    return QWidget::eventFilter(watched, event);
}

}  // namespace ap::app
