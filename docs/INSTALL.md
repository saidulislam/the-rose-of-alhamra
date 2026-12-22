# Install, configure and play

**Target hardware** · TrimUI Smart Pro S with the Apps launcher and compatible SDL2 and Mali libraries. The package targets AArch64 Linux. Other models and firmware combinations have not been verified.

## First installation

1. Click [The-Rose-of-Alhamra-1.0-TrimUI.zip](https://github.com/saidulislam/the-rose-of-alhamra/releases/download/v1.0/The-Rose-of-Alhamra-1.0-TrimUI.zip). On the Releases page, choose the file ending in **TrimUI.zip**. The GitHub source archives are for development.
2. Extract it on your computer. Close the game. Use a card reader with the handheld powered off, or use the device’s normal USB storage mode. Back up the existing **Apps/Alhamra** folder if present.
3. Copy the extracted **Alhamra** folder into **Apps** at the root of the card. Leave other apps in place. You should see this layout.

```text
Apps/
  Alhamra/
    config.json
    icon.png
    launch.sh
    rescue
    tarab0.pcm
    ...remaining art, audio and notices
```

4. Eject the card safely or exit USB storage mode. Open Apps and select **The Rose of Alhamra 1.0**. Refresh the launcher or restart if its list is stale.
5. Press **A**. Check that you hear the score, can move Zayd, and can pause with Start. Select a destination with Left or Right and press **Y** from the title for a practice visit.

## Configure the game

During a fight, press **Start**. Use **Y** to toggle Assist, **X** to reduce shake, flashes and automatic slow motion, then **A** to resume. The settings persist in `rose.options`. Adjust the music and effects together with the handheld volume controls. [Combat and navigation reference](../PLAY.md)

## Save and upgrade safely

The game checkpoints progress automatically. Leave the game through its menu before moving or replacing files. Tap Select on the title screen or hold Select while paused. A checkpoint may precede the fight you just left.

| Files in Apps/Alhamra | Purpose |
| --- | --- |
| rose.sav and rose.bak | Campaign and last backup |
| rose.options | Assist and reduced effects |
| roses.dat, watch.dat and reads.dat | Challenge and replay records. Keep their .bak files too. |

For a clean upgrade, preserve the original directory elsewhere, install the new folder, then copy the above files that exist into the new installation. Keep your backup until you have confirmed **A** resumes the expected chapter. For the previous Fanar build, copy the campaign pair from Apps/Fanar while both games are closed. They save independently thereafter. No personal save files are included in the ZIP.

## Troubleshooting

- **Missing entry** · Check for a second Apps folder inside Apps or a second Alhamra folder inside Alhamra. Match capitalization exactly.
- **Returns immediately to Apps** · Confirm all 42 files copied and the correct handheld is in use. On a filesystem that supports Unix permissions the launcher and rescue must be executable. With shell access the startup log is `/tmp/rose_alhamra.log`.
- **Wrong chapter** · A resumes the saved story. Y visits the highlighted destination. Finish or exit the visit to return to the title.
- **Settings or saves disappear** · Check that the card is writable and has space. Back up both campaign files before attempting recovery.
- **Download integrity** · Compare the file hash with [SHA256SUMS](../SHA256SUMS). On macOS use `shasum -a 256 The-Rose-of-Alhamra-1.0-TrimUI.zip`. On Windows use `Get-FileHash .\The-Rose-of-Alhamra-1.0-TrimUI.zip`.
