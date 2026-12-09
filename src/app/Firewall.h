// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - lets browsers on the network through the Windows firewall to
// the web viewer. Adding or removing a rule needs administrator rights:
// Windows asks the user each time. Reading the rules does not.
//
// Temporary: all network types, removed when the web viewer stops (or when
// AudioProbe closes). Permanent: private and domain networks only.
//
// FirewallWin.cpp on Windows; FirewallOther.cpp elsewhere (not supported:
// on Linux the distribution's firewall tools manage it).
#pragma once

#include <QString>

namespace ap::app::firewall {

enum class Rule { None, Temporary, Permanent };

bool supported();
Rule current();
// window: the screen Windows' question belongs to (0: none).
bool allow(bool permanent, quintptr window, QString *error);
bool remove(quintptr window, QString *error);
// True after a temporary rule was added in this run of AudioProbe.
bool addedTemporary();

}  // namespace ap::app::firewall
