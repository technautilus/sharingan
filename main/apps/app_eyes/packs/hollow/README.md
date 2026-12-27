# hollow: the dark eyes of Bleach

![A narrow black eye with a yellow iris darts about; at a key the round pupil becomes a slit; light gathers in it and bursts out over the black](preview.gif)

Two eyes in Bleach that have black where others have white.

- **The Hollow in Ichigo Kurosaki:** a flat yellow iris with a small black pupil, in a narrow black eye that is drawn up to its outer corner.
- **Ulquiorra in his second release:** a clear yellow iris with his slit, and a heavy black line around it.

![Both eyes in five states](states.png)

*From left to right: at rest, half covered, looking at a finger at its left, the light of a Cero gathering, and the Cero.*

**Left alone** it enjoys itself. Its look is never quite still, darts to a corner and is on you again, and about twice in a minute its lids fly wide open. It blinks nine times in a minute, fast.

**A key** opens the pupil until only a thin ring of the iris is left, and closes it in the other eye.

**A tap** is what it has been waiting for. It fires a Cero: light gathers in the eye while the iris is drawn in, and then it is let go. Or the iris clenches with rage to a trembling point, or beats like a heart, or glows. Now and then the whole picture is its negative for a moment afterwards: then the ball is white and the iris blue, for he is the negative of Ichigo. It never follows a Cero or a glow, whose light would still be in the picture.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/hollow_ichigo.h`](../../styles/hollow_ichigo.h) |
| Its character | [`characters/hollow_ichigo.h`](../../characters/hollow_ichigo.h) |
| What its power shows | `Cero, Clench, Heartbeat, Glow, Negative`. [`Cero`](../../effects/cero.h) was made for this pack and `espada`. |
| How one eye turns into another | `Dilate`: it hides that one has a round pupil and the other a slit. |
| The eyes | [`hollow_ichigo`](../../../../../tools/eyes/patterns/hollow_ichigo.py), [`ulquiorra_segunda`](../../../../../tools/eyes/patterns/ulquiorra_segunda.py) |

## Build it

```bash
idf.py -B build/hollow -DIDF_TARGET=esp32s3 -DEYES_PACK=hollow build
idf.py -B build/hollow -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_hollow film build/out.rgb hollow_ichigo 22 2 1 -1 -1 0.6 9 15    # a key after 9 s, a tap after 15 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

`preview.gif` is that film from 3.5 s on, with every third picture and 64 colours, so that the file stays small.

## What is still missing

- **The green ball of the second release.** In the anime the ball of Ulquiorra's eye is a deep green then, and not black. This pack has one style for both eyes, so here the ball and the lids are those of the Hollow; [a style for single eyes](../README.md#a-style-for-single-eyes) could give him his own, with an iris as large as the Hollow's. His own lids with the green are drawn already, in [`styles/ulquiorra_segunda.h`](../../styles/ulquiorra_segunda.h). `-DEYES_STYLE=ulquiorra_segunda` behind the line above builds the pack with them; then the Hollow has them as well.
- **His tear line,** which is broad and black in this form. Nothing can be drawn on the skin yet.

## Measured on the watch

**No.** Its tests pass, but nobody has measured it on a watch. This is what its cost sheet, `build/eyes_preview/eye_cost_pack_hollow`, says against the watch as it comes:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Pixels of the halo in the night | 12,600 | 14,032 | 10 % less |
| Lit rows | 227 | 297 | 24 % less |
| Strips sent in ten pictures | 155 | 205 | 24 % less |
| Lit pixels | 55,248 | 89,831 | 38 % less |
| Pixels filled with colour | 52,775 | 90,755 | 42 % less |
| Pixels dimmed by the lids | 4,188 | 9,837 | 57 % less |
| Outlines | 2 | 30 | 93 % less |
| Fast memory of its tables | 128,248 bytes | 131,328 bytes | 2 % less |

One kind of picture the watch as it comes never has: a glow and a negative at once. Nobody has measured what that takes.

[Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## In the list of the README

| Eye | Bleach | 死神 | BLEACH |
| --- | --- | --- | --- |
| The pack | Hollow | 虚 | 虚 |
| `hollow_ichigo` | Ichigo's Hollow | 虚化一护 | 内なる虚（黒崎一護） |
| `ulquiorra_segunda` | Ulquiorra (second release) | 乌尔奇奥拉（第二阶段） | ウルキオラ・シファー（刀剣解放第二階層） |

## Made by

Yunho Ding, with Claude. The shapes were drawn for this pack after what the anime shows, and no picture was copied. MIT licence for the code and the drawings. The characters belong to Bleach by Tite Kubo: this is a fan project, neither affiliated with nor endorsed by the rights holders.
