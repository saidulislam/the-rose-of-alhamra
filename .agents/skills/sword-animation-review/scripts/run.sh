#!/bin/sh
# Builds local gameplay source. Use with trusted Rose builds on the Mac.
set -eu
test "$#" = 3 || { echo 'usage: sh run.sh BASE_SOURCE NEW_SOURCE UNUSED_OUTPUT_DIR' >&2; exit 2; }
me=$(cd "$(dirname "$0")" && pwd)
base=$(cd "$1" && pwd)
new=$(cd "$2" && pwd)
mkdir "$3"
cd "$3"
for version in baseline candidate;do
 source_dir="$base"
 if [ "$version" = candidate ];then source_dir="$new";fi
 clang -w -O2 -ffast-math -I"$source_dir" -I"$source_dir/../SDL-release-2.26.5/include" -I/opt/homebrew/include/SDL2 -Wl,-dead_strip -Wl,-undefined,dynamic_lookup "$me/trace.c" -o "$version"
 "./$version" >"$version.log" 2>"$version.err" || { tail -8 "$version.log";cat "$version.err";exit 1; }
 tail -4 "$version.log"
 grep '^sim ' "$version.log" >"$version.sim"
done
python3 "$me/compare.py"
python3 "$me/stats.py" baseline candidate
