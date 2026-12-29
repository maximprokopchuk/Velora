[Setup]
AppName=Velora
AppVersion=0.2.0
DefaultDirName={autopf}\Velora
OutputDir=dist
OutputBaseFilename=Velora-Windows-x64
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
Compression=lzma2
SolidCompression=yes
[Files]
Source: "build\Velora_artefacts\Release\Standalone\Velora.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "build\Velora_artefacts\Release\VST3\Velora.vst3\*"; DestDir: "{commoncf64}\VST3\Velora.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "assets\NOTICE"; DestDir: "{app}"
Source: "assets\GPL-2"; DestDir: "{app}"
Source: "JUCE-LICENSE.md"; DestDir: "{app}"
Source: "tsf.h"; DestDir: "{app}"
Source: "assets\Studio\NOTICE.md"; DestDir: "{app}"
Source: "assets\CC0"; DestDir: "{app}"
Source: "assets\CC-BY-3.0"; DestDir: "{app}"
[Icons]
Name: "{autoprograms}\Velora"; Filename: "{app}\Velora.exe"
