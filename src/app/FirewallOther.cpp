// SPDX-License-Identifier: GPL-3.0-only
// No firewall rules from AudioProbe outside Windows.
#include "app/Firewall.h"

namespace ap::app::firewall {

bool supported() { return false; }
Rule current() { return Rule::None; }
bool allow(bool, quintptr, QString *error)
{
    if (error)
        *error = QStringLiteral("not supported");
    return false;
}
bool remove(quintptr, QString *) { return true; }
bool addedTemporary() { return false; }

}  // namespace ap::app::firewall
