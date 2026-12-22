#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
: "${SDL_INCLUDE:=/opt/homebrew/include/SDL2}"
: "${CC:=clang}"
test -s src/tcstage.h || { echo "See docs/BUILD.md for the offline motion bake." >&2; exit 1; }
mkdir -p build
d=$(mktemp -d "$PWD/build/tests.XXXXXXXX")
echo "Logs in $d"
for name in extra feature-tests floorcheck clocktest; do
 "$CC" -w -O2 -ffast-math -Isrc -I"$SDL_INCLUDE" -Wl,-dead_strip -Wl,-undefined,dynamic_lookup "src/$name.c" -o "$d/$name"
 (cd "$d"; "./$name" >"$name.log"; tail -3 "$name.log")
done
