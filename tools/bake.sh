#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
: "${SDL_INCLUDE:=/opt/homebrew/include/SDL2}"
mkdir -p build
d=$(mktemp -d "$PWD/build/bake.XXXXXXXX")
cp src/*.h src/storm.c src/finesse.c src/frame-fit.c "$d/"
for name in finesse frame-fit; do
 clang -w -O2 -ffast-math -I"$d" -I"$SDL_INCLUDE" -Wl,-dead_strip -Wl,-undefined,dynamic_lookup "$d/$name.c" -o "$d/$name"
 header=tracks
 if [ "$name" = frame-fit ]; then header=framing; fi
 "$d/$name" >"$d/$header.tmp"
 test -s "$d/$header.tmp"
 mv "$d/$header.tmp" "$d/$header.h"
 if cmp -s "src/$header.h" "$d/$header.h"; then echo "$header.h matched"; else echo "Review $d/$header.h"; fi
done
