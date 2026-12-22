#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
: "${ZIG:=zig}"
: "${SDL_INCLUDE:?Set SDL_INCLUDE to the directory containing SDL.h}"
: "${TRIMUI_LIB:?Set TRIMUI_LIB to the device SDK library directory}"
[ -s src/tcstage.h ] || { echo "Generate src/tcstage.h first. See docs/BUILD.md." >&2; exit 1; }
test -f "$TRIMUI_LIB/libSDL2.so" && test -f "$TRIMUI_LIB/libmali.so" || { echo "Missing ARM libraries" >&2; exit 1; }
mkdir -p build
cd src
"$ZIG" cc -target aarch64-linux-gnu.2.27 -s -mcpu=cortex_a55 -O3 -ffast-math -I"$SDL_INCLUDE" storm.c -L"$TRIMUI_LIB" -lSDL2 -lmali -lm -o ../build/rescue
file ../build/rescue
