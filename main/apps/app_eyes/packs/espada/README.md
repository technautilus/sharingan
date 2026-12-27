# espada: two of the Espada of Bleach

![A white eye with a flat, heavy upper lid and a green iris with a slit rests on you; at a key its pupil opens and Grimmjow's blue iris with a heavy black ring lies around it; light gathers in it and bursts out](preview.gif)

The eyes of two enemies in Bleach, as the anime paints them.

- **Ulquiorra Cifer:** a flat emerald iris in a thin dark line, with a slit that is wider above than below. The upper lid is one flat line just above it, and a little white is seen below the iris. He looks as if nothing could matter.
- **Grimmjow Jaegerjaquez:** a light blue iris, a darker shade of the same blue around a small pupil, with a heavy black ring around it all.

![Both eyes in five states](states.png)

*From left to right: at rest, half covered, looking at a finger at its left, the light of a Cero gathering, and the Cero.*

**Left alone** the eye rests on you for a long time. It blinks four or five times in a minute, slowly, and sometimes its look goes away, as you bore it. Nothing surprises it.

**A key** opens the pupil until only a thin ring of the iris is left, and closes it in the other eye.

**A tap** makes it use its power. Mostly that is a Cero: light gathers in the eye while the iris is drawn in, for one second or for more than two, and then it is let go. Or the eye only gleams. Ulquiorra has a third one: he moves so fast that his slit is seen twice.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/ulquiorra.h`](../../styles/ulquiorra.h) |
| Its character | [`characters/ulquiorra.h`](../../characters/ulquiorra.h) |
| What its power shows | `Cero, Glow, Afterimage`. [`Cero`](../../effects/cero.h) was made for this pack and `hollow`. The turn is left out: it would spin the slit. |
| How one eye turns into another | `Dilate`: it hides that one has a slit and the other a round pupil. |
| The eyes | [`ulquiorra`](../../../../../tools/eyes/patterns/ulquiorra.py), [`grimmjow`](../../../../../tools/eyes/patterns/grimmjow.py) |

## Build it

```bash
idf.py -B build/espada -DIDF_TARGET=esp32s3 -DEYES_PACK=espada build
idf.py -B build/espada -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_espada film build/out.rgb ulquiorra 22 2 6 -1 -1 0.6 9 15    # a key after 9 s, a tap after 15 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

`preview.gif` is that film from 3.5 s on, with every third picture and 64 colours, so that the file stays small.

## What is still missing

- **Ulquiorra's tear line,** which runs from the lower lid down his cheek. Nothing can be drawn on the skin yet.
- **Grimmjow's green mark** behind the outer corner, for the same reason.
- **Grimmjow's own lids.** This pack has one shape of the eye, so here he looks out of Ulquiorra's lids; [a style for single eyes](../README.md#a-style-for-single-eyes) could give him his own, but with an iris as large as Ulquiorra's: all eyes of a pack share one size. His lids are drawn already, in [`styles/grimmjow.h`](../../styles/grimmjow.h): a long, arched eye with a small iris that stands almost free. `-DEYES_STYLE=grimmjow` behind the line above builds the pack with them; then Ulquiorra has them as well.

## Measured on the watch

**No.** Its tests pass, but nobody has measured it on a watch. This is what its cost sheet, `build/eyes_preview/eye_cost_pack_espada`, says against the watch as it comes:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Pixels dimmed by the lids | 14,381 | 9,837 | **46 % more** |
| Pixels of the halo in the night | 16,492 | 14,032 | **18 % more** |
| Lit rows | 257 | 297 | 13 % less |
| Strips sent in ten pictures | 165 | 205 | 20 % less |
| Pixels filled with colour | 66,489 | 90,755 | 27 % less |
| Lit pixels | 62,718 | 89,831 | 30 % less |
| Outlines | 2 | 30 | 93 % less |
| Fast memory of its tables | 133,182 bytes | 131,328 bytes | 1 % more |

The outlines, which take most of the time in the watch as it comes, are nearly nothing here. The lids and the halo ask for more than any measured picture of it. The watch as it comes leaves 19,875 bytes of the fast memory free, and this pack takes 1,854 of them.

[Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## In the list of the README

| Eye | Bleach | 死神 | BLEACH |
| --- | --- | --- | --- |
| The pack | Espada | 十刃 | 十刃 |
| `ulquiorra` | Ulquiorra | 乌尔奇奥拉 | ウルキオラ・シファー |
| `grimmjow` | Grimmjow | 葛力姆乔 | グリムジョー・ジャガージャック |

## Made by

Yunho Ding, with Claude. The shapes were drawn for this pack after what the anime shows, and no picture was copied. MIT licence for the code and the drawings. The characters belong to Bleach by Tite Kubo: this is a fan project, neither affiliated with nor endorsed by the rights holders.
