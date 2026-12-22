# The Rose of Alhamra

![Zayd and Layla at sunset, The Rose of Alhamra for TrimUI Smart Pro S](media/cover.jpg)

**Created by [Saidul Islam](https://github.com/saidulislam) · Original concept, story, game design and creative direction**

[**Download the game · v1.0 · 49 MiB**](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-TrimUI.zip)  ·  [**Watch or download the trailer · 1:36**](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-Launch-Trailer-Share.mp4)  ·  [Install and play](docs/INSTALL.md)  ·  [Soundtrack](audio/README.md)

> **Project disclaimer**  
> The Rose of Alhamra is an independent, noncommercial passion project created for fun, learning and exploration of AI-assisted game development. It is freely shared for educational purposes. This project is unaffiliated with and unendorsed by any existing game franchise or publisher. All third-party intellectual property belongs to its respective owners.

Zayd returns to an empty palace. Someone has spilled tea across the tiles. The wet footprints lead away from the kitchens. A piece of blue silk, twisted twice, tells him what he most needs to know. **Layla is alive.**

Zahir has taken the princess. At the ninth bell, the lower city will flood. Layla is leaving signs from inside the tower. Follow them across seven districts, learn what each captain fears and decide who will stand with you when the water comes.

## Play on a TrimUI Smart Pro S

1. Get the [playable ZIP](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-TrimUI.zip). The green **Code** menu downloads the development repository.
2. Back up any existing game folder. Extract the ZIP and copy **Apps/Alhamra** to the card so **Apps/Alhamra/launch.sh** exists.
3. Open **Apps → The Rose of Alhamra 1.0**. Press **A** to begin or continue. For a quick look, choose Rain Court with Left or Right and press **Y**. A visit leaves the campaign intact.

Press **Start** during a fight to configure Assist and reduced effects. [Controls and combat guide](PLAY.md) · [Save files and troubleshooting](docs/INSTALL.md) · [Alternate ZIP in this repository](downloads/The-Rose-of-Alhamra-1.0-TrimUI.zip)

## Fight your way to the tower

| Palace of Embers | Rain Court |
| --- | --- |
| ![Zayd faces Harith on the palace terrace](media/screenshots/palace.jpg) | ![A sword clash on the reflective tiles](media/screenshots/rain.jpg) |
| **Jade Cascade** | **Tower of Alhamra** |
| ![A duel in the green court](media/screenshots/cascade.jpg) | ![Zayd meets Zahir on the tower](media/screenshots/tower.jpg) |

These four frames come from staged duels in the desktop build. [See screens rendered on the handheld](media/screenshots/handheld.jpg) or [watch all seven duels and finishers](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-Seven-Host.mp4) (spoilers).

- **Read the blade.** Turn toward an attack and tap X at the notch. Punish a missed swing. Step around fallen fighters or risk tripping over them.
- **Spend with purpose.** Earn silver at the forge. Temper Dawn, buy intelligence or learn Mirror and Rift. A seal sold today may matter later.
- **Read Layla’s letters.** Press Y after a victory. Each letter reveals something she did to help you or protect the city.
- **Return for a different fight.** Open Seven Vows with R. Press Y for Counterplay and see what happens when a captain recognizes your habits.

## Inside the workshop

| Start here | What you will find |
| --- | --- |
| [Lessons for game authors](docs/MAKING-OF.md) | How a two-tap signal became a story, how to diagnose stiff contact and where performance work paid off |
| [Build and test](docs/BUILD.md) | C, SDL2, OpenGL ES, Zig, offline motion conversion and a hardware-free package check |
| [Music and effects](audio/README.md) | Four stereo masters, twelve effects, cue transitions and procedural steel |
| [Making the trailer](tools/film/README.md) | Shot timing, camera paths, the sound mix and captioned share export |
| [QA results](qa/README.md) | Combat checks, hand poses, frame timing, limitations and repeatable tests |
| [Project skills](.agents/skills) | Reusable workflows for [handheld testing](.agents/skills/trimui-game-qa/SKILL.md) and [sword animation review](.agents/skills/sword-animation-review/SKILL.md) |

## Credits and use

Saidul Islam conceived and directed the game, set its creative and gameplay goals, supplied the four original tracks and reviewed the builds. Development used AI-assisted coding, art, music and voice tools alongside credited third-party assets. See [credits](CREDITS.md) and [usage notes](RIGHTS.md).

[Full-quality trailer](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-Launch-Trailer.mp4) · [English captions](media/video/Trailer.en.srt) · [All release files](https://github.com/saidulislam/the-rose-of-alhamra/releases/tag/v1.0) · [Checksums](SHA256SUMS)
