# Third-party components

Sesh links dynamically to Qt Core, Gui, Qml, Quick and Quick Controls 2, including their runtime plugins. The release workflow uses the Qt 6.8.3 open-source build from The Qt Company and contributors. See the [Qt source archives](https://download.qt.io/archive/qt/6.8/6.8.3/single/) and [Qt license information](https://www.qt.io/licensing/open-source-lgpl-obligations). Binary packages include the GNU LGPL v3 and GPL v3 texts. The Qt libraries can be replaced with compatible builds. To change the Linux bundle, extract the AppImage with `--appimage-extract` and use the extracted AppRun. On macOS, sign the modified local app again.

## Fonts

- [Noto Sans Egyptian Hieroglyphs](https://github.com/notofonts/egyptian-hieroglyphs), version 2.002. Copyright 2022 The Noto Project Authors. Includes the glyph used for the app icon.
- [Noto Sans CJK SC](https://github.com/notofonts/noto-cjk), version 2.004. Copyright © 2014–2021 Adobe. SeshSC.otf contains a HarfBuzz subset of the Simplified Chinese face for dictionary text and interface labels. System fallback fonts may be needed for additional user input.

Both fonts are distributed under the [SIL Open Font License 1.1](assets/OFL.txt).

## Language data

- [OpenCC](https://github.com/BYVoid/OpenCC/tree/85cd9bb77114a9457f16e9cfddc2cb2cce7d96d9/data/dictionary) by BYVoid and contributors. The unmodified TSCharacters.txt and TSPhrases.txt files are covered by the [Apache License 2.0](assets/OpenCC-LICENSE.txt). Sesh uses its own matching code and a subset of the conversion data.
- The base sign catalogue uses the character names from the [Unicode Character Database](https://www.unicode.org/ucd/) under the [Unicode License](assets/Unicode-LICENSE.txt). The short group descriptions are from the project's previous dictionary, with revisions.
- See [lexical references](data/sources.md) and [grammar notes](docs/grammar.md) for linguistic sources and scope. No OCR model, network translation service or copyrighted textbook is bundled.
