#!/bin/bash
set -eu
cd "$(dirname "$0")"
d="../英灵手册.app/Contents"
mkdir -p "$d/MacOS" "$d/Resources"
mkdir -p "$d/Resources/originals"
cp originals/* "$d/Resources/originals/"
cp guide.html "$d/Resources/"
cat > "$d/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleName</key><string>英灵手册</string>
<key>CFBundleExecutable</key><string>VPGuide</string>
<key>CFBundleIdentifier</key><string>local.lenneth.guide</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleShortVersionString</key><string>0.5</string>
<key>CFBundleVersion</key><string>5</string>
</dict></plist>
PLIST
clang -fobjc-arc -DGUIDE_STANDALONE -framework Cocoa -framework WebKit GuidePanel.m -o "$d/MacOS/VPGuide"
plutil -lint "$d/Info.plist"
codesign --force --sign - "../英灵手册.app"
codesign --verify --deep --strict "../英灵手册.app"
