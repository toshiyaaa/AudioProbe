// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the small drawn icons of the graph tools (zoom, whole range,
// window), in the theme's text color.
#pragma once

#include <QIcon>

namespace ap::app {

enum class GraphIcon {
    ZoomInX,   // magnifier with "+" and a horizontal arrow
    ZoomOutX,  // magnifier with "-" and a horizontal arrow
    ZoomInY,   // magnifier with "+" and a vertical arrow
    ZoomOutY,  // magnifier with "-" and a vertical arrow
    Whole,     // magnifier inside four corners: back to the whole range
    Window,    // a window with an arrow out of it: show in a window of its own
    FitY,      // a wavy line between two bars with arrows: fit the vertical range
    FullScreen,  // four corners pointing out: use the whole screen
    Pause,       // two bars
    Play,        // a triangle
};

QIcon graphIcon(GraphIcon kind);

}  // namespace ap::app
