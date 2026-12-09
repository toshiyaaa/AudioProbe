// SPDX-License-Identifier: GPL-3.0-only
// Windows firewall rules for the web viewer, with netsh. Changes run through
// "Run as administrator" (Windows asks the user); reading does not need it.
#include "app/Firewall.h"

#include <QCoreApplication>
#include <QDir>
#include <QProcess>

#include <windows.h>
#include <shellapi.h>

namespace ap::app::firewall {
namespace {

const QString kPermanent = QStringLiteral("AudioProbe Web viewer");
const QString kTemporary = QStringLiteral("AudioProbe Web viewer (temporary)");
bool temporaryAdded = false;

QString systemTool(const wchar_t *name)
{
    wchar_t dir[MAX_PATH];
    const UINT n = GetSystemDirectoryW(dir, MAX_PATH);
    return QDir::toNativeSeparators(QString::fromWCharArray(dir, static_cast<int>(n)) + QLatin1Char('/') +
                                    QString::fromWCharArray(name));
}

bool ruleExists(const QString &name)
{
    QProcess p;
    p.setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *a) {
        a->flags |= CREATE_NO_WINDOW;
    });
    p.start(systemTool(L"netsh.exe"), {QStringLiteral("advfirewall"), QStringLiteral("firewall"), QStringLiteral("show"),
                                       QStringLiteral("rule"), QStringLiteral("name=") + name});
    if (!p.waitForFinished(10000))
        return false;
    return p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
}

// Runs a command line with cmd.exe as administrator and waits for it.
bool runElevated(const QString &commands, quintptr window, QString *error)
{
    const std::wstring file = systemTool(L"cmd.exe").toStdWString();
    const std::wstring params = (QStringLiteral("/d /s /c \"") + commands + QLatin1Char('"')).toStdWString();
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof sei;
    sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    sei.hwnd = reinterpret_cast<HWND>(window);
    sei.lpVerb = L"runas";
    sei.lpFile = file.c_str();
    sei.lpParameters = params.c_str();
    sei.nShow = SW_HIDE;
    if (!ShellExecuteExW(&sei)) {
        const DWORD e = GetLastError();
        if (error)
            *error = e == ERROR_CANCELLED
                         ? QCoreApplication::translate("ap::app::firewall", "Windows did not give administrator rights.")
                         : QCoreApplication::translate("ap::app::firewall", "Windows error %1.").arg(e);
        return false;
    }
    DWORD code = 1;
    if (sei.hProcess) {
        WaitForSingleObject(sei.hProcess, 30000);
        GetExitCodeProcess(sei.hProcess, &code);
        CloseHandle(sei.hProcess);
    }
    if (code != 0) {
        if (error)
            *error = QCoreApplication::translate("ap::app::firewall", "The firewall rule could not be changed (%1).")
                         .arg(code);
        return false;
    }
    return true;
}

QString deleteRule(const QString &name)
{
    return QStringLiteral("netsh advfirewall firewall delete rule name=\"%1\" >nul 2>&1").arg(name);
}

}  // namespace

bool supported() { return true; }

Rule current()
{
    if (ruleExists(kTemporary))
        return Rule::Temporary;
    if (ruleExists(kPermanent))
        return Rule::Permanent;
    return Rule::None;
}

bool allow(bool permanent, quintptr window, QString *error)
{
    const QString exe = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
    const QString add =
        QStringLiteral("netsh advfirewall firewall add rule name=\"%1\" dir=in action=allow program=\"%2\" "
                       "protocol=TCP profile=%3 enable=yes")
            .arg(permanent ? kPermanent : kTemporary, exe,
                 permanent ? QStringLiteral("private,domain") : QStringLiteral("any"));
    const QString commands = deleteRule(kTemporary) + QStringLiteral(" & ") + deleteRule(kPermanent) +
                             QStringLiteral(" & ") + add;
    if (!runElevated(commands, window, error))
        return false;
    if (!permanent)
        temporaryAdded = true;
    return true;
}

bool remove(quintptr window, QString *error)
{
    // "delete" fails when the rule is not there: end with a command that succeeds.
    const QString commands =
        deleteRule(kTemporary) + QStringLiteral(" & ") + deleteRule(kPermanent) + QStringLiteral(" & exit /b 0");
    if (!runElevated(commands, window, error))
        return false;
    temporaryAdded = false;
    return true;
}

bool addedTemporary() { return temporaryAdded; }

}  // namespace ap::app::firewall
