# One kendo exchange, paired side-view measurements

© 2013 Yuji Yamamoto, Keiko Yokoyama, Motoki Okumura, Akifumi Kijima, Koji Kadota and Kazutoshi Gohara. [Joint Action Syntax in Japanese Martial Arts](https://doi.org/10.1371/journal.pone.0072436), PLOS ONE 8(9), e72436, [Video S1](https://doi.org/10.1371/journal.pone.0072436.s005). The [PLOS Figshare dataset](https://plos.figshare.com/articles/dataset/_Joint_Action_Syntax_in_Japanese_Martial_Arts_/787875) lists [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Keep credit, links and the notice of changes. The authors and competitors have no implied role in this game.

The source shows an optical motion capture display during a real kendo exchange. These files trim the display recording, measure projected markers, omit repeats and rebase the recorded clock. The game adapts and retimes paired head and waist motion. The recording supplies no information about stunt qualifications.

## Reading the data

- In both files, `frame` is the zero-based MP4 frame at 30000/1001 fps. Coordinates are pixels in the original 720 × 480 frame, increasing right and down. W starts on the left with yellow markers. R starts on the right, with selected head and waist in white and other markers in green.
- In `side.csv`, `t` is seconds since Qualisys frame 105. The displayed 100 Hz clock goes from 1.04 s through 4.93 s. The screen recording retained 40 distinct paired samples in this span at intervals of 0.06 to 0.14 s. Extraction uses every third video frame to avoid blended positions and skips repeats 849 and 927.
- `head` and `hip` refer to markers on the back of the head and waist. Their endpoints come from intensity centroids on isolated vertical segments. Overlapping frames 903, 918, 921, 924, 930 and 933 required manual pixel estimates. Treat tenths of pixels as calculation precision. The visible points span multiple pixels, with greater uncertainty at overlaps.
- `auxiliary.csv` contains less certain hand, shinai tip and heel candidates from the colored dots. The label panel lists these marker types. Assignment uses color, proximity to the knee and continuity. Some assignments can be ambiguous when feet cross or arms overlap. A blank means the point was left unresolved. Neither blade contacts nor foot plants were measured.
- Perspective varies with depth. Projected head-to-waist spans start near 56 px for W and 49 px for R. The tables lack a calibrated metric scale, depth and joint angles. The later overhead display uses a different timeline and was excluded.

## Motion

From 0.79 s R advances left. W yields about 41 px at the waist, reversing near 1.51 s. Their horizontal waist separation decreases from 238 px initially to 60 px at 1.70 s and about 2 px at 2.00 s. This is a screen-space crossing. By 3.89 s W is 117 px to the right of R. The putative R right heel moves from x=331 to x=143 between 0.79 and 1.80 s, then stays near x=144 through 2.39 s. The W shinai tip candidate is visible only through 0.79 s. The R tip candidate rises about 64 px between 1.02 and 1.21 s.

## Reproduction

Run here with FFmpeg, Python, NumPy and SciPy. The original 5,359,174-byte video matches the [publisher's MD5](https://api.figshare.com/v2/articles/787875).

```sh
curl -fLsS https://ndownloader.figshare.com/files/1189869 -o Video_S1.mp4
python3 extract.py
```

This regenerates `side.csv` and checks for signal within two pixels of all 160 torso points and 259 auxiliary points. This confirms local image contrast only. Auxiliary labels were manually assigned from candidate dots and remain in the table for this check. For game integration run `python3 kendo/retime.py` from the parent directory.
