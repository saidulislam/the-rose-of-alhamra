# Sword performance

## Source and credit

[Motus Digital / MoCap Online](https://mocaponline.itch.io/free-3d-sword-animation-pack) supplies the T.C. Sword Animation Free Pack. [The studio credits Tony Cross](https://mocaponline.com/blogs/mocap-news/tc-sword-animations) with organizing the shoot and performing in it. The studio describes a professional optical session. It does not list the performer of each individual file.

The game uses the MotusMan v5 FBX sword combo, ready idle, armed walk in place and armed run in place. These are licensed stock performances. No bespoke shoot was commissioned. The player and opponents retain their own meshes, weapons, gameplay timing and contact constraints.

The motion data belongs to Motus Digital, LLC. Consult the [current license](https://mocaponline.com/pages/licensing) for commercial limits and [AI usage terms](https://mocaponline.com/pages/ai-usage-permit) before changing the pipeline. Keep the pack, FBX files and generated tcstage.h private. Distribute only the finished game and code that does not expose these files. This build uses conventional offline Blender forward kinematics and deterministic NumPy operations. The converter does not run an AI model or send the clips to a service.

## Build the local header

Download MCO_TC_Sword_Free_Pack_01.zip directly from the publisher link above. Leave it compressed. The script verifies the original ZIP against SHA-256 3fc010f2fc31b50974343469e295d3055723c1cad174817497f50a3a56c39852. Use Python 3.11 on the build host and set the SDK environment variables in the [build guide](../../docs/BUILD.md). From the repository root run

```sh
python3.11 -m venv .motion
.motion/bin/python -m pip install bpy==4.5.3 numpy==1.26.4
.motion/bin/python src/opalmotion/bake.py /path/to/MCO_TC_Sword_Free_Pack_01.zip
sh tools/bake.sh
sh tools/build.sh
```

The local tcstage.h is a build dependency. If the choreography, solver or actors have changed, run `sh tools/bake.sh` and review the generated headers before copying them into src and rebuilding. The release includes tracks.h and framing.h. Only tcstage.h needs to be regenerated for an unchanged build. The FBX pack is unnecessary at runtime.

## What is animated

* The resting guard brings the tip up. As Zayd accelerates, his sword moves across the body. The walk and run blend by movement speed and are synchronized to the game's foot clock. The guard base angles and height are hand tuned. Capture contributes the changing shoulder, pelvis, hand height, roll, grip travel and balance. Foot anchors still use the previous gait planner.
* The converter finds separated peaks in weapon-hand speed, aligns them with the game's impact clock and derives bounded deviations for a falling stroke, return and power accent. These drive Zayd's first two normal swings and the torso of his turn. The straight lunging thrust retains its original animation. Enemy swings use the same system except Bashir’s straight thrust.
* All seven named finishers use upper-body and pelvis motion for Zayd. The grip arcs blend in during the wind-up and recovery. The thrust and spin have smaller grip adjustments to preserve the intended direction. Authored contacts, the paired wrist solver, planted feet and inverse kinematics remain active. The seven finishers are choreographed scenes that share the same stock performance source.
* The game blends these layers with its earlier animation, including the CMU gait and secondary movement. Neither raw skeleton playback nor the studio's model is part of the game.
