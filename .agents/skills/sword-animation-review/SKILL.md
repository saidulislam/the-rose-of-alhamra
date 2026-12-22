---
name: sword-animation-review
description: Evaluate sword-fighting animation in a game using matched combat replays, pose traces and reference imagery. Use for grip and wrist orientation, planted feet, blade collisions, transitions and finisher reviews.
---

# Sword animation review

Recreate the same attack against the same defender in both builds. Capture guard, anticipation, first contact, release, hit reaction, recovery and the next input. Include a shot showing the full figure, a side view of the hilt and a view along the blade. Examine normal speed first, then individual frames with the trail and impact flash disabled.

## Trace the cause

* Reconstruct both wrists in the hilt's local axes. Follow the guard and pommel, thumb and index web, knuckles and forearm twist across the entire arc. Check that the palms wrap inward in a neutral two-hand guard, leaving the wrists free to follow the cut. Compare with the supplied references for that pose. Avoid pinning either palm to world up or changing the wrist alone to fix a shoulder error.
* Look for planted-foot drift in world space and abrupt reversals in the hip, hilt and tip. Keep blade contact pinned while a hand recoils. Transfer weight from pelvis through the lead foot. Check the last two frames of recovery against the first pose of the next combo, dodge, block or spell.
* Preserve one simulation clock for contact, damage and audio. Compare input, HP, hit mask and parries. For visual-only fixes, test tip and hilt coordinates on attack ticks as well. Split character movement, camera shake, particle motion and frame drops when diagnosing a jerk.
* Report which poses changed and what remained awkward. Give the frame number of the worst regression. Contact checks miss texture seams, stiff poses, floating garments, disconnected joints and implausible grips.

## The Rose of Alhamra

On macOS run `sh scripts/run.sh BASE_SOURCE NEW_SOURCE UNUSED_OUTPUT_DIR` from this skill folder with two trusted source trees containing storm.c and baked tracks. It compiles a host harness in a new output folder. It never connects to the device. The harness needs a compatible Rose simulation and SDL2 headers. Read scripts/trace.c to adapt it to other engines.

Three input patterns cover each of seven chapters. The result separates exact simulation outcomes from floating point differences in weapon geometry. A nonzero exit warrants reading the raw logs. Statistics measure second differences of positions in mm per tick squared, not real-world force. Compare the 95th and 99th percentiles for the whole set, each chapter, recovery and dash. Preserve intentional contact impulses. Recheck outliers on visible footage. A zero sample count is untested, even when the violation counter is zero.

## Check the head against the collar

Watch both speakers through complete lines and the shared reaction in matching camera cuts. Track yaw, pitch and roll through the full sequence. Compare skull centre in collar coordinates, head turns in world space and chest turns at the same ticks. Count reversals and check for any full turn being interpolated through the neck. Identify teleports and hard cuts separately. Recheck the most improved and most regressed finishers before accepting a fix.

For the Sukun source tree run `python3 testing/headtrack.py ../rosefajr baseline` and `python3 testing/headtrack.py . candidate` in a fresh build with a proofs directory. Then run `python3 testing/neckcheck.py proofs/baseline/trace proofs/candidate/trace`. The comparison thresholds describe the Fajr to Sukun change only. Later releases should check for regressions against Sukun. The host test samples every simulation tick. Skipped display frames, eye contact and collar clipping still need footage review.
