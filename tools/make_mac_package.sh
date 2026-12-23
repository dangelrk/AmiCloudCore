#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Ronny Krueger
# Mac-Paket eines Projekts (Apple Silicon): Qt-Programm und
# Kommandozeilenprogramme. AmiCloud Desktop hat ein eigenes Skript
# (AmiCloud/scripts/make_desktop_dmg.sh).
#
#   AmiCloud     -> AmiCloud-<version>-macOS.dmg    (AmiCloud Commander, Tools)
#   AmiVCS       -> AmiVCS-<version>-macOS.dmg      (AmiVCS GUI, Tools)
#   AmiOwnCloud  -> AmiOwnCloud-<version>-macOS.tar.gz  (nur Kommandozeile)
#
# Aufruf:  tools/make_mac_package.sh <Projektordner> [Zielordner]
#          Am besten mit einem frischen Klon des Release-Tags: vorhandene
#          Objektdateien behalten sonst ihre alte macOS-Mindestversion.
# Braucht: Qt 6 (bin/ im PATH), CMake, Xcode-Kommandozeilenwerkzeuge.
set -eu

[ "$(uname -s)" = Darwin ] || { echo "nur unter macOS" >&2; exit 1; }
[ $# -ge 1 ] || { echo "Aufruf: $0 <Projektordner> [Zielordner]" >&2; exit 1; }
ROOT=$(cd "$1" && pwd)
OUT=${2:-$ROOT/build/release}
mkdir -p "$OUT"
OUT=$(cd "$OUT" && pwd)

# Mindestversion ist das macOS, auf dem gebaut und getestet wird; wer eine
# aeltere braucht, baut selbst (Variable vorher setzen)
MACOSX_DEPLOYMENT_TARGET=${MACOSX_DEPLOYMENT_TARGET:-$(sw_vers -productVersion | cut -d. -f1).0}
export MACOSX_DEPLOYMENT_TARGET

QTDIR=; APP=
if   [ -d "$ROOT/apps/amicloud-commander-qt" ]; then
    NAME=AmiCloud; TOOLS="amicloud amicloud-shell amicloud-sync"
    QTDIR=amicloud-commander-qt; TARGET=amicloud-commander; APP="AmiCloud Commander"
elif [ -d "$ROOT/apps/amivcs-gui-qt" ]; then
    NAME=AmiVCS; TOOLS=amivcs
    QTDIR=amivcs-gui-qt; TARGET=amivcs-gui; APP="AmiVCS GUI"
elif [ -d "$ROOT/apps/amiowncloud-sync" ]; then
    NAME=AmiOwnCloud; TOOLS=amiowncloud-sync
else
    echo "unbekanntes Projekt: $ROOT" >&2; exit 1
fi
VERSION=$(sed -n 's/^#define AC_VERSION "\([^"]*\)".*/\1/p' \
          "$ROOT/core/libcloudcore/include/cloudcore/version.h")
BASE="$NAME-$VERSION-macOS"
STAGE="$ROOT/build/mac-package/$BASE"
rm -rf "$ROOT/build/mac-package"
mkdir -p "$STAGE/Tools"

for t in $TOOLS; do
    make -C "$ROOT/apps/$t" -f Makefile.pc
    cp "$ROOT/bin/pc/$t" "$STAGE/Tools/"
done

if [ -n "$APP" ]; then
    cmake -S "$ROOT/apps/$QTDIR" -B "$ROOT/build/$QTDIR-package" -DCMAKE_BUILD_TYPE=Release
    cmake --build "$ROOT/build/$QTDIR-package" --target "$TARGET" -j 4
    B="$STAGE/$APP.app"
    cp -R "$ROOT/bin/pc/$APP.app" "$STAGE/"
    macdeployqt "$B" -always-overwrite 2>&1 | grep -v "QtPdf\|QtSvg\|using QList" || true
    # SVG/PDF brauchen die Programme nicht
    rm -f "$B/Contents/PlugIns/imageformats/libqsvg.dylib" \
          "$B/Contents/PlugIns/imageformats/libqpdf.dylib" \
          "$B/Contents/PlugIns/iconengines/libqsvgicon.dylib"
    rmdir "$B/Contents/PlugIns/iconengines" 2>/dev/null || true
    plutil -replace LSMinimumSystemVersion -string "$MACOSX_DEPLOYMENT_TARGET" "$B/Contents/Info.plist"
    # Suchpfade auf das Qt dieses Rechners entfernen, nur das Bundle bleibt
    EXE="$B/Contents/MacOS/$APP"
    otool -l "$EXE" | awk '/LC_RPATH/{f=1} f&&/ path /{print $2; f=0}' | while read -r rp; do
        case $rp in /*) install_name_tool -delete_rpath "$rp" "$EXE" ;; esac
    done
    otool -l "$EXE" | grep -q 'path @executable_path/../Frameworks' ||
        install_name_tool -add_rpath @executable_path/../Frameworks "$EXE"
    codesign --force --deep --sign - "$B"
    codesign --verify --deep --strict "$B"
fi

# Pruefen: nur System und Bundle, Mindestversion stimmt
find "$STAGE" -type f \( -perm -u+x -o -name '*.dylib' \) | while read -r f; do
    if otool -L "$f" | grep '^	' | grep -v '^	\(/usr/lib/\|/System/\|@\)' ||
       otool -l "$f" | grep -A2 LC_RPATH | grep ' path /'; then
        echo "verweist nach aussen: $f" >&2; exit 1
    fi
done
for f in "$STAGE"/Tools/* ${APP:+"$STAGE/$APP.app/Contents/MacOS/$APP"}; do
    m=$(otool -l "$f" | awk '/minos/{print $2; exit}')
    [ "$m" = "$MACOSX_DEPLOYMENT_TARGET" ] ||
        { echo "$f verlangt macOS $m (alte Objektdateien?)" >&2; exit 1; }
done

cp "$ROOT/LICENSE" "$STAGE/LICENSE.txt"
{
    echo "$NAME $VERSION fuer macOS (Apple Silicon, ab macOS ${MACOSX_DEPLOYMENT_TARGET%.0})"
    echo
    [ -z "$APP" ] || printf '%s\n\n' "$APP: nach Programme ziehen."
    echo "Tools: Kommandozeilenprogramme ($TOOLS)."
    echo "In einen Ordner im Suchpfad kopieren, z. B. /usr/local/bin."
    echo
    echo "Nichts davon ist bei Apple signiert. Beim ersten Start unter"
    echo "Systemeinstellungen > Datenschutz & Sicherheit freigeben, fuer die"
    echo "Kommandozeilenprogramme geht nach dem Kopieren auch:"
    echo "  xattr -d com.apple.quarantine <Programm>"
    echo
    echo "Experimentell, Benutzung auf eigene Gefahr. Lizenz: GPL-3.0-or-later."
    echo "Quellen und Handbuch: https://github.com/dangelrk/$NAME"
} > "$STAGE/LIESMICH.txt"

if [ -n "$APP" ]; then
    ln -s /Applications "$STAGE/Programme"
    rm -f "$OUT/$BASE.dmg"
    hdiutil create -volname "$NAME $VERSION" -srcfolder "$STAGE" -ov -format UDZO \
        -fs HFS+ "$OUT/$BASE.dmg" >/dev/null
    echo "$OUT/$BASE.dmg"
else
    COPYFILE_DISABLE=1 tar --no-xattrs -C "$ROOT/build/mac-package" -czf "$OUT/$BASE.tar.gz" "$BASE"
    echo "$OUT/$BASE.tar.gz"
fi
