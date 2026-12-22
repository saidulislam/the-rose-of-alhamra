# The sound of Alhamra

[Download all four masters and twelve effects as WAV](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-Audio.zip) · [Chapter cue sheet](../SCORE.md) · [Usage notes](../RIGHTS.md)

Saidul Islam supplied these four Suno recordings. The public stereo WAVs preserve the original samples at 48 kHz and 16 bits. The in-game copies in `game/tarab0.pcm` through `tarab3.pcm` use 24 kHz mono.

| Recording | Length | Listen for |
| --- | ---: | --- |
| [Humming](score/01-Humming.wav) | 1:10 | Layla’s wordless melody. Its return connects the first clue to the reunion. |
| [Dancing in the Sand](score/02-Dancing-in-the-Sand.wav) | 2:26 | The quick flute replies that carry the first draw and the waterworks. |
| [Breeze of the Red Sea](score/03-Breeze-of-the-Red-Sea.wav) | 3:00 | The contrast between a sparse approach and a fight under pressure. |
| [Flowers](score/04-Flowers.wav) | 2:36 | The drum break in the keep and the strings after the rescue. |

[tarab.h](../src/tarab.h) defines 21 cues in milliseconds. Each row names an entry, pulse, loop return, end, overlap and fade. The mixer starts the incoming loop early enough to land on its return point. A sword impact briefly lowers the score so the ring comes through.

## Effects

[fx00 through fx11](effects) follow the runtime sample indices. To wrap the shipped PCM as mono 16-bit WAV again, run `python3 tools/effects.py` from the root. It overwrites those twelve exports. The verification script compares the samples directly.

With NumPy installed, `python3 tools/steel.py` writes synthesis experiments to `build/steel/`. Listen to the moving air in [fx00](effects/fx00.wav), the high ringing contact in [fx02](effects/fx02.wav) and the heavier strike in [fx10](effects/fx10.wav). The game also synthesizes layers in [saber_audio.h](../src/saber_audio.h). The WAV collection covers the stored effects. Live mixing, dialogue and room response happen separately.
