#!/usr/bin/env bash
#
# package.sh
#
# Packages the stripped macOS executable into a minimal sniplite.app bundle.
#

set -euo pipefail

BIN="${1:?missing executable}"
ICON="${2:?missing app icon}"
OUT="${3:?missing output directory}"
BUDGET="${4:?missing size target}"
# Cloud-backed directories can add Finder metadata while codesign is running.
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
APP="$stage/sniplite.app"
DEST="$OUT/sniplite.app"
VERSION="${5:?missing version}"
EDITION="${6:?missing edition}"
ARCH="${7:?missing architecture}"

mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
cp "$BIN" "$APP/Contents/MacOS/sniplite"
strip -x "$APP/Contents/MacOS/sniplite"

cp "$ICON" "$APP/Contents/Resources/sniplite.icns"
if [[ "$EDITION" == portable_full && "$ARCH" == arm64 ]]; then
    archive=sniplite_ocr_macos_arm64.zip
    mkdir -p "$OUT/ocr-2"
    src="$OUT/ocr-2/$archive"
    if [[ ! -f "$src" ]]; then
        src="$stage/$archive"
        fetch_base() {
            curl --disable --proto '=https' --retry 3 --max-time 90 --max-filesize 15782494 -fsSL \
                "https://github.com/MrTangLuyao/$1/releases/download/ocr-2/$archive" -o "$src"
        }
        fetch_base sniplite-ocr || fetch_base sniplite
    fi
    expected=02cb21163e98f46fb746a5580d4b64b060cff6e8f794a536e22ae6280ec86c8b
    [[ "$(shasum -a 256 "$src" | awk '{print $1}')" == "$expected" ]] || exit 1
    if [[ "$src" == "$stage/$archive" ]]; then cp "$src" "$OUT/ocr-2/$archive"; fi
    cp "$src" "$APP/Contents/Resources/$archive"
fi

cat > "$APP/Contents/Info.plist" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>sniplite</string>
  <key>CFBundleDisplayName</key><string>sniplite</string>
  <!-- Preserve the existing macOS privacy and preferences identity. -->
  <key>CFBundleIdentifier</key><string>io.github.mrtangluyao.sniplite-next</string>
  <key>CFBundleDevelopmentRegion</key><string>en</string>
  <key>CFBundleLocalizations</key>
  <array>
    <string>en</string><string>zh-Hans</string><string>zh-Hant</string><string>ja</string>
    <string>ko</string><string>fr</string><string>de</string><string>es</string>
  </array>
  <key>CFBundleIconFile</key><string>sniplite.icns</string>
  <key>CFBundleExecutable</key><string>sniplite</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$VERSION</string>
  <key>CFBundleVersion</key><string>$VERSION</string>
  <key>LSMinimumSystemVersion</key><string>14.0</string>
  <key>LSUIElement</key><true/>
  <key>LSEnvironment</key><dict><key>MallocLargeCache</key><string>0</string></dict>
  <key>NSHighResolutionCapable</key><true/>
</dict>
</plist>
PLIST

if [[ "$EDITION" == portable_full || "$EDITION" == installer ]]; then
    info="$APP/Contents/Info.plist"
    plutil -insert NSAppTransportSecurity -dictionary "$info"
    plutil -insert NSAppTransportSecurity.NSAllowsLocalNetworking -bool YES "$info"
    plutil -insert NSLocalNetworkUsageDescription -string "Send selected images to your configured Umi-OCR service on the local network." "$info"
fi

if [ -z "${SIGN_ID:-}" ]; then
    identities=$(security find-identity -v -p codesigning 2>/dev/null || true)
    for identity in "sniplite Local Signing" "sniplite-next Local Signing"; do
        if [[ "$identities" == *"\"$identity\""* ]]; then
            SIGN_ID="$identity"
            break
        fi
    done
fi

if [ "${SIGN_ID:--}" = - ]; then
    echo "Local ad hoc build. Privacy grants may expire on replacement." >&2
fi
codesign --force --options runtime --sign "${SIGN_ID:--}" "$APP"
codesign --verify --strict "$APP"
size=$(stat -f %z "$APP/Contents/MacOS/sniplite")
if (( size > BUDGET )); then
    echo "warning: signed executable exceeds the size target ($size > $BUDGET bytes)" >&2
fi
mkdir -p "$OUT"
rm -rf "$DEST"
mv "$APP" "$DEST"
echo "Packaged $DEST (signed with: ${SIGN_ID:-ad hoc})"
if [[ "$EDITION" == installer ]]; then
    bash scripts/macos/package_dmg.sh "$DEST" "$ARCH"
else
    ditto -c -k --keepParent "$DEST" "$OUT/sniplite_${VERSION}_${EDITION}_${ARCH}.zip"
fi
