#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LINUX="$ROOT/sfml/linux64"

mkdir -p "$LINUX/include" "$LINUX/lib"

cp -a /usr/local/include/SFML "$LINUX/include/"

for lib in audio graphics system window; do
    cp -a "/usr/local/lib/libsfml-${lib}.so.2.6.2" "$LINUX/lib/"
    ln -sfn "libsfml-${lib}.so.2.6.2" "$LINUX/lib/libsfml-${lib}.so.2.6"
    ln -sfn "libsfml-${lib}.so.2.6" "$LINUX/lib/libsfml-${lib}.so"
done

echo "Linux SFML 2.6.2 copied to $LINUX"
ls -la "$LINUX/lib"
