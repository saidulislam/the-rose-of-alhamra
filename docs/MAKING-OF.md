# What we learned making The Rose of Alhamra

*Development notes for game authors · A game by Saidul Islam*

![Rain Court](../media/screenshots/rain.jpg)

## Give the player a reason to listen

The first pitch was simple. A prince comes home, discovers the princess has been taken and goes after her. The most useful writing question was **what has Layla already done by the time Zayd arrives?**

She spilled his tea on purpose. The footprints give him a direction. Later, she taps their song into a pipe. Someone replies too quickly, and she knows who it is. A line in [her third letter](../src/letters.h) does the work of a flashback.

> You always rush the last two notes.

That detail gave the sound mix a job. Leave enough space around a small signal for the player to hear two people recognizing each other. Then bring the opening hum back at the tower. If you are writing a rescue, give the missing person a verb in every chapter. Let their choices change what the player sees, hears or can do.

## Make one fight tell the truth

Rain Court became a useful test because the bright floor makes sliding feet conspicuous and a fast exchange can obscure a bad grip. Take one approach, one parry, one miss and one recovery. Record identical input and camera passes before and after a change. Watch the entire exchange at normal speed on the target screen. Only then step through the bad interval.

One recurring mistake was judging a new costume and a new pose in the same image. A clasp could look better while the fingers still appeared to cradle the hilt. Keep the costume and light fixed for a grip review. Check the thumb against the index finger, the heel of each palm against the handle, the knuckle arc and the line from the wrist to the elbow. Orbit the guard, repeat with the blade overhead and look again just after contact. The silhouette can expose a floating palm that a collision test accepts.

The [hand studies](../src/atelier) fit a rigged mesh around the grip. [The runtime](../src/formed-render.h) selects a level of detail and applies the pose. Our audit counted 6,782 sampled hand poses. It can tell us where geometry went through the shaft. It cannot tell us whether Zayd looks strong enough to hold a sword.

## Separate the actor, the camera and the clock

A one-second head snap can spoil an entire reunion. Lock the camera and compare the nose to the collar. Then freeze the character and replay the camera pass. If both look smooth alone, inspect the cut, the idle-to-acting transition and the time step. Carry the last pose into the next shot and let the eyes lead a small turn. Check the head again against the shoulder at the actual playback speed.

The same principle applies to cloth. A scarf with an angular first bend reads like a rigid handle. Inspect the attachment in profile while the actor stands still, then during a turn and a sudden stop. A fine weave will only make a broken silhouette easier to see.

For combat, mark the frame where the blades should meet. Put the contact, sound and damage on one simulation timeline. Look for a brief resistance and a believable path back into guard. Compare the feet before and after slowing down a finisher. [The clock tests](../src/clocktest.c) deliberately vary presentation cadence.

## Know what the recording contains

The [paired fencing data](../harmony/README.md) supplies shared timing and body landmarks. It lacks finger rotations and sword endpoints. The [stock sword performance](../src/opalmotion/README.md) adds motion to the upper body. The [kendo study](../KENDO.md) informs spacing. The game still has to solve the weapons and feet. Write down which actor, joints and props each source actually tracks before promising what the result can show.

## Spend time where players feel it

We retained static floor geometry in the last three chapters. In two matched runs per build, frames over 33.33 ms fell from 51 to 39 across 2,112 samples. Palace of Embers actually went from three late samples to six. Always publish the per-scene result alongside the total. [Measurement details](../qa/README.md)

A second useful distinction was giving **A** and **Y** different promises. A resumes your own story. Y lets you visit a chapter. That made it possible to revisit a favorite duel or reproduce a problem without sacrificing a checkpoint. It also made testing safer.

## A small production kit

| Question | Tool or technique |
| --- | --- |
| Can we reproduce a hit? | [Sword review skill](../.agents/skills/sword-animation-review/SKILL.md), Clang host harness and paired traces |
| Can the handheld keep up? | [TrimUI QA skill](../.agents/skills/trimui-game-qa/SKILL.md), matched scenarios and [frame analysis](../tools/pace.py) |
| What work can leave the frame loop? | Python, Blender, NumPy and SciPy for offline fitting, then [C header generation](../tools/bake.sh) |
| Where should the music change? | [Cue map](../SCORE.md), four stereo recordings, short overlaps and reduced levels around speech |
| Can someone else play this build? | [Manifest verification](../tools/verify.py), a clean card layout and a documented backup path |
| Can the trailer tell the story in a minute and a half? | [Camera passes, editing, mix and captions](../tools/film/README.md) with FFmpeg and Python |

If you borrow one habit, keep the first clip that made you wince. Give the next build the same camera, input and time budget. Ask another player what caught their eye before telling them what changed.
