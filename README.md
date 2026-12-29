<div align="center">

**English** · [Русский](README.ru.md)

<img src="assets/Icon.png" alt="Velora" width="112">

# Velora Studio · 0.2.0

A two-layer sample instrument for macOS and Windows. Play it on its own or in your DAW.

**173 presets · 258 stereo samples · MIDI Learn · VST3 · Audio Unit · Standalone**

[**Listen to Studio · 0:51**](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Studio.m4a) · [Release notes](https://github.com/maximprokopchuk/Velora/releases/tag/v0.2.0)

</div>

## Download · 0.2.0

| Platform | Installer | Includes |
| --- | --- | --- |
| macOS · Apple Silicon + Intel | [**Velora for Mac (.pkg)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/Velora-macOS-universal.pkg) | Standalone, VST3, AU |
| Windows · x64 | [**Velora for Windows (.exe)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/Velora-Windows-x64.exe) | Standalone, VST3 |

[SHA-256](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/SHA256SUMS.txt) · [Builds and tests](https://github.com/maximprokopchuk/Velora/actions/workflows/build.yml?query=branch%3Amain)

> The Windows installer is unsigned. The Mac installer has no Developer ID signature or notarization. Your system may block installation.

![Velora — Velvet Strings](docs/images/sound.png)

## Studio vs. Classic

[Listen to the comparison](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Velora-AB.m4a) · [New sounds only](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Studio.m4a)

Each pair uses identical MIDI. Listen to Classic for 12 seconds, then Studio from 0:13. Both are gain-matched to −20 LUFS before AAC encoding. The first three notes use velocities 38, 75 and 112.

| Start | Compare | New in Studio |
| --- | --- | --- |
| 0:00 | [Concert Grand](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Grand-Piano.m4a) | 30 sampled keys, four dynamics with continuous crossfades |
| 0:26 | [Amber Drawbars](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Tonewheel.m4a) | Nine tonewheel harmonics, percussion and rotating horn. CC1 changes rotor speed. |
| 0:52 | [Pipe Organ](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Pipe-Organ.m4a) | 64 samples from the manual and pedals, two registrations |
| 1:18 | [Velvet Strings](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Velvet-Strings.m4a) | Two dynamics each for violin, viola and cello sections |

Toggle **Studio / Classic** next to the tabs, then play the next note. Older sessions load in Classic. The 258 stereo samples use about 330 MiB of shared PCM per host process. The first instance takes longer to open. See [sample credits](assets/Studio/NOTICE.md).

## Sound samples

These clips come directly from the Velora engine. The first column marks the start of each preset in the [full demo](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Velora.m4a). Each clip is an 11-second stereo AAC file, playable on iPhone.

| Time | Play or download | Layers |
| --- | --- | --- |
| 0:00 | [▶ Velvet Strings](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Velvet-Strings.m4a) | String ensemble and cello |
| 0:11 | [▶ Amber Drawbars](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Amber-Drawbars.m4a) | Two electric organs |
| 0:22 | [▶ Midnight Tines](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Midnight-Tines.m4a) | Electric piano and a warm pad |
| 0:33 | [▶ Felt & Air](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Felt-Air.m4a) | Grand piano and slow strings |
| 0:44 | [▶ Afterglow](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Afterglow.m4a) | Synth pad with a crystal layer |
| 0:55 | [▶ Coastal Nylon](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Coastal-Nylon.m4a) | Nylon guitar and vibraphone |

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
| CC1 | Vibrato or rotor speed on Studio tonewheel organs |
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

- [Salamander Grand Piano V3 · VSCO 2 CE](assets/Studio/NOTICE.md) — CC BY 3.0 / CC0
- [JUCE 8.0.6](JUCE-LICENSE.md) — AGPLv3 / commercial license
- [TinySoundFont](tsf.h) — MIT
- [TimGM6mb](assets/NOTICE) — [GPL-2](assets/GPL-2)
- [VST3 SDK](https://github.com/juce-framework/JUCE/blob/8.0.6/modules/juce_audio_processors/format_types/VST3_SDK/LICENSE.txt)
