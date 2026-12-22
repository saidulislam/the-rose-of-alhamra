#!/bin/sh
# Stage the original Mac shot scripts in a disposable layout.
set -eu
cd "$(dirname "$0")/../.."
test -s src/tcstage.h || { echo 'See docs/BUILD.md first'; exit 1; }
mkdir -p build
base=$(mktemp -d "$PWD/build/film.XXXXXXXX")
d="$base/launchfilm"
w="$base/work/rosefinal"
mkdir -p "$base/outputs" "$d" "$w/movie" "$w/proofs/pairs" "$w/Apps" "$base/work/rosethuraya/proofs"
lib="${ANGLE_DIR:-/Applications/Visual Studio Code.app/Contents/Frameworks/Electron Framework.framework/Versions/Current/Libraries}"
for name in libEGL.dylib libGLESv2.dylib; do
 test -f "$lib/$name"
 ln -s "$lib/$name" "$d/$name"
done
cp tools/film/* "$d/"
cp src/*.h src/storm.c tools/film/stage.py "$w/"
cp tools/film/desktop.h "$w/movie/"
cp tools/film/pairs.h "$w/proofs/pairs/grounddemo.h"
cp tools/film/compile.sh "$base/work/rosethuraya/proofs/"
ln -s "$PWD/game" "$w/Apps/Nara"
ln -s "$PWD/audio/score" "$d/music"
(cd "$d" && clang++ -std=c++17 -O3 -ffast-math -dynamiclib silk.cpp -o silk.dylib)
echo "$d"
