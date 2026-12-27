# naruto: the four eyes of Naruto Uzumaki

![A clear blue eye blinks and looks around; after a tap it swells in three waves and shines, and at a key its round pupil becomes an upright slit in a red iris](preview.gif)

The hero of the story that the eyes of the watch come from has no Sharingan, but he has four eyes all the same. The right key goes from one to the next, as he got them. In the preview the eye is tapped, and then the key is pressed.

![The four eyes, one in a row: at rest, looking aside, half covered by the lid, turning under a finger, and showing their power](eyes.png)

| | What you see |
| --- | --- |
| [`naruto`](../../../../../tools/eyes/patterns/naruto.py) | **His own.** Clear blue in two flat tones, a round pupil, and one tall light at its left. |
| [`kyuubi`](../../../../../tools/eyes/patterns/kyuubi.py) | **The Nine-Tails breaks out in him.** Red, with the upright slit of a fox. It is the one that its power tires. |
| [`sennin`](../../../../../tools/eyes/patterns/sennin.py) | **Sage Mode.** Golden, with the lying bar of a toad's eye. |
| [`bijuu_sennin`](../../../../../tools/eyes/patterns/bijuu_sennin.py) | **The two together.** Bright yellow. The slit of the fox lies across the bar of the toad, and they make a cross. |

**Left alone** he never sits still: he looks around quickly and right back at you, blinks fast, stares with his eyes wide open, and hardly ever loses interest. Shaken, he glares longer than others do, and does not cool down soon.

**Tapped** the eye shows one of three things: the chakra wells up in it in three waves, it beats like a heart, or it glows. The pattern never turns by itself, because a slit has to stand and a bar has to lie.

**A key** does not spin the eye. The pupil flows from its old form into the new one where it stands, and the new colour runs out from the middle.

![The pupil goes from round to a slit, to a bar, to a cross and back to round, and the iris from blue to red, gold, yellow and blue](../../../../../docs/images/changes/new_pupil.gif)

## What is not like the original

- A light can only lie inside a black pupil today. So only the blue eye has one, and the golden one lacks the light that the anime gives it.
- The skin around the eye is black. Sage Mode has orange lids.
- All four have the same lids. In the anime those of the sage are narrower.
- A finger turns the pattern, and it stays where the finger leaves it: also a slit that then lies.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/naruto.h`](../../styles/naruto.h): measured from pictures of the anime. Large and open, a low inner corner, a sharp outer one that lies much higher, a flat lower lid with white below the iris. The iris takes 44 % of the screen, against 42 % in the watch as it comes. |
| Its character | [`characters/naruto.h`](../../characters/naruto.h): lively, stubborn and direct. It shuts 17 times in a minute, looks aside 9 times and stares 2 or 3 times. |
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
| Pixels filled with colour | 73,037 | 90,755 | 20 % fewer |
| Lit pixels | 76,617 | 89,831 | 15 % fewer |
| Lit pixels, at rest | 55,061 | 38,331 | 44 % more |
| Rows with light in them | 320 | 297 | 8 % more |
| Rows with light in them, at rest | 249 | 133 | 87 % more |
| Strips sent in ten pictures | 215 | 205 | 5 % more |
| Pixels dimmed by the lids | 6,674 | 9,837 | 32 % fewer |
| Pixels of the halo in the night | 16,995 | 14,032 | 21 % more |
| Outlines drawn | 2 | 30 | 7 % |
| Fast memory for the tables | 132,364 bytes | 131,328 bytes | 1,036 more |

So its heaviest pictures ask for less drawing than those of the default, and its calm ones for more, because the eye is taller and more open. The halo of a glow is the one thing that is larger than all that has been measured: a tap on the cross is the picture to look at. [Measured, or not](../README.md#measured-or-not) says how one is asked.

## Made by

Yunho Ding, with Claude. MIT licence. The drawings are own work after the look of the anime; Naruto Uzumaki is a character by Masashi Kishimoto.
