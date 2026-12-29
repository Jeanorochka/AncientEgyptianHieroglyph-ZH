#!/usr/bin/env bash
set -euo pipefail

stage="$PWD/build/Translator.AppDir"
prefix="$stage/usr"
mkdir -p "$prefix"/{bin,lib,plugins,qml}
cp -R notices "$stage/"
cp build/Translator "$prefix/bin/"
patchelf --set-rpath '$ORIGIN/../lib' "$prefix/bin/Translator"
cat > "$prefix/bin/qt.conf" <<'CONFIG'
[Paths]
Prefix=..
Plugins=plugins
QmlImports=qml
CONFIG

# Keep the Quick import hierarchy intact for styles, dynamic imports and IMEs.
for module in QtCore QtQml QtQuick; do
  cp -a "$SDK/qml/$module" "$prefix/qml/"
done
for plugin in platforms imageformats platforminputcontexts xcbglintegrations; do
  if [[ -d "$SDK/plugins/$plugin" ]]; then
    cp -a "$SDK/plugins/$plugin" "$prefix/plugins/"
  fi
done
for plugin in "$SDK"/plugins/wayland-*; do
  if [[ -d "$plugin" ]]; then cp -a "$plugin" "$prefix/plugins/"; fi
done
test -f "$prefix/plugins/platforms/libqoffscreen.so"
test -f "$prefix/plugins/platforms/libqxcb.so"

# ldd traverses dependencies of both shared libraries and plugin entry points.
# Prefer Qt's own ICU over the runner's. Leave GL and system drivers on the host.
find "$prefix" -type f \( -name '*.so' -o -name Translator \) -print0 |
  xargs -0 env LD_LIBRARY_PATH="$SDK/lib" ldd > build/links.txt
awk '/=> \// && ($1 ~ /^lib(Qt6|icu)/ || $1 ~ /^lib(xcb-(cursor|icccm|image|keysyms|render-util|util)|xkbcommon-x11)\./) {print $1, $3}' build/links.txt |
  sort -u | while read -r name file; do
    cp -L "$file" "$prefix/lib/$name"
  done
test -f "$prefix/lib/libQt6Quick.so.6"
cat > "$stage/AppRun" <<'RUN'
#!/bin/sh
set -eu
prefix="$(dirname "$(readlink -f "$0")")/usr"
export LD_LIBRARY_PATH="$prefix/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export QT_PLUGIN_PATH="$prefix/plugins"
export QML_IMPORT_PATH="$prefix/qml"
unset QML2_IMPORT_PATH
exec "$prefix/bin/Translator" "$@"
RUN
chmod +x "$stage/AppRun"
cp assets/translator.png "$stage/translator.png"
cat > "$stage/translator.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=Middle Egyptian ↔ Simplified Chinese Translator
Name[zh_CN]=中古埃及语 ↔ 简体中文翻译器
Comment=Middle Egyptian and Simplified Chinese dictionary
Icon=translator
Exec=Translator
Terminal=false
Categories=Education;Languages;
DESKTOP
desktop-file-validate "$stage/translator.desktop"

# Pin the AppImage tooling and its separate runtime, even on continuous tags.
curl -fsSL --retry 4 https://github.com/AppImage/appimagetool/releases/download/continuous/appimagetool-x86_64.AppImage -o build/appimagetool
curl -fsSL --retry 4 https://github.com/AppImage/type2-runtime/releases/download/continuous/runtime-x86_64 -o build/runtime
sha256sum --check <<'SUMS'
e8c1169c4af66c3184d7ee110713d4be04befe671fa358e2c1591ee840553b03  build/appimagetool
617aa77314d57c8b8e4fae9c3f0b35af7b30d5529cb69e98f64f92510ed98a46  build/runtime
SUMS
chmod +x build/appimagetool
image="dist/Translator-$VERSION-Linux-x86_64.AppImage"
ARCH=x86_64 build/appimagetool --appimage-extract-and-run --runtime-file "$PWD/build/runtime" "$stage" "$PWD/$image"
# No FUSE and no access to the build SDK for this test.
mv "$SDK" "$SDK.disabled"
timeout 90 "$image" --appimage-extract-and-run --smoke-test
