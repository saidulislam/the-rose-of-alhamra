# Skin and grip data

The hand mesh, skeleton and vertex weights come from the MakeHuman Community HM08 core assets. The project explicitly released these assets under CC0 1.0. See the [license](https://www.makehumancommunity.org/about/license.html), the [repository license](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/LICENSE.md) and the included LICENSE.ASSETS.md. The asset metadata credits Data Collection AB, Joel Palmius and Jonas Hauquier. The project documents their rights and license. We cannot verify which individual modelled each feature or the sculpting tool used.

## Source assets

* [HM08 base geometry](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data/3dobjs/base.obj)
* [Default skeleton](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data/rigs/default.mhskel)
* [Default skin weights](https://github.com/makehumancommunity/makehuman/blob/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data/rigs/default_weights.mhw)

Only the hand enters this build. No third-party clothing, animation, MakeHuman program source or unrelated body geometry is included. The shipped game reads the baked data in its executable and needs no additional installation.

## Grip studies

The runtime headers are already baked. The scripts here preserve the fitting experiments. For a local study, save the three pinned assets above in this directory as `base.obj`, `skeleton.json` and `weights.json`, respectively. Use a separate working copy and Python with NumPy, SciPy and bpy. Some experiments overwrite intermediate files.

The finger targets in [pose.py](pose.py) fit the hand to the hilt. [decor.py](decor.py) binds the leather appliqué, [knuckle.py](knuckle.py) bakes joint relief and [reduce.py](reduce.py) produces lighter versions. [formed-render.h](../formed-render.h) handles pressure, wrist travel and level selection together with [arms.h](../arms.h). Open gestures use a separate rig.

[Release geometry audit](../../qa/1.0/poseAudit) · [Regression checks](../../qa/README.md)
