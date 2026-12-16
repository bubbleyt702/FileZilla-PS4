#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 3 ]]; then
  echo "Usage: $0 <FileZilla-Wine-Setup.zip> <Wine-binary> <prefix-output-dir>" >&2
  exit 2
fi

BUNDLE_ZIP="$(realpath "$1")"
WINE_BIN="$(realpath "$2")"
PREFIX="$(mkdir -p "$3" && cd "$3" && pwd)"
ROOT="$(cd "$(dirname "$0")" && pwd)"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

[[ -s "$BUNDLE_ZIP" ]] || { echo "Bundle ZIP not found: $BUNDLE_ZIP" >&2; exit 1; }
[[ -x "$WINE_BIN" ]] || { echo "Wine binary is not executable: $WINE_BIN" >&2; exit 1; }
command -v unzip >/dev/null

unzip -q "$BUNDLE_ZIP" -d "$WORK/bundle"
ARCHIVE="$WORK/bundle/portable/FileZilla-portable.zip"
[[ -s "$ARCHIVE" ]] || { echo "Bundle is missing portable/FileZilla-portable.zip" >&2; exit 1; }

mkdir -p "$PREFIX/drive_c/Apps/FileZilla"
USER=prospero LOGNAME=prospero WINEARCH=win64 \
WINEPREFIX="$PREFIX" WINEDEBUG=-all \
WINEDLLOVERRIDES='winemenubuilder.exe=d;mshtml=;mscoree=' \
"$WINE_BIN" wineboot --init

mkdir -p "$WORK/app"
unzip -q "$ARCHIVE" -d "$WORK/app"
EXE="$(find "$WORK/app" -type f -iname filezilla.exe -print -quit)"
[[ -n "$EXE" ]] || { echo "filezilla.exe was not found in the official portable archive" >&2; exit 1; }
APP_DIR="$(dirname "$EXE")"
cp -a "$APP_DIR/." "$PREFIX/drive_c/Apps/FileZilla/"
test -s "$PREFIX/drive_c/Apps/FileZilla/filezilla.exe"

echo "Prefix created: $PREFIX"
echo "FileZilla executable: C:\\Apps\\FileZilla\\filezilla.exe"
echo
echo "IMPORTANT: this prefix must be made with the host Wine build matching the Orbis-Win runtime installed on your PS4."
echo "Use Orbis-Win's pw_prefix.py push workflow and its matching wowprospero.dll to transfer it."
