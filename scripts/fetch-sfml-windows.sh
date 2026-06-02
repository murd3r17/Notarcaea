#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WIN="$ROOT/sfml/win64"
TMP="${TMPDIR:-/tmp}/sfml-win-dl"
ZIP="$TMP/SFML-2.6.2-windows-gcc-13.1.0-mingw-64-bit.zip"
URL="https://github.com/SFML/SFML/releases/download/2.6.2/SFML-2.6.2-windows-gcc-13.1.0-mingw-64-bit.zip"

rm -rf "$TMP"
mkdir -p "$TMP" "$WIN"
cd "$TMP"

if [ ! -f "$ZIP" ]; then
    wget -q --show-progress -O "$ZIP" "$URL"
fi

unzip -qo "$ZIP"

SRC="$TMP/SFML-2.6.2"
rm -rf "$WIN/include" "$WIN/lib" "$WIN/bin"
mkdir -p "$WIN/include" "$WIN/lib" "$WIN/bin"

cp -a "$SRC/include/SFML" "$WIN/include/"

# MinGW import libraries and DLLs (official Windows package)
if [ -d "$SRC/lib" ]; then
    cp -a "$SRC/lib/"*.a "$WIN/lib/" 2>/dev/null || true
    cp -a "$SRC/lib/"*.lib "$WIN/lib/" 2>/dev/null || true
fi

if [ -d "$SRC/bin" ]; then
    cp -a "$SRC/bin/"*.dll "$WIN/bin/" 2>/dev/null || true
fi

echo "Windows SFML 2.6.2 copied to $WIN"
echo "lib:"
ls "$WIN/lib" | head -20
echo "bin:"
ls "$WIN/bin" | head -20
