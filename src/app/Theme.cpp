// SPDX-License-Identifier: GPL-3.0-only
#include "app/Theme.h"

#include <QAbstractButton>
#include <QFontMetrics>
#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QPalette>
#include <QScreen>

#include <algorithm>
#include <QStyle>
#include <QStyleFactory>
#include <QStyleHints>

namespace ap::app::theme {
namespace {
QString hex(const QColor &c)
{
    return c.name(QColor::HexRgb);
}

QString styleSheet()
{
    using namespace color;
    QString s = QStringLiteral(R"(
QWidget { color: %TEXT%; }
QMainWindow, QDialog, QWizard, QWizardPage { background: %WINDOW%; }
QToolTip { background: %FIELD%; color: %TEXT%; border: 1px solid %BORDER%; border-radius: 6px; padding: 4px 8px; }

/* Cards */
QFrame[card="true"] { background: %CARD%; border: 1px solid %BORDER%; border-radius: 14px; }
QLabel[sectionTitle="true"] { color: %TEXT%; font-weight: 600; }
QLabel[caption="true"] { color: %MUTED%; }
QLabel[alert="true"] { color: %STOP%; font-weight: 600; }
QFrame#header { background: %CARD%; border: none; border-bottom: 1px solid %BORDER%; }
QLabel#appName { font-weight: 700; }
QLabel#valueChip { background: %FIELD%; border: 1px solid %BORDER%; border-radius: 10px; padding: 0px 12px; font-weight: 600; }
QLabel#deviceChip { background: %FIELD%; border: 1px solid %BORDER%; border-radius: 14px; padding: 4px 12px; color: %MUTED%; }

/* Buttons */
QPushButton, QToolButton {
  background: %FIELD%; border: 1px solid %BORDER%; border-radius: 16px;
  padding: 0px 16px; min-height: %CH%px; max-height: %CH%px;
}
QPushButton:hover, QToolButton:hover { background: #2e3341; }
QPushButton:pressed, QToolButton:pressed { background: #363c4c; }
QPushButton:disabled, QToolButton:disabled { color: #5b6275; background: #1f232c; border-color: #2a2e3a; }
QPushButton[role="primary"] {
  background: %ACCENT%; color: %ACCENTTEXT%; border: none; border-radius: 22px;
  font-weight: 700; min-height: %PH%px; max-height: %PH%px; padding: 0px 24px;
}
QPushButton[role="primary"]:hover { background: #4fe0cd; }
QPushButton[role="primary"]:checked { background: #e5446a; color: #ffffff; }  /* deeper pink: white text stays clear */
QPushButton[role="primary"]:checked:hover { background: #f0587c; }
QPushButton[role="primary"]:disabled { background: #2a2f3b; color: #5b6275; }
QPushButton[role="secondary"][tall="true"] { min-height: %PH%px; max-height: %PH%px; border-radius: 22px; }
QPushButton[accent="true"] { background: rgba(46, 211, 191, 0.16); border-color: %ACCENT%; color: #ffffff; font-weight: 600; }
QPushButton[accent="true"]:hover { background: rgba(46, 211, 191, 0.26); }
QPushButton[accent="true"]:disabled { background: #1f232c; border-color: #2a2e3a; color: #5b6275; }
QPushButton[role="pill"][tab="true"] { padding: 0px 18px; font-weight: 600; }
QPushButton[role="secondary"][compact="true"] { padding: 0px 10px; min-height: 24px; max-height: 24px; border-radius: 12px; }
QPushButton[role="pill"][compact="true"] { padding: 0px 9px; min-height: 24px; max-height: 24px; border-radius: 12px; }
QToolButton[role="icon"] {
  background: %FIELD%; border: 1px solid %BORDER%; border-radius: 8px;
  padding: 0px; min-height: 26px; max-height: 26px; min-width: 30px; max-width: 30px;
}
QToolButton[role="icon"]:hover { border-color: %ACCENT%; }
QLineEdit[flat="true"] { background: transparent; border: 1px solid transparent; padding: 0px 4px; }
QLineEdit[flat="true"]:hover { border-color: %BORDER%; }
QLineEdit[flat="true"]:focus { background: %FIELD%; border-color: %ACCENT%; }
QPushButton[role="pill"], QToolButton[role="pill"] { border-radius: 16px; padding: 0px 14px; }
QPushButton[role="pill"]:checked, QToolButton[role="pill"]:checked {
  background: rgba(46, 211, 191, 0.16); border-color: %ACCENT%; color: #ffffff;
}

QFrame#detailsBox { background: %FIELD%; border: 1px solid %BORDER%; border-radius: 12px; }
QFrame#detailsBox QComboBox { background: %CARD%; }

/* "?" help */
QToolButton#help {
  min-height: 18px; max-height: 18px; min-width: 18px; max-width: 18px; padding: 0px;
  border-radius: 9px; border: 1px solid #4a5165; background: %FIELD%; color: %TEXT%; font-weight: 700;
}
QToolButton#help:hover { border-color: %ACCENT%; background: rgba(46, 211, 191, 0.20); }

/* Fields */
QComboBox, QSpinBox, QDoubleSpinBox, QLineEdit {
  background: %FIELD%; border: 1px solid %BORDER%; border-radius: 10px;
  padding: 0px 10px; min-height: %CH%px; max-height: %CH%px;
}
QComboBox:hover, QSpinBox:hover, QLineEdit:hover { border-color: #46506a; }
QComboBox:focus, QSpinBox:focus, QLineEdit:focus { border-color: %ACCENT%; }
QComboBox { padding-right: 30px; }  /* room for the arrow, so the text is never cut */
QComboBox::drop-down { border: none; width: 26px; subcontrol-origin: padding; subcontrol-position: center right; }
QComboBox::down-arrow { image: url(:/resources/ui/chevron-down.png); width: 12px; height: 12px; }
QComboBox QAbstractItemView {
  background: %FIELD%; border: 1px solid %BORDER%; padding: 4px; outline: none;
  selection-background-color: %ACCENT%; selection-color: %ACCENTTEXT%;
}
QSpinBox::up-button, QSpinBox::down-button { border: none; width: 22px; background: transparent; }
QSpinBox::up-arrow { image: url(:/resources/ui/chevron-up.png); width: 10px; height: 10px; }
QSpinBox::down-arrow { image: url(:/resources/ui/chevron-down.png); width: 10px; height: 10px; }

QCheckBox, QRadioButton { spacing: 8px; }
QCheckBox::indicator, QRadioButton::indicator {
  width: 18px; height: 18px; border: 1px solid #4a5165; background: %FIELD%;
}
QCheckBox::indicator { border-radius: 5px; }
QRadioButton::indicator { border-radius: 9px; }
QCheckBox::indicator:checked { background: %ACCENT%; border-color: %ACCENT%; image: url(:/resources/ui/check.png); }
QRadioButton::indicator:checked { background: %FIELD%; border: 5px solid %ACCENT%; width: 10px; height: 10px; }

QSlider::groove:horizontal { height: 6px; background: %FIELD%; border-radius: 3px; }
QSlider::sub-page:horizontal { background: %ACCENT%; border-radius: 3px; }
QSlider::sub-page:horizontal:disabled { background: #3a4050; }
QSlider::handle:horizontal { background: #ffffff; width: 18px; height: 18px; margin: -6px 0; border-radius: 9px; }

/* Menus, tables, scroll bars, splitters */
QMenuBar { background: %WINDOW%; }
QMenuBar::item { padding: 4px 10px; background: transparent; border-radius: 6px; }
QMenuBar::item:selected { background: %FIELD%; }
QMenu { background: %CARD%; border: 1px solid %BORDER%; padding: 6px; }
QMenu::item { padding: 6px 24px 6px 20px; border-radius: 6px; }
QMenu::item:selected { background: %ACCENT%; color: %ACCENTTEXT%; }
QMenu::separator { height: 1px; background: %BORDER%; margin: 4px 8px; }
QTableWidget, QTableView, QPlainTextEdit, QTreeWidget { background: %FIELD%; border: 1px solid %BORDER%; border-radius: 10px; gridline-color: %BORDER%; }
QHeaderView::section { background: %CARD%; color: %MUTED%; border: none; border-bottom: 1px solid %BORDER%; padding: 6px; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle { background: #3a4050; border-radius: 4px; min-height: 24px; min-width: 24px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
QSplitter::handle { background: transparent; }
QStatusBar { color: %MUTED%; }
QScrollArea { background: transparent; border: none; }
QScrollArea > QWidget > QWidget { background: transparent; }
)");
    s.replace(QLatin1String("%TEXT%"), hex(text));
    s.replace(QLatin1String("%WINDOW%"), hex(window));
    s.replace(QLatin1String("%CARD%"), hex(surface));
    s.replace(QLatin1String("%FIELD%"), hex(field));
    s.replace(QLatin1String("%BORDER%"), hex(border));
    s.replace(QLatin1String("%MUTED%"), hex(muted));
    s.replace(QLatin1String("%ACCENTTEXT%"), hex(accentText));
    s.replace(QLatin1String("%ACCENT%"), hex(accent));
    s.replace(QLatin1String("%STOP%"), hex(stop));
    s.replace(QLatin1String("%CH%"), QString::number(kControlHeight - 2));
    s.replace(QLatin1String("%PH%"), QString::number(kPrimaryHeight));
    return s;
}

void setRole(QWidget *w, const char *name, const QVariant &value)
{
    w->setProperty(name, value);
    w->style()->unpolish(w);
    w->style()->polish(w);
}
}  // namespace

QColor channelColor(int index)
{
    static const QColor colors[] = {
        QColor(0x2e, 0xd3, 0xbf),  // teal
        QColor(0xff, 0x7e, 0xb6),  // pink
        QColor(0xa7, 0x8b, 0xfa),  // lavender
        QColor(0xff, 0xc1, 0x5e),  // amber
        QColor(0x5a, 0xb8, 0xff),  // sky
        QColor(0x9b, 0xe1, 0x5d),  // lime
        QColor(0xff, 0x8a, 0x65),  // coral
        QColor(0x7e, 0xe8, 0xfa),  // aqua
    };
    return colors[index % 8];
}

void apply(QApplication &app)
{
    // Always dark, whatever the system's light/dark setting is (also makes
    // the Windows title bar dark).
    app.styleHints()->setColorScheme(Qt::ColorScheme::Dark);
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    using namespace color;
    QPalette p;
    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, field);
    p.setColor(QPalette::AlternateBase, surface);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, field);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, accentText);
    p.setColor(QPalette::ToolTipBase, field);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::PlaceholderText, muted);
    p.setColor(QPalette::Mid, border);
    p.setColor(QPalette::Dark, window);
    p.setColor(QPalette::Light, field);
    p.setColor(QPalette::Link, accent);
    p.setColor(QPalette::Disabled, QPalette::WindowText, QColor(0x5b, 0x62, 0x75));
    p.setColor(QPalette::Disabled, QPalette::Text, QColor(0x5b, 0x62, 0x75));
    p.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(0x5b, 0x62, 0x75));
    app.setPalette(p);

    QFont f = app.font();
    if (f.pointSizeF() > 0 && f.pointSizeF() < 10.0)
        f.setPointSizeF(10.0);
    app.setFont(f);

    app.setStyleSheet(styleSheet());
}

void primary(QAbstractButton *button)
{
    setRole(button, "role", QStringLiteral("primary"));
    button->setMinimumWidth(kPrimaryWidth);
}

void secondary(QAbstractButton *button)
{
    setRole(button, "role", QStringLiteral("secondary"));
}

void fitCombo(QComboBox *combo)
{
    combo->ensurePolished();
    const QFontMetrics fm(combo->font());
    int w = 0;
    for (int i = 0; i < combo->count(); ++i)
        w = std::max(w, fm.horizontalAdvance(combo->itemText(i)));
    combo->setMinimumWidth(std::max(130, w + 64));  // text + padding + arrow
}

void pill(QAbstractButton *button)
{
    button->setCheckable(true);
    setRole(button, "role", QStringLiteral("pill"));
}

void iconButton(QAbstractButton *button)
{
    button->setIconSize(QSize(22, 18));
    button->setFocusPolicy(Qt::NoFocus);
    setRole(button, "role", QStringLiteral("icon"));
}

void resizeWithinScreen(QWidget *window, int width, int height)
{
    QScreen *screen = window->parentWidget() ? window->parentWidget()->screen() : window->screen();
    if (!screen)
        screen = QGuiApplication::primaryScreen();
    if (screen) {
        // Room for the title bar and the frame.
        const QRect area = screen->availableGeometry();
        width = std::min(width, area.width() - 24);
        height = std::min(height, area.height() - 48);
    }
    window->resize(width, height);
}

void fitText(QAbstractButton *button, int padding)
{
    QFont f = button->font();
    f.setBold(true);  // the widest the style may draw it
    const int w = QFontMetrics(f).horizontalAdvance(button->text()) + padding;
    button->setMinimumWidth(std::max(w, button->minimumSizeHint().width()));
}

void alert(QLabel *label)
{
    setRole(label, "alert", true);
}

void caption(QLabel *label)
{
    QFont f = label->font();
    f.setPointSizeF(f.pointSizeF() * 0.88);
    label->setFont(f);
    setRole(label, "caption", true);
}

void card(QWidget *widget)
{
    setRole(widget, "card", true);
}

void sectionTitle(QLabel *label)
{
    QFont f = label->font();
    f.setPointSizeF(f.pointSizeF() * 1.08);
    label->setFont(f);
    setRole(label, "sectionTitle", true);
}

// Graph titles: a little larger than the labels, semi-bold and slightly
// spaced, so they stay clear at small sizes (Latin and Japanese alike).
QFont graphTitleFont(QFont f)
{
    f.setPointSizeF(f.pointSizeF() * 1.08);
    f.setWeight(QFont::DemiBold);
    f.setLetterSpacing(QFont::PercentageSpacing, 103);
    f.setHintingPreference(QFont::PreferFullHinting);
    return f;
}

}  // namespace ap::app::theme
