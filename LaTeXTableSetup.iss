; Inno Setup Script for LaTeX Table
; Requires Inno Setup 6.x (https://jrsoftware.org/isinfo.php)

#define MyAppName "LaTeX Table"
#define MyAppVersion "1.0"
#define MyAppPublisher "Mika Huttunen"
#define MyAppURL "https://github.com/mphuttu/LaTeX-Table"
#define MyAppExeName "LaTeXTable.exe"
#define MyAppIconFile "LaTeXTable\res\LaTeXTableIcon.ico"

[Setup]
AppId={{AF92FDF9-E863-4FCF-A0BB-2B07EBBD05CC}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
OutputDir=Output
OutputBaseFilename=LaTeXTableSetup_{#MyAppVersion}_x64
SetupIconFile={#MyAppIconFile}
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
; 64-bit installer
ArchitecturesInstallIn64BitMode=x64compatible
ArchitecturesAllowed=x64compatible

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; Main executable (x64 Release build)
Source: "x64\Release\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
; MFC runtime DLLs - Visual C++ Redistributable handles these, but include if using dynamic MFC
; Source: "x64\Release\*.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\{#MyAppExeName}"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent

[Code]
// Check for Visual C++ 2022 Redistributable (x64)
function VCRedistInstalled: Boolean;
var
  Installed: Cardinal;
begin
  Result := RegQueryDWordValue(HKLM,
    'SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64',
    'Installed', Installed) and (Installed = 1);
end;

procedure InitializeWizard;
begin
  if not VCRedistInstalled then
    MsgBox('Visual C++ 2022 Redistributable (x64) is not installed. ' +
      'Please install it from https://aka.ms/vs/17/release/vc_redist.x64.exe ' +
      'before running LaTeX Table.', mbInformation, MB_OK);
end;
