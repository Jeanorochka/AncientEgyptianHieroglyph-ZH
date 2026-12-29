#!/usr/bin/env bash
set -euo pipefail

stage="$PWD/build/dmg"
app="$stage/Sesh.app"
mkdir -p "$stage"
ditto build/Sesh.app "$app"
# Finder and the Dock use the bundle icon, including on Retina displays.
icons="$PWD/build/AppIcon.iconset"
resources="$app/Contents/Resources"
plist="$app/Contents/Info.plist"
mkdir -p "$icons" "$resources"
for size in 16 32 128 256 512; do
  double=$((size * 2))
  sips -z "$size" "$size" assets/sesh.png --out "$icons/icon_${size}x${size}.png" >/dev/null
  sips -z "$double" "$double" assets/sesh.png --out "$icons/icon_${size}x${size}@2x.png" >/dev/null
done
iconutil -c icns "$icons" -o "$resources/AppIcon.icns"
test -s "$resources/AppIcon.icns"
/usr/libexec/PlistBuddy -c 'Set :CFBundleIconFile AppIcon.icns' "$plist" 2>/dev/null ||
  /usr/libexec/PlistBuddy -c 'Add :CFBundleIconFile string AppIcon.icns' "$plist"
plutil -lint "$plist"
# Only SQLite may be needed by Qt Quick. Exclude unused drivers whose
# client libraries (ODBC, Mimer and PostgreSQL) are missing on clean Macs.
mkdir -p build/unused-sql
for driver in "$SDK"/plugins/sqldrivers/*.dylib; do
  [[ ! -f "$driver" || "${driver##*/}" == libqsqlite.dylib ]] || mv "$driver" build/unused-sql/
done
"$SDK/bin/macdeployqt" "$app" "-qmldir=$PWD/ui" -codesign=-
codesign --verify --deep --strict --verbose=2 "$app"
lipo "$app/Contents/MacOS/Sesh" -archs
lipo "$app/Contents/MacOS/Sesh" -verify_arch arm64 x86_64
cp -R notices "$stage/"
ln -s /Applications "$stage/Applications"
image="dist/Sesh-$VERSION-macOS-universal.dmg"
hdiutil create -volname Sesh -srcfolder "$stage" -format UDZO -ov "$image"
hdiutil verify "$image"
mount="$RUNNER_TEMP/sesh-mounted"
mkdir -p "$mount"
hdiutil attach -nobrowse -readonly -mountpoint "$mount" "$image"
trap 'hdiutil detach "$mount"' EXIT
# macdeployqt ships Cocoa, not the optional offscreen plugin.
unset DYLD_LIBRARY_PATH DYLD_FRAMEWORK_PATH QML_IMPORT_PATH QML2_IMPORT_PATH QT_PLUGIN_PATH
QT_QPA_PLATFORM=cocoa "$mount/Sesh.app/Contents/MacOS/Sesh" --smoke-test
