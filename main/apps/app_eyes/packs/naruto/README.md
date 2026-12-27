# naruto: the four eyes of Naruto Uzumaki

![A clear blue eye blinks and looks around; after a tap it swells in three waves and shines, and at a key its round pupil becomes an upright slit in a red iris](preview.gif)

The hero of the story that the eyes of the watch come from has no Sharingan, but he has four eyes all the same. The right key goes from one to the next, as he got them. In the preview the eye is tapped, and then the key is pressed.

![The four eyes, one in a row: at rest, looking aside, half covered by the lid, looking at a finger at its left, and showing their power](eyes.png)

| | What you see |
| --- | --- |
| [`naruto`](../../../../../tools/eyes/patterns/naruto.py) | **His own.** Clear blue in two flat tones, a round pupil, and one tall light at its left. |
| [`kyuubi`](../../../../../tools/eyes/patterns/kyuubi.py) | **The Nine-Tails breaks out in him.** Red, with the upright slit of a fox. It is the one that its power tires. |
| [`sennin`](../../../../../tools/eyes/patterns/sennin.py) | **Sage Mode.** Golden, with the short lying bar of a toad's eye, round at its ends. |
| [`bijuu_sennin`](../../../../../tools/eyes/patterns/bijuu_sennin.py) | **The two together.** Bright yellow. The slit of the fox lies across the bar of the toad, and they make a cross whose arms thin to their ends. |

**Left alone** he never sits still: he looks around quickly and right back at you, blinks fast, stares with his eyes wide open, and hardly ever loses interest. Shaken, he glares longer than others do, and does not cool down soon.

**Tapped** the eye shows one of three things: the chakra wells up in it in three waves, it beats like a heart, or it glows. The pattern never turns, also not under a finger, because a slit has to stand and a bar has to lie: the eye looks at the finger.

**A key** does not spin the eye. The pupil flows from its old form into the new one where it stands, and the new colour runs out from the middle.

![The pupil goes from round to a slit, to a bar, to a cross and back to round, and the iris from blue to red, gold, yellow and blue](../../../../../docs/images/changes/new_pupil.gif)

## What is missing

The four eyes are without these. The engine cannot draw the last two yet:

- **The orange around the eye in Sage Mode.** A style can have [a skin](../../README.md#make-a-style) now, but this one has none yet: it is still slow on the watch.
- **The marks on his cheeks**, the three lines at either side, which grow broader when the Nine-Tails breaks out in him.
- **The light.** In the anime a white light lies over the iris and the end of the pupil. Here a light can only lie inside a black pupil, so only the blue eye has one.

All four have the same lids, where the anime gives the sage narrower ones.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/naruto.h`](../../styles/naruto.h): measured from pictures of the anime. Large, open and nearly level, with an outer corner close to the iris, and an iris that touches both lids. The iris takes 44 % of the screen, against 42 % in the watch as it comes. |
| Its character | [`characters/naruto.h`](../../characters/naruto.h): lively, stubborn and direct. It shuts 17 times in a minute, looks aside 7 times and stares 3 times. |
| What its power shows | `ChakraSurge, Heartbeat, Glow`. [`ChakraSurge`](../../effects/README.md#chakra_surge) came with this pack. |
| How one eye turns into another | [`NewPupil`](../../changes/README.md#newpupil), for every two eyes. It came with this pack. |
| The eyes | `naruto, kyuubi, sennin, bijuu_sennin`. The watch begins with the first. |

## Build it

```bash
idf.py -B build/naruto -DIDF_TARGET=esp32s3 -DEYES_PACK=naruto build
idf.py -B build/naruto -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview --target gaze_preview_pack_naruto
build/eyes_preview/gaze_preview_pack_naruto film build/out.rgb naruto 14 2 8 -1 -1 0.6 7.6 4.2    # a tap after 4.2 s, a key after 7.6 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif                          # with ImageMagick
```

`preview.gif` is that film from 2.6 s to 11.6 s, with every second picture and 96 colours.

## Measured on the watch

**No.** Its tests pass on the computer, and nobody has measured it on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_naruto`, says what to look at there:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Pixels filled with colour | 57,127 | 90,755 | 37 % fewer |
| Lit pixels | 64,894 | 89,831 | 28 % fewer |
| Rows with light in them | 304 | 297 | 2 % more |
| Rows with light in them, at rest | 223 | 133 | 68 % more |
| Strips sent in ten pictures | 205 | 205 | the same |
| Pixels dimmed by the lids | 5,803 | 9,837 | 41 % fewer |
| Pixels of the halo in the night | 18,095 | 14,032 | 29 % more |
| Outlines drawn | 2 | 30 | 7 % |
| Fast memory for the tables | 132,364 bytes | 131,328 bytes | 1,036 more |

So its heaviest pictures ask for less drawing than those of the default, and its calm ones have light in more rows, because the eye is taller and more open. The halo of a glow is the one thing that is larger than all that has been measured: a tap on the cross is the picture to look at. [Measured, or not](../README.md#measured-or-not) says how one is asked.

## In the list of the README

| Eye | Naruto | 火影忍者 | NARUTO -ナルト- |
| --- | --- | --- | --- |
| The pack | Naruto | 鸣人 | ナルト |
| `naruto` | Naruto | 鸣人 | うずまきナルト |
| `kyuubi` | Naruto (Nine-Tails) | 鸣人（九尾） | うずまきナルト（九尾） |
| `sennin` | Naruto (Sage Mode) | 鸣人（仙人模式） | うずまきナルト（仙人モード） |
| `bijuu_sennin` | Naruto (Nine-Tails and Sage Mode) | 鸣人（九尾加仙人模式） | うずまきナルト（九尾と仙人モード） |

## Made by

Yunho Ding, with Claude. MIT licence. The drawings are own work after the look of the anime; Naruto Uzumaki is a character by Masashi Kishimoto.
