# The Rose of Alhamra 1.0

Work from the repository root. [Build guide](../../../../docs/BUILD.md) · [Baseline results](../../../../qa/README.md)

1. Run `python3 tools/verify.py` and `shasum -a 256 -c SHA256SUMS` on a clean checkout. The public app path is `Apps/Alhamra`. Historical internal paths such as `Apps/Nara` refer to staging.
2. With the local motion dependency and SDK ready, run `sh tools/test.sh`, `sh tools/bake.sh` and `sh tools/build.sh`. For an unchanged build, run `python3 tools/verify.py --rebuilt`. Check the separate sword review skill for trace comparisons.
3. Build a local archive with `python3 tools/package.py`. Use an isolated card or test copy. Keep the original app, campaign, backup, settings and challenge files together. Never publish personal saves. Check launch, movement, parry, pause, volume, exit and relaunch.
4. Choose Rain Court with Y. Leave the visit and resume the campaign with A. Confirm that the visit did not advance the campaign. Check settings persistence. Compare both campaign and visit behavior when changing the launcher.
5. For performance comparisons match scene, input, camera, frame count and warmup. Compare the same measurement boundaries. Report display and offscreen timings separately. Run `python3 tools/pace.py` to read the included 1.0 measurements. Track slow frames as well as percentiles.
6. Review full-speed captures on the target screen. Check hands at blade contact, head motion against the collar, stance transitions and garment attachments. Listen to the quiet signal, dialogue and a loud impact. Record what was checked manually and what was automated.
