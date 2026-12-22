# What was tested in 1.0

[Handheld capture sheet](../media/screenshots/handheld.jpg) · [Release file digests](1.0/release-files) · [Build instructions](../docs/BUILD.md)

These are stored results from Smart Pro S release testing and desktop checks. They describe different runs. The campaign automation used a separate instrumented build.

| Check | Observed result |
| --- | --- |
| [ARM checks](1.0/arm-checks.txt) and [campaign logic](1.0/arm-jury.txt) | 84/84 adaptive combat runs, campaign checks and backup recovery passed |
| [Offscreen campaign](1.0/arm-verify.txt) | Seven chapters, 6,433 frames, all four music bits set, GL status 0 |
| [Clock changes](1.0/clocks.txt) and [knockdown](1.0/floor.txt) | Seven impact events across timing scenarios. Ignored recovery and successful recovery both exercised |
| [Sampled grip geometry](1.0/poseAudit) | 6,782 hand poses, zero reported overlaps or shaft intrusions |

## Crowded battle timing

Run `python3 tools/pace.py` from the root. The raw `pace-base*` files are Fanar and `pace-second*` are 1.0. Two runs per version, the first eight frames per scene per run excluded. The measurements include update and offscreen GPU completion. Physical display presentation is outside this measurement.

| Scene | Samples per build | Fanar p95 ms | 1.0 p95 ms | Fanar over 33.33 ms | 1.0 over 33.33 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| Palace of Embers | 704 | 29.31 | 28.66 | 3 | 6 |
| Tower of Alhamra | 704 | 30.69 | 30.22 | 17 | 12 |
| Rain Court | 704 | 32.62 | 32.34 | 31 | 21 |
| Combined | 2,112 | 31.17 | 30.83 | 51 | 39 |

Small differences can vary between runs. The measurements leave room for stutters, especially in Rain Court. The automated run did not include manual button testing or speaker listening. Inspect movement and sound on the device before judging either.

## Repeat a comparison

After [preparing the source](../docs/BUILD.md) on macOS with SDL2 headers installed under `/opt/homebrew/include/SDL2`, use two source directories with the private header present in each. The last argument must be a fresh directory.

```sh
mkdir -p build
sh .agents/skills/sword-animation-review/scripts/run.sh /path/to/baseline/src src build/duel-review
```

Look at the raw logs before using the summary. A check with zero samples gives no evidence. Follow the [device review checklist](../.agents/skills/trimui-game-qa/references/rose.md) and watch the same exchange at normal speed.
