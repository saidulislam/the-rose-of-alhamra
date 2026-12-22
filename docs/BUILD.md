# Build The Rose of Alhamra

[Just here to play? Install the prepared ZIP.](INSTALL.md) The release contains a native AArch64 Linux executable. No compiler or additional downloads are required on a compatible handheld.

## Check a clean checkout

Run from the repository root with Python 3. The first command checks the 42 payload files against their release hashes, the ZIP contents, the twelve WAV effects against the game samples and the four track formats and lengths. The second checks the archive, trailer and recording hashes.

```sh
python3 tools/verify.py
shasum -a 256 -c SHA256SUMS
python3 tools/pace.py
```

The runtime starts in [storm.c](../src/storm.c). Most subsystems live in headers included in the same translation unit. The [game](../game) directory holds the runtime assets, notices and exact release binary. Work in `build/` for experiments. Avoid putting test saves in the release tree.

## Rebuild the arm64 executable

The tested build host was an Apple Silicon Mac. The build uses Zig 0.13.0, SDL 2.26.5 headers and compatible AArch64 target libraries for SDL2 and Mali from a development environment for the Smart Pro S. Use absolute paths. The SDL include directory contains `SDL.h`. The library directory must contain `libSDL2.so` and `libmali.so`. Desktop libraries cannot replace these.

1. Obtain the [T.C. Sword pack from its publisher](../src/opalmotion/README.md) under the applicable license. The converter checks the archive digest. Keep that ZIP outside the repository.
2. Set the paths below and run the converter once. It creates the private `src/tcstage.h`. This generated dependency and the device libraries are deliberately excluded from Git.
3. Build and compare. The default target is `aarch64-linux-gnu.2.27` with Cortex-A55 optimization. The script writes `build/rescue` and leaves the release untouched.

```sh
export SDL_INCLUDE="/absolute/path/to/SDL-release-2.26.5/include"
export TRIMUI_LIB="/absolute/path/to/target/lib"
export ZIG="/absolute/path/to/zig"
python3.11 -m venv .motion
.motion/bin/python -m pip install bpy==4.5.3 numpy==1.26.4
.motion/bin/python src/opalmotion/bake.py /absolute/path/to/MCO_TC_Sword_Free_Pack_01.zip
sh tools/build.sh
python3 tools/verify.py --rebuilt
```

A byte match was achieved with the original toolchain. Toolchain or library changes may affect the digest. Review differences before distributing a build.

## Iterate without disturbing a campaign

```sh
sh tools/test.sh
sh tools/bake.sh
python3 tools/package.py
```

The Mac test harness uses Clang and the Apple linker. It runs the simulation, feature, knockdown and clock suites in a fresh temporary directory under `build`. The bake script regenerates `tracks.h` and `framing.h` in a separate directory and reports differences. Review those diffs before copying intentional updates to `src/` and rebuilding. Both headers ship in Git.

The packager uses the release manifest as a list of filenames and substitutes the new executable. It writes `build/Alhamra-local.zip`. Install only on a backed-up test card. A local build uses the same app folder and save names as the release. [Check the upgrade procedure](INSTALL.md) first.

[QA and measurements](../qa/README.md) · [Grip fitting](../src/atelier/README.md) · [Fencing data](../harmony/README.md) · [Trailer tools](../tools/film/README.md)
