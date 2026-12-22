# Two Turns of Blue Silk

[Shareable MP4](../../media/video/Trailer.mp4) · [English subtitles](../../media/video/Trailer.en.srt) · [Full-quality release](https://github.com/saidulislam/the-rose-of-alhamra/releases/tag/v1.0) · [Credits](../../CREDITS.md)

The 96-second launch edit uses scripted desktop footage from seven chapters, separate camera passes, animated silk and titles. The edit hides the HUD and changes timing, lighting and framing. The release includes a separate seven-duel gameplay recording.

[scenes.py](scenes.py) holds the edit. [camera.py](camera.py) and [angle.h](angle.h) drive the closer shots. [picture.py](picture.py) builds the frames. [mix.py](mix.py) brings back Humming at the title after Dancing in the Sand, the drum passage of Breeze of the Red Sea and the final rush of Flowers. The game dialogue, two taps, bells and steel have their own space in the mix. [sound.sh](sound.sh) measures loudness before the final pass. [export.sh](export.sh) adds a selectable English subtitle stream.

## Recreate a working edit

These are production scripts for an Apple Silicon Mac with APFS. Start with the [game build prerequisites](../../docs/BUILD.md) and a generated `src/tcstage.h`. Install Clang, Homebrew SDL2, jpeg-turbo, FFmpeg and FFprobe. Set `ANGLE_DIR` to the folder containing compatible `libEGL.dylib` and `libGLESv2.dylib`. The default looks inside the Mac installation of Visual Studio Code. The edit uses system fonts including Baskerville, Athelas and Hoefler Text. Check installed fonts and allow plenty of disk space for intermediate video.

Run from the repository root with a separate Python environment. Each preparation makes a fresh edit directory under `build/`.

```sh
set -e
python3.12 -m venv .venv
. .venv/bin/activate
python -m pip install numpy scipy opencv-python pillow
edit=$(sh tools/film/prepare.sh)
cd "$edit"
bash shoot.sh binds story
bash faces.sh
bash angle.sh
bash render.sh
bash sound.sh
bash export.sh
bash verify.sh
```

Look in `../outputs` relative to the edit directory. This reconstruction uses the packaged backdrop in place of the original high-resolution working art. Fonts, encoders and renderers can change the result. The released films are the original exports. Review the first and last frames of each cut, lip and head motion, contact sounds and caption timings in the encoded version.
