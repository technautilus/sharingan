# example: a pack to copy

![A round eye with three black blades on a red iris: it blinks, glows after a tap, and spins into Sasuke's eye at a key](preview.gif)

The example of a pack, with every line that a pack can have. It is a small watch of three eyes in a rounder, wide-awake eye that never rests on you for long. It begins with the smallest eye of the repository, one blade three times around a pupil; the keys lead to the full Sharingan on one side and to Sasuke's eternal eye on the other. In the preview the eye is tapped and glows, and then a key is pressed.

[The page of the packs](../README.md#make-a-pack) says how to make your own from it.

## What it names

| Line of [`pack.h`](pack.h) | | |
| --- | --- | --- |
| `EYES_STYLE` | `round` | The example of a shape of the eye: [`styles/round.h`](../../styles/round.h). |
| `EYES_STYLES` | `(dark, sasuke_eternal)` | One eye with a shape of its own: [`styles/dark.h`](../../styles/dark.h) says that the ball is dark around the iris, and all else is `round`. |
| `EYES_CHARACTER` | `restless` | The example of a character: [`characters/restless.h`](../../characters/restless.h). |
| `EYES_CHARACTERS` | `(still, sasuke_eternal)` | One eye with a character of its own: [`characters/still.h`](../../characters/still.h) says that it hardly moves and that its power only glows, and all else is `restless`. |
| `EYES_EFFECTS` | `Turn, Glow` | The pattern turns once around, or the eye glows. |
| `EYES_CHANGES` | `Awakening, Rings` | `Awakening` between the Sharingan and each of the two others, `Rings` between those two. |
| `EYES_KINDS` | `tomoe, mangekyo, eternal` | The kinds of its three eyes, from the least to the greatest. |
| `EYES_TAGS` | `bleeds` | What an eye of it may carry: `sasuke_eternal` does. |
| `EYES_ORDER` | `three_tomoe, example, sasuke_eternal` | The eyes, in the order of the right key. |
| `EYES_FIRST` | `example` | The eye that the watch begins with. |

## Build it

```bash
idf.py -B build/example -DIDF_TARGET=esp32s3 -DEYES_PACK=example build
idf.py -B build/example -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_example film build/out.rgb example 7.4 2 7 -1 -1 0.6 5.6 2.0    # a tap after 2.0 s, a key after 5.6 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif                             # with ImageMagick
```

`preview.gif` is that film from 1.3 s on, with every second picture and 96 colours, so that the file stays small.

## Measured on the watch

**No.** The firmware compiles with it, and its test passes; nobody has measured it on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_example`, says what to look at there: the lids of the round eye dim 19,300 pixels in one picture, 96 % more than the heaviest measured picture of the watch as it comes, and its tables take 1,068 bytes more of the fast memory. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## In the list of the README

The README lists the eyes of every pack but this one. It takes the series and the names of the eyes, in English, in Chinese and in Japanese, from a table like this on the page of the pack. The living page takes them from there too, and the name of the pack from the line *The pack*: that is what its button is called. A Chinese or a Japanese name may be left out: the English one is shown in that language then. Without the line *The pack* the button has the name of the folder.

| Eye | Example | 示例 | 見本 |
| --- | --- | --- | --- |
| The pack | Example | 示例 | 見本 |
| `three_tomoe` | Three tomoe | 三勾玉 | 三つ巴 |
| `example` | The blade | 刀刃 | 刃 |
| `sasuke_eternal` | Sasuke (Eternal) | 佐助（永恒） | うちはサスケ（永遠の万華鏡） |

## Made by

Yunho Ding, with Claude. MIT licence.
