#!/usr/bin/env bash
set -euo pipefail
out=build/Velora_artefacts/Release
plugins="stage/Library/Audio/Plug-Ins"
docs="stage/Library/Application Support/Velora"
mkdir -p stage/Applications "$plugins/VST3" "$plugins/Components" "$docs" dist
cp assets/Studio/NOTICE.md assets/CC0 assets/CC-BY-3.0 assets/NOTICE assets/GPL-2 JUCE-LICENSE.md tsf.h "$docs/"
ditto "$out/Standalone/Velora.app" stage/Applications/Velora.app
ditto "$out/VST3/Velora.vst3" "$plugins/VST3/Velora.vst3"
ditto "$out/AU/Velora.component" "$plugins/Components/Velora.component"
for bundle in stage/Applications/Velora.app "$plugins/VST3/Velora.vst3" "$plugins/Components/Velora.component"; do
  codesign --force --sign - "$bundle"
  codesign --verify --strict "$bundle"
done
pkgbuild --identifier audio.velora.instrument --version 0.2.0 --root stage --install-location / dist/Velora-macOS-universal.pkg
pkgutil --payload-files dist/Velora-macOS-universal.pkg
