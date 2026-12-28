#!/bin/bash
set -eu
cd "$(dirname "$0")"
name='北欧女神·蕾娜斯.app'
dir="$name/Contents"
mkdir -p "$dir"/{MacOS,Frameworks,Resources/Discs,Resources/originals}
cp Runtime/pcsx_rearmed_libretro.dylib "$dir/Frameworks/Core.dylib"
install_name_tool -id '@executable_path/../Frameworks/Core.dylib' "$dir/Frameworks/Core.dylib"
codesign -f -s - "$dir/Frameworks/Core.dylib"
clang -lz -O2 -fobjc-arc -framework Cocoa -framework WebKit -framework GameController -framework AVFoundation Player.m Guide/GuidePanel.m "$dir/Frameworks/Core.dylib" -o "$dir/MacOS/Lenneth"
cp Lenneth.icns "$dir/Resources/"
cp Runtime/COPYING Guide/guide.html "$dir/Resources/"
cp -c Guide/originals/* "$dir/Resources/originals/"
cp -c Discs/{CN*,JP*,Game.m3u} "$dir/Resources/Discs/"
cat > "$dir/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleIconFile</key><string>Lenneth.icns</string>
<key>CFBundleName</key><string>北欧女神·蕾娜斯</string>
<key>CFBundleExecutable</key><string>Lenneth</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleIdentifier</key><string>local.lenneth.player</string>
<key>CFBundleVersion</key><string>10</string>
<key>CFBundleShortVersionString</key><string>1.0</string>
<key>NSHighResolutionCapable</key><true/>
<key>NSBluetoothAlwaysUsageDescription</key><string>使用已连接的游戏手柄。</string>
</dict></plist>
PLIST
codesign -f -s - "$name"
codesign --verify --deep --strict "$name"
