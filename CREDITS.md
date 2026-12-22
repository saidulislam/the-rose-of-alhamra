# The Rose of Alhamra · 1.0

**Author, creator and original concept** · [Saidul Islam](https://github.com/saidulislam)

## Original score

The four recordings supplied by the game’s creator are **Humming**, **Dancing in the Sand**, **Breeze of the Red Sea** and **Flowers**. The game uses mono conversions and scene-specific playback markers from the stereo masters. See [the music guide](SCORE.md).

## Synchronized fencing movement

We adapted paired 3D pose estimates from [Harmony4D](https://huggingface.co/datasets/Jyun-Ting/Harmony4D) for the opening of each captain’s duel and the preparation for a live attack. The new fitted movement coexists with the earlier blade and performance sources described below. [Method and limits](harmony/README.md) and [MIT license](harmony/LICENSE).

## Paired movement in The Empty Step

© 2013 Yuji Yamamoto, Keiko Yokoyama, Motoki Okumura, Akifumi Kijima, Koji Kadota and Kazutoshi Gohara. [Joint Action Syntax in Japanese Martial Arts](https://doi.org/10.1371/journal.pone.0072436), PLOS ONE 8(9), e72436, [Video S1](https://doi.org/10.1371/journal.pone.0072436.s005). The [PLOS Figshare dataset](https://plos.figshare.com/articles/dataset/_Joint_Action_Syntax_in_Japanese_Martial_Arts_/787875) lists [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Keep credit, links and the notice of changes. The authors and competitors have no implied role in this game.

We measured the head and waist projections of two kendo players, then filtered, scaled and retimed the movement for part of Khalid’s duel. The sword paths, contacts and individual joint poses have separate sources. See KENDO.md.

Sahar updates the prince’s breast clasp, sash and bronze trim. The princess’s curls and veil have a new silhouette. The reunion uses indexed geometry for hair after the opening shot. Eye and cheek animation uses the existing facial mesh. 

The eight steel layers are synthesized at startup by saber_audio.h. The existing block and room response remain in use. The new recoil is authored in bind.h and driven by the contact solver.

## Mesh sources

The Sahar edition uses separate code-authored rest surfaces for nine clothed characters. It builds on the scanned forms, facial topology, garment designs and textures credited below. This release includes the runtime geometry in the C headers. The intermediate OBJ studies are excluded. No new paired recording is bundled.

## Paired sword performance

The seven finishing sequences use ten paired exchanges recorded at Ninja Theory Ltd with a Vicon Bonita system. Two people performed the weapon actions. The animation archive supplies the blocking actor's skeleton and the synchronized motion of both props. The attacker uses a separately recorded optical performance from Motus Digital’s T.C. Sword pack for torso, hip and wrist movement. Foot placement and contact constraints remain game-directed. The sources do not identify the performers or document their stunt qualifications.

### Credit and license

Javier Dehesa and Ninja Theory Ltd (2020), [Dataset for “Touché: Data-Driven Interactive Sword Fighting in Virtual Reality”](https://doi.org/10.15125/BATH-00754), University of Bath Research Data Archive. The [archive record](https://researchdata.bath.ac.uk/754/) identifies the University of Bath as rights holder and lists the animation data under [Creative Commons Attribution 4.0 International](https://creativecommons.org/licenses/by/4.0/). This game trims, transforms, quantizes, retimes, blends and retargets that data. Keep this credit, link and modification notice with the work.

Dehesa's [doctoral thesis, sections 5.6.2 and 5.6.3](https://researchportal.bath.ac.uk/files/220447087/A_Novel_Neural_Network_Architecture_with_Applications_to_3D_Animation_and_Interaction_in_Virtual_Reality.pdf#page=110) describes the two people, props and tracked coordinates. The [CHI paper](https://doi.org/10.1145/3313831.3376714) reports 30 frames per second. Only the recorded animation is used here. No study participants' questionnaire data, gesture files, training software, neural models or characters from the demonstration are used.

## Costume geometry

The game adapts individual measurements from nine historical works. The original artists made the physical figures. Oliver Laric’s [Three D Scans](https://threedscans.com/info/) project provided the digital scans. The [Contemporary Art Museum St. Louis guide](https://camstl.org/wp-content/uploads/2018/11/Oliver-Laric-Gallery-Guide_Final.pdf) and [Tanya Leighton gallery](https://www.tanyaleighton.com/viewingrooms/june-viewing-room/oliver-laric) describe the scans as available for use without copyright restrictions. The archive lists no specific Creative Commons license on these object pages. The artists and museums have no implied role in the production of this game.

| Role | Scanned sculpture and archive record | Attribution |
|---|---|---|
| Zayd | [Theodoric the Great](https://threedscans.com/court-church-innsbruck/theodoric-the-great/) | Peter Vischer the Elder, design by Albrecht Dürer, 1512–13 |
| Layla | [Zenobia in Chains](https://threedscans.com/saint-louis-art-museum/zenobia-in-chains/) | Harriet Hosmer, c. 1859 |
| Harith | [Bressant](https://threedscans.com/musee-carnavalet/bressant/) | François Willème |
| Zahra | [Athena (Minerva of Arezzo)](https://threedscans.com/museo-archeologico-nazionale/athena/) | Ancient bronze, 300–270 BCE |
| Nadir | [Delaunay](https://threedscans.com/musee-carnavalet/delaunay-photosculpture/) | François Willème, 1864 |
| Safiya | [Aule Meteli](https://threedscans.com/museo-archeologico-nazionale/aule/) | Ancient bronze, late second century BCE |
| Bashir | [Provost](https://threedscans.com/musee-carnavalet/provost/) | François Willème, 1861 |
| Khalid | [Bursche im Sakko mit der linken Hand in der Hosentasche](https://threedscans.com/albertina/francois-willeme-2/) | François Willème, 1860 |
| Zahir | [Self-portrait](https://threedscans.com/albertina/francois-willeme-1/) | François Willème, 1860 |

The fighters use resampled measurements for torso, coat and shoulder surfaces. Layla's mantle and gown use a separate surface fit. The bodies retain their underlying rig, custom limb controls and the existing fitted head scans. The following sections record the sources used during development. Earlier motion and art credits follow.

## Tiraz character and stunt work

The nine figures use individually authored geometry and costumes on a common rig. They retain the earlier facial sources and motion layers. The paired scenes, reactions, costume sections and embroidery were created in code with AI assistance. No new performers or commissioned body scans were used. The Blender study is separate from this distribution.

## Sword performance

Motus Digital, LLC, [MoCap Online T.C. Sword Animation Free Pack](https://mocaponline.itch.io/free-3d-sword-animation-pack). The [studio account](https://mocaponline.com/blogs/mocap-news/tc-sword-animations) credits Tony Cross for his work organizing and performing in the shoot. Tiraz incorporates the sword combination, ready stance, armed walk and run. These are licensed performances, subject to [the publisher’s terms](https://mocaponline.com/pages/licensing). Do not redistribute the original data.

## Earlier motion layers

The data used in this project was obtained from mocap.cs.cmu.edu. The database was created with funding from NSF EIA-0196217.

The [Carnegie Mellon Graphics Lab](https://mocap.cs.cmu.edu/) recorded [subject 02](https://mocap.cs.cmu.edu/search.php?subjectnumber=2) walking, jogging and performing swordplay. The game uses retargeted curves from takes 02, 03 and 07. Bruce Hahne converted the data to BVH. Raw recordings are excluded. The original motion data may not be resold.

## Individual sculpture sources

Nine different physical sculptures from the Usher Gallery and The Collection in Lincoln provided the facial geometry references. The [Lincoln 3D Scans project](https://www.lincoln3dscans.co.uk/info/) by Oliver Laric and the museums expressly permits use of the models without copyright restrictions. Five files also obtained via Laric’s [Three D Scans](https://threedscans.com/info/) matched the original Lincoln STLs byte for byte. All rebuild URLs point directly to the Lincoln files.  The raw sculptures stay outside the game and source distribution.

| Original game role | Museum record | Artist or attribution from the collection |
|---|---|---|
| Zayd | [Mercury](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/mercury) | Joseph Nollekens |
| Layla | [Aphrodite](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/aphrodite) | Roman copy after Praxiteles |
| Harith | [Mars](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/mars) | John Bacon |
| Zahra | [Queen Margaret](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/queen-margaret) | John L. Hodgson |
| Nadir | [Untitled Bust](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/untitled-bust) | Unidentified, 19th century |
| Safiya | [Woman’s Head](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/4/womans-head) | Artur Loewental |
| Bashir | [John Wesley](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/john-wesley) | After Roubilliac, cast by Robinson and Leadbeater |
| Khalid | [Dante](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/dante) | Unidentified |
| Zahir | [Tennyson Bust, Marble](https://www.lincoln3dscans.co.uk/lincoln-3d-scans/2018/7/3/tennyson-bust-marble) | Unidentified |

## Integration

Each original character uses the facial planes of a different physical artwork. The game retains its animated face topology, portrait textures and shared body skeleton. Only head surfaces were transferred.

## Character geometry

Dan Ulrich and Julien Kaspar contributed to [Blender Studio's Human Base Meshes 1.4.1](https://www.blender.org/download/demo-files/), released under [CC0](https://creativecommons.org/publicdomain/zero/1.0/). The costume fits use realistic scan-based bodies. The new sculpture transfers replace the earlier facial relief. The nine characters retain the original portrait textures and shared rig.

The open hand and grip profiles use [MakeHuman Community](https://www.makehumancommunity.org/about/license.html) HM08 data, rig and skin weights, released under CC0. Asset credits include Data Collection AB, Joel Palmius and Jonas Hauquier.

These are adaptations of shared assets. No new human sculpting or stunt performance was commissioned for this release. See [the build guide](docs/BUILD.md) for the included converters.
