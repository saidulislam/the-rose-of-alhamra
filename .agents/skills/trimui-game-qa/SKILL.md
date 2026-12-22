---
name: trimui-game-qa
description: Compare game builds on a TrimUI handheld, diagnose animation or frame pacing regressions, and verify save-safe deployment. Use for on-device game QA, reproducible combat replays, and The Rose of Alhamra release checks.
---

# TrimUI game QA

Identify the active build from the actual launcher, binary digest and running process. Staging a new executable can leave an earlier process in memory. Identify the baseline unambiguously before comparing. Avoid reusing an old directory by accident. Check at least the main source, assets and baked pose hashes against the intended branch. A copied proof directory contains stale evidence until each check runs again.

For The Rose of Alhamra read [the project workflow](references/rose.md). For other projects discover the project's equivalents before invoking any commands.

## Make a comparison meaningful

* Reproduce the reported moment with the same controls, starting state, camera, settings, build options and device. Preserve the baseline clip and raw logs. Pick a falsifiable target, e.g. no visible finger penetration during the bind at normal speed. Check the contact, the transition leading into it and the recovery.
* For a two-handed grip inspect both thumb webs, opposing palm normals relative to the handle, wrist bends, finger overlap and pommel clearance from the front, side and over the shoulder. Judge against the supplied pose in its own sword frame. World-space palm direction changes through a cut.
* Measure per-tick root and tip motion, sole slip while weighted, second differences in weapon position and pair contact gaps. Separate impacts, dash, recovery and ordinary gait. Inspect outliers even if the median improves. A contact test can pass while the silhouette still looks awkward.
* For branching stories replay the cheapest path, skilled path and one failure. Resume each irreversible choice after a cold load. Verify that practice, replays and previews leave the real journey untouched. Check cue timing with and without assist and reduced effects. Confirm the ending reflects actual recorded decisions.
* Check normal speed footage first. Use slow motion to diagnose problems. Show changes with the same crop and timing. Label mixed audio, offscreen GPU output, automated inputs and any edits. Reserve controller, speaker and physical display claims for direct tests.

## Compare performance

Use fixed simulation ticks. On a skipped frame advance the pose needed for gameplay while suppressing render-only geometry. Empty the batch before starting reflection passes. Time with GPU completion and without encoding, readback or deliberate waits. Log renderer, resolution and thermal state. Alternate the two builds on the same device. Compare scene-specific median, p95, p99 and missed frames. Treat changes near run-to-run variation as inconclusive.

For paired Rose timing logs run `python3 scripts/compare.py OLD.log NEW.log --frames 505 --warmup 8`. It checks scene and pose alignment, rejects incomplete logs and reports frame times. Adapt frame count to the test. The script never writes to the handheld.

## Protect the player

Use the selected serial explicitly. Verify the keep-awake mechanism if requested, monitor real brightness, battery and temperature, and preserve existing wake locks. Isolate test saves, file names and audio. Serialize work on one GPU. Check free space before capture. Hash both sides of the transfer before deleting temporary capture files.

Before authorized staging, check the current config and duplicate both saves off the card. Compare all shared assets, including music. Upload a separate binary and launcher. Verify the executable and shell syntax before swapping the config on the same filesystem. If the save or launcher changes during staging, stop the swap and recheck. Confirm the running process, saves and brightness afterward. Report separately what was staged, what ran and what still needs human review.
