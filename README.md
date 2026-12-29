# Sesh · Middle Egyptian ↔ Simplified Chinese

**English** · [简体中文](README.zh-CN.md) · [Download Sesh](https://github.com/Jeanorochka/AncientEgyptianHieroglyph-ZH/releases/latest)

Sesh is an offline dictionary and rule-based translator for short phrases. Search for a hieroglyph, compare possible meanings, or see how the words in a Chinese phrase fit together in Middle Egyptian. The interface is available in Simplified Chinese and English. Definitions and grammar notes are in Simplified Chinese.

![Sesh showing the Egyptian spelling and grammatical analysis of 我的名字](docs/sesh.png)

## Install

Choose the package for your computer from the [latest release](https://github.com/Jeanorochka/AncientEgyptianHieroglyph-ZH/releases/latest). The packages include Qt, fonts and dictionary data. No Python installation or API key is required.

| Platform | Package | First launch |
| --- | --- | --- |
| Windows x64 | ZIP | Extract the entire folder and run `Sesh.exe` inside it. |
| macOS 13+ · Apple silicon and Intel | DMG | Open the image and drag Sesh into Applications. |
| Linux x86-64 | AppImage | Run `chmod +x Sesh-*-Linux-x86_64.AppImage`, then `./Sesh-*-Linux-x86_64.AppImage`. |

Windows builds are unsigned. The macOS app has an ad hoc signature and is not notarized. Your OS may display a warning. Compare the package's SHA-256 digest with `SHA256SUMS` from the same release. Linux builds target Ubuntu 24.04 and compatible systems. If FUSE is unavailable, append `--appimage-extract-and-run` to the launch command.

## Try a phrase

Type **我的名字** (“my name”) into **Translate**. Sesh returns **𓂋𓈖𓀀** and the transliteration **rn=i**. The noun `rn` means “name”. The suffix `=i` marks the first-person singular possessor. Chinese places 我的 before 名字, while the Egyptian suffix follows the noun. The rule accounts for 的 without inserting an extra sign.

| Try | What to look for |
| --- | --- |
| 他的房子 | A different possessive suffix on “house” |
| 这座房子 | A demonstrative following the noun |
| 你叫什么名字？ | A question about someone's name |
| 我在房子里 | A location expressed with a preposition |
| 𓋴𓈖 | Compare “brothers” (兄弟) and “they” (他们) in the breakdown |
| 𓂋𓈖𓀀 | Reverse translation into Chinese |

Use the arrows to switch directions, or choose the source language explicitly. Click a transliteration to copy it. In **Dictionary**, search by Chinese word, hieroglyphs, transliteration, Gardiner number (e.g. `A1`) or Unicode value (`U+13000`). Traditional Chinese input is normalized using local OpenCC data. The interface remembers your language choice.

## Reading the result

- **Words and grammar** shows recognized constructions, individual words, notes and alternative readings. Some phrases form a single grammatical unit.
- **〔…〕** identifies a sign by its catalogue number when only its shape is known. **⟦…⟧** marks unrecognized input.
- The grammar covers selected possessives, noun pairs, demonstratives, adjectives and short clauses. Other input falls back to dictionary segmentation. The translator accepts up to 4,096 UTF-16 code units per input.

Sesh is a study aid. Some spellings are approximate, and entries span different periods. A sequence of signs can have several readings. Check the original context and sources before using a result for an inscription or publication.

[Grammar rules and limits](docs/grammar.md) · [Lexical sources](data/sources.md) · [Third-party notices](THIRD_PARTY.md)

## Build and test

Use CMake 3.21+, a C++17 compiler and Qt 6.8+ with Core, Gui, Qml, Quick and Quick Controls 2. Run these commands from the repository root. If CMake cannot find Qt, add `-DCMAKE_PREFIX_PATH=/path/to/your/Qt/kit` to the first command.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

CTest runs the dictionary and grammar tests and launches the QML window offscreen. The [GitHub Actions workflow](.github/workflows/release.yml) builds and checks the native packages on each platform. For a new version on `main`, publication waits for all three builds.
