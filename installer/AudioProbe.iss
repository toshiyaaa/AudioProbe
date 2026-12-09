; AudioProbe installer (Inno Setup 6). Built by scripts\package.ps1, which passes
; /DAppVersion=... /DStageDir=... /DOutputDir=... and, when signing, /DSign and /Saudioprobesign=...

#ifndef AppVersion
  #error AppVersion is not defined; build with scripts\package.ps1
#endif

#define AppName "AudioProbe"
#define AppPublisher "Fukuoka Shimin Hall Service, Inc."
#define AppURL "https://apps.fhs.co.jp/audioprobe/"
#define AppExeName "AudioProbe.exe"

[Setup]
AppId={{6F1E2B7C-3D84-4A5E-9C61-2B8F4E7A9D13}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher={#AppPublisher}
AppPublisherURL={#AppURL}
AppSupportURL={#AppURL}
AppUpdatesURL={#AppURL}
AppCopyright=Copyright (C) 2026 TOSHIYA INOUE
VersionInfoVersion={#AppVersion}
VersionInfoCompany={#AppPublisher}
VersionInfoDescription={#AppName} Setup
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\{#AppExeName}
UninstallDisplayName={#AppName}
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0.22000
PrivilegesRequired=admin
LicenseFile={#StageDir}\licenses\AudioProbe-LICENSE-GPL-3.0.txt
OutputDir={#OutputDir}
OutputBaseFilename=AudioProbe-{#AppVersion}-Setup
SetupIconFile=..\assets\icon\audioprobe.ico
SolidCompression=yes
Compression=lzma2/ultra64
WizardStyle=modern
CloseApplications=yes
ShowLanguageDialog=auto
#ifdef Sign
SignTool=audioprobesign
SignedUninstaller=yes
#endif

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "japanese"; MessagesFile: "compiler:Languages\Japanese.isl"

[CustomMessages]
english.OpenManual=Open the user manual
japanese.OpenManual=ユーザーマニュアルを開く
english.ManualName=AudioProbe user manual
japanese.ManualName=AudioProbe ユーザーマニュアル

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppExeName}"
Name: "{autoprograms}\{cm:ManualName}"; Filename: "{app}\manual\manual_en.html"; Languages: english
Name: "{autoprograms}\{cm:ManualName}"; Filename: "{app}\manual\manual_ja.html"; Languages: japanese
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExeName}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent
Filename: "{app}\manual\manual_en.html"; Description: "{cm:OpenManual}"; Flags: shellexec nowait postinstall skipifsilent unchecked; Languages: english
Filename: "{app}\manual\manual_ja.html"; Description: "{cm:OpenManual}"; Flags: shellexec nowait postinstall skipifsilent unchecked; Languages: japanese
