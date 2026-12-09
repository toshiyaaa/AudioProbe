// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the look of the whole application in one place.
//
// Fusion style (same look on Windows and Linux) + one palette + one style
// sheet. Widgets never pick their own colours or sizes; they only say what
// they are (a role), and the theme decides how that looks.
#pragma once

#include <QColor>
#include <QFont>
#include <QString>

class QAbstractButton;
class QComboBox;
class QApplication;
class QLabel;
class QWidget;

namespace ap::app::theme {

// Colours. The application is always dark, whatever the system setting is.
namespace color {
inline const QColor window{0x14, 0x17, 0x1f};     // window background
inline const QColor surface{0x1c, 0x20, 0x2a};       // cards / sections
inline const QColor field{0x25, 0x29, 0x35};      // combo boxes, plot area
inline const QColor plot{0x16, 0x19, 0x21};      // graph area
inline const QColor border{0x30, 0x35, 0x45};
inline const QColor text{0xff, 0xff, 0xff};
inline const QColor muted{0xff, 0xff, 0xff};      // secondary text: white as well (smaller size instead of grey)
inline const QColor accent{0x2e, 0xd3, 0xbf};     // main action, selection
inline const QColor accentText{0x0d, 0x1b, 0x1c};
inline const QColor stop{0xff, 0x6b, 0x8b};       // running -> "Stop"
inline const QColor info{0x5a, 0xa9, 0xff};
inline const QColor warning{0xff, 0xb8, 0x4d};
inline const QColor error{0xff, 0x5c, 0x6c};
inline const QColor meterOk{0x2e, 0xd3, 0xbf};
inline const QColor meterHigh{0xff, 0xc1, 0x5e};
inline const QColor meterClip{0xff, 0x5c, 0x6c};
}  // namespace color

// One distinct colour per input channel; used for its card and its traces.
QColor channelColor(int index);

// Installs style, palette, fonts and the style sheet.
void apply(QApplication &app);

// Roles (looks are defined in the style sheet).
void primary(QAbstractButton *button);   // the main action of an area (Measure, Generate)
void secondary(QAbstractButton *button); // ordinary button
void pill(QAbstractButton *button);      // small on/off switch-like button (checkable)
void iconButton(QAbstractButton *button); // small square button with a drawn icon (graph tools); give it a tooltip
// Makes the button wide enough for its whole text (bold, any language); call after setText.
void fitText(QAbstractButton *button, int padding = 40);
// Sizes a window as wanted, but never larger than the room on its screen
// (small screens, large display scaling such as 150 %).
void resizeWithinScreen(QWidget *window, int width, int height);
void fitCombo(QComboBox *combo);         // wide enough for its longest item (call after filling)
void caption(QLabel *label);             // small label above a control
void alert(QLabel *label);               // short warning text (e.g. overload)
void card(QWidget *widget);              // rounded panel
void sectionTitle(QLabel *label);        // title of a card
QFont graphTitleFont(QFont base);        // title drawn inside a graph

// Fixed sizes shared by all screens.
constexpr int kControlHeight = 32;
constexpr int kPrimaryHeight = 44;
constexpr int kPrimaryWidth = 180;

}  // namespace ap::app::theme
