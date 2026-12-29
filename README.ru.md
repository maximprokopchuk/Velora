<div align="center">

[English](README.md) · **Русский**

<img src="assets/Icon.png" alt="Velora" width="112">

# Velora Studio · 0.2.0

Двухслойный сэмплер для macOS и Windows. Играйте в отдельном приложении или в своей DAW.

**173 пресета · 258 стереосэмплов · MIDI Learn · VST3 · Audio Unit · Standalone**

[**Послушать Studio · 0:51**](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Studio.m4a) · [Описание выпуска](https://github.com/maximprokopchuk/Velora/releases/tag/v0.2.0)

</div>

## Скачать · 0.2.0

| Платформа | Установщик | В комплекте |
| --- | --- | --- |
| macOS · Apple Silicon + Intel | [**Velora для Mac (.pkg)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/Velora-macOS-universal.pkg) | Standalone, VST3, AU |
| Windows · x64 | [**Velora для Windows (.exe)**](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/Velora-Windows-x64.exe) | Standalone, VST3 |

[SHA-256](https://github.com/maximprokopchuk/Velora/releases/download/v0.2.0/SHA256SUMS.txt) · [Сборки и тесты](https://github.com/maximprokopchuk/Velora/actions/workflows/build.yml?query=branch%3Amain)

> Установщик Windows не подписан. У пакета для Mac нет подписи Developer ID и нотарификации Apple. Система может заблокировать установку.

![Velora — Velvet Strings](docs/images/sound.png)

## Сравнение Studio и Classic

[Сравнение с 0.1.0](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Velora-AB.m4a) · [Только новые тембры](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Studio.m4a)

В каждой паре звучат одинаковые MIDI-ноты. Сначала 12 секунд Classic, с 0:13 — Studio. Перед кодированием в AAC обе версии выровнены до −20 LUFS. Сила первых трёх нажатий — 38, 75 и 112.

| Время | Сравнить | Что изменилось |
| --- | --- | --- |
| 0:00 | [Concert Grand](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Grand-Piano.m4a) | 30 записанных клавиш, плавный переход между четырьмя уровнями динамики |
| 0:26 | [Amber Drawbars](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Tonewheel.m4a) | Девять гармоник тоновых колёс, перкуссия и вращающийся рупор. CC1 меняет скорость ротора. |
| 0:52 | [Pipe Organ](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Pipe-Organ.m4a) | 64 записи мануала и педали, две регистрации |
| 1:18 | [Velvet Strings](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/compare/Velvet-Strings.m4a) | По два уровня динамики для скрипок, альтов и виолончелей |

Переключите **Studio / Classic** рядом с вкладками и сыграйте следующую ноту. Старые проекты открываются в Classic. 258 стереосэмплов занимают около 330 МиБ общей памяти на процесс. Первый экземпляр открывается дольше. [Источники и лицензии](assets/Studio/NOTICE.md).

## Примеры звучания

Примеры записаны через движок Velora. В первом столбце указано начало каждого тембра в [общей записи](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Velora.m4a). Каждый фрагмент длится 11 секунд. Стереофайлы AAC в формате M4A можно слушать на iPhone.

| Время | Слушать или скачать | Слои |
| --- | --- | --- |
| 0:00 | [▶ Velvet Strings](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Velvet-Strings.m4a) | Струнный ансамбль и виолончель |
| 0:11 | [▶ Amber Drawbars](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Amber-Drawbars.m4a) | Два электрооргана |
| 0:22 | [▶ Midnight Tines](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Midnight-Tines.m4a) | Электропиано и тёплый пэд |
| 0:33 | [▶ Felt & Air](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Felt-Air.m4a) | Рояль и плавно вступающие струнные |
| 0:44 | [▶ Afterglow](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Afterglow.m4a) | Синтезаторный пэд с кристальным призвуком |
| 0:55 | [▶ Coastal Nylon](https://raw.githubusercontent.com/maximprokopchuk/Velora/v0.2.0/docs/audio/Coastal-Nylon.m4a) | Гитара с нейлоновыми струнами и вибрафон |

## Первый запуск

1. **Установка.** Закройте DAW, запустите установщик и откройте Velora из папки «Программы» или меню «Пуск». Банк сэмплов уже внутри.
2. **Standalone.** В **Options → Audio/MIDI Settings** выберите аудиовыход и включите MIDI-клавиатуру. Начните с 48 кГц и буфера 256 сэмплов. Если слышны щелчки, увеличьте буфер.
3. **DAW.** Добавьте Velora на инструментальную дорожку, выберите MIDI-вход и включите мониторинг. В Logic Pro используйте AU. Если плагин не появился, обновите список плагинов.
4. **Без MIDI-клавиатуры.** Нажимайте экранные клавиши мышью или щёлкните по клавиатуре и играйте на английской раскладке клавишами `A W S E D F T G Y H U J K`. **Panic** останавливает зависшие ноты.

## Настройка звука

Выберите **Velvet Strings**. Уберите громкость слоя B, чтобы услышать ансамбль, затем постепенно подмешайте виолончель. Для замены инструмента нажмите на название слоя. В библиотеке 128 программ General MIDI, ударная установка и 44 двухслойных пресета.

- **Sound** — задайте атаку, спад, уровень удержания и затухание для следующих нот. Настройте частоту среза и резонанс фильтра.
- **Effects** — добавьте реверберацию, задержку, хорус и насыщение. Настройте трёхполосный эквалайзер или включите восходящий арпеджиатор.
- **Save / Load** — сохраните и загрузите файл `.velora` с настройками, избранным и назначениями MIDI.

![Velora — Effects / Amber Drawbars](docs/images/effects.png)

## MIDI Learn

Щёлкните правой кнопкой по регулятору и поверните свободную ручку MIDI-клавиатуры, отправляющую абсолютные значения CC. Двойной щелчок удаляет назначение. Сила нажатия управляет громкостью ноты. В режиме Omni контроллеры общие для всех каналов.

| MIDI | Постоянное назначение |
| --- | --- |
| Pitch Bend | ±2 полутона |
| CC1 | Вибрато или скорость ротора у электроорганов Studio |
| CC7 / CC11 | Громкость / Экспрессия |
| CC64 | Педаль сустейна |

![Velora — MIDI / Midnight Tines](docs/images/midi.png)

<details>
<summary><strong>Сборка из исходников и тесты</strong></summary>

Потребуются CMake 3.22+ и Xcode на Mac либо Visual Studio 2022 и Inno Setup 6 на Windows. При первой настройке загружается JUCE 8.0.6. Запускайте тесты в чистом каталоге, поскольку они записывают файлы RAW и PNG.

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
Установите зависимости JUCE для ALSA, FreeType, Fontconfig и X11. Для экспорта в AAC нужен FFmpeg.
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DVELORA_TESTS=ON
cmake --build build --parallel 3
build/VeloraTests_artefacts/Release/VeloraTests
bash render.sh
```

[GitHub Actions](https://github.com/maximprokopchuk/Velora/actions/workflows/build.yml) · [Tests.cpp](Tests.cpp)

</details>

## Компоненты и лицензии

- [Salamander Grand Piano V3 · VSCO 2 CE](assets/Studio/NOTICE.md) — CC BY 3.0 / CC0
- [JUCE 8.0.6](JUCE-LICENSE.md) — AGPLv3 / коммерческая лицензия
- [TinySoundFont](tsf.h) — MIT
- [TimGM6mb](assets/NOTICE) — [GPL-2](assets/GPL-2)
- [VST3 SDK](https://github.com/juce-framework/JUCE/blob/8.0.6/modules/juce_audio_processors/format_types/VST3_SDK/LICENSE.txt)
