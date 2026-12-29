<div align="center">

**English** · [Русский](README.ru.md)

# VELORA

A two-layer sample instrument for macOS and Windows. Play it on its own or in your DAW.

**173 presets · MIDI Learn · VST3 · Audio Unit · Standalone**

[**Listen to all six sounds · 1:06**](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Velora.m4a) · [Release notes](https://github.com/maximprokopchuk/Velora/releases/tag/v0.1.0-beta.1)

</div>

## Download · 0.1.0 beta 1

| Platform | Installer | Includes |
| --- | --- | --- |
| macOS · Apple Silicon + Intel | [**Velora for Mac (.pkg)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.1.0-beta.1/Velora-macOS-universal.pkg) | Standalone, VST3, AU |
| Windows · x64 | [**Velora for Windows (.exe)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.1.0-beta.1/Velora-Windows-x64.exe) | Standalone, VST3 |

[SHA-256](https://github.com/maximprokopchuk/Velora/releases/download/v0.1.0-beta.1/SHA256SUMS.txt) · [Build and test results](https://github.com/maximprokopchuk/Velora/actions/runs/52461004685)

> These are test builds. The Windows installer is unsigned. The Mac installer has no Developer ID signature or notarization. Your system may block installation.

![Velora — Velvet Strings](docs/images/sound.png)

## Sound samples

These clips come directly from the Velora engine. The first column marks the start of each preset in the [full demo](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Velora.m4a). Each clip is an 11-second stereo AAC file, playable on iPhone.

| Time | Play or download | Layers |
| --- | --- | --- |
| 0:00 | [▶ Velvet Strings](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Velvet-Strings.m4a) | String ensemble and cello |
| 0:11 | [▶ Amber Drawbars](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Amber-Drawbars.m4a) | Two electric organs |
| 0:22 | [▶ Midnight Tines](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Midnight-Tines.m4a) | Electric piano and a warm pad |
| 0:33 | [▶ Felt & Air](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Felt-Air.m4a) | Grand piano and slow strings |
| 0:44 | [▶ Afterglow](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Afterglow.m4a) | Synth pad with a crystal layer |
| 0:55 | [▶ Coastal Nylon](https://raw.githubusercontent.com/maximprokopchuk/Velora/main/docs/audio/Coastal-Nylon.m4a) | Nylon guitar and vibraphone |

## Play your first patch

1. **Install.** Close your DAW, run the installer and open Velora from Applications or the Windows Start menu. The sound bank is included.
2. **Standalone.** Go to **Options → Audio/MIDI Settings**, choose your output and enable your keyboard. Try 48 kHz with a 256-sample buffer. Increase the buffer if you hear clicks.
3. **DAW.** Insert Velora on an instrument track, choose your MIDI input and enable monitoring. Use AU in Logic Pro. Rescan plug-ins if necessary.
4. **Without a MIDI controller.** Click the on-screen keys or give them focus and play with `A W S E D F T G Y H U J K`. **Panic** stops stuck notes.

## Shape a sound

Start with **Velvet Strings**. Bring layer B down to hear the ensemble alone, then gradually blend the cello back in. Click either layer name to replace its instrument. The library has 128 General MIDI programs, one drum kit and 44 layered patches.

- **Sound** — shape the next note with attack, decay, sustain and release. Adjust the filter cutoff and resonance.
- **Effects** — mix reverb, delay, chorus and warmth, adjust the three-band EQ or turn on the ascending arpeggiator.
- **Save / Load** — save and restore a `.velora` snapshot, including favorites and controller mappings.

![Velora — Effects / Amber Drawbars](docs/images/effects.png)

## MIDI Learn

Right-click a knob and move an unassigned absolute CC control on your keyboard. Double-click the knob to remove the mapping. Velocity controls note volume. All channels share the same controls in Omni mode.

| MIDI | Fixed function |
| --- | --- |
| Pitch Bend | ±2 semitones |
| CC1 | Vibrato |
| CC7 / CC11 | Volume / Expression |
| CC64 | Sustain pedal |

![Velora — MIDI / Midnight Tines](docs/images/midi.png)

<details>
<summary><strong>Build from source and run tests</strong></summary>

Use CMake 3.22+ with Xcode on Mac or Visual Studio 2022 and Inno Setup 6 on Windows. The first configure downloads JUCE 8.0.6. Use a clean working directory for tests because they write RAW and PNG files.

### macOS
```bash
cmake -S . -B build -G Xcode -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 -DVELORA_TESTS=ON
cmake --build build --config Release --parallel 3
build/VeloraTests_artefacts/Release/VeloraTests
bash package-mac.sh
```

### Windows x64
```powershell
cmake -S . -B build -A x64 -DVELORA_TESTS=ON -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded
cmake --build build --config Release --parallel 3
.\build\VeloraTests_artefacts\Release\VeloraTests.exe
& "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe" setup.iss
```

### Linux
Install the JUCE development dependencies for ALSA, FreeType, Fontconfig and X11. FFmpeg is required for AAC export.
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DVELORA_TESTS=ON
cmake --build build --parallel 3
build/VeloraTests_artefacts/Release/VeloraTests
bash render.sh
```

[GitHub Actions](https://github.com/maximprokopchuk/Velora/actions/workflows/build.yml) · [Tests.cpp](Tests.cpp)

</details>

## Components and licenses

- [JUCE 8.0.6](JUCE-LICENSE.md) — AGPLv3 / commercial license
- [TinySoundFont](tsf.h) — MIT
- [TimGM6mb](assets/NOTICE) — [GPL-2](assets/GPL-2)
- [VST3 SDK](https://github.com/juce-framework/JUCE/blob/8.0.6/modules/juce_audio_processors/format_types/VST3_SDK/LICENSE.txt)
