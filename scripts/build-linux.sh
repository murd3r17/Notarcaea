#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
SFML="sfml/linux64"

if [ ! -d "$SFML/lib" ]; then
    echo "Bundled SFML not found. Run: bash scripts/copy-sfml-linux.sh" >&2
    exit 1
fi

g++ -std=c++17 -Wall -Wextra -O2 \
    main.cpp parser.cpp userdata.cpp utils.cpp jsoncpp.cpp \
    -o notarcaea \
    -I"$SFML/include" \
    -L"$SFML/lib" \
    -Wl,-rpath,'$ORIGIN/sfml/linux64/lib' \
    -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

echo "Built ./notarcaea (uses bundled SFML in sfml/linux64)"
