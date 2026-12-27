# grandline: the hawk eyes of One Piece

![A long, narrow eye with a bold black ring in a golden iris: it looks aside, blinks in an instant, and after a tap its ring draws together and it thrusts at you with a flash](preview.gif)

Hawk Eyes: Dracule Mihawk, the best swordsman of the world. The eye is a long slit that rises to the outer corner. The upper lid is nearly one straight line and lies just above the pupil; under the iris you see white. In the golden iris are a small pupil and two bold black rings: one half way out, and one that is the rim.

![The eye four times: at rest, half covered by the lid, under a finger, and at the height of a strike](eyes.png)

*From left to right: at rest, half covered, under a finger, and in a cast.*

There is one eye in it: [`mihawk`](../../../../../tools/eyes/patterns/mihawk.py).

## What it does

- **Left alone,** it sits on you like a hawk, up to twenty seconds without a blink. A blink is over before you are sure of it. It checks a corner with one jump, or takes your measure with narrowed lids and a faint light. Now and then it is bored: its look drifts off, and comes back in no hurry.
- **Tap it:** its lids hardly move, as nothing startles it. It **strikes**: the ring draws together, and then it is there with one thrust and a flash. Or the ring is driven outwards in three pushes, like **a wave** on water. Or it **clenches**, or it **glows**. Each of the four comes about as often as the others. Sometimes the picture turns into its **negative** at the end, for a moment: not after a strike or a glow, whose light would still be in the picture.
- **Turn it with a finger:** the inner ring is drawn as if with a brush, thicker on one side. So you see it turn, which a perfect ring would not show.
- **Shake it:** its look jumps from point to point. Then it has found you, and glares.

## What is missing

The heavy black line of his lids and the tanned skin around them, and the slit of light across the iris: this style has neither a [line along the lids nor a skin](../../README.md#make-a-style) yet, which a style can have now, and an eye has no highlights. A cut of his black blade across the screen is a wish too.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/hawk.h`](../../styles/hawk.h). The iris takes 40 % of the screen, against 42 % in the watch as it comes. |
| Its character | [`characters/hawk.h`](../../characters/hawk.h) |
| What its power shows | `HawkStrike, RingWave, Clench, Glow, Negative`. [`HawkStrike`](../../effects/hawk_strike.h) was made for this eye, and [`RingWave`](../../effects/README.md#ring_wave) for an eye with rings and a white, as this one is. |

## Build it

```bash
idf.py -B build/grandline -DIDF_TARGET=esp32s3 -DEYES_PACK=grandline build
idf.py -B build/grandline -p PORT flash
```

Without a watch:

```bash
cmake -S tools/eyes_preview -B build/preview_grandline -G Ninja -DEYES_PACK=grandline
cmake --build build/preview_grandline --target gaze_preview
build/preview_grandline/gaze_preview film build/out.rgb mihawk 20
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

[The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has seen this pack on a watch yet, so nobody knows whether its pictures are in time. What the cost sheet counts on the computer, `eye_cost_pack_grandline`:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Lit pixels | 55,150 | 89,831 | 61 % |
| Pixels filled with colour | 62,680 | 90,755 | 69 % |
| Outlines drawn | 4 | 30 | 13 % |
| Pixels dimmed by the lids | 6,874 | 9,837 | 70 % |
| Pixels of the halo in the night | 14,709 | 14,032 | 105 % |
| Tables in the fast memory | 130,570 bytes | 131,328 bytes | 99 % |

So it asks for less than the watch as it comes in nearly everything. It asks for more in two things: the halo of its glow is 5 % larger, and at rest its eye is taller, as it is so slanted: 212 lit rows, 59 % more than a picture of the watch as it comes that is alike.

## In the list of the README

| Eye | One Piece | 海贼王 | ONE PIECE |
| --- | --- | --- | --- |
| The pack | Grandline | 海贼王 | ONE PIECE |
| `mihawk` | Mihawk | 鹰眼米霍克 | ジュラキュール・ミホーク |

## Made by

Yunho Ding, with Claude. MIT licence for the drawings and the numbers, which are own work: no picture was copied. The characters belong to Eiichiro Oda, Shueisha and Toei Animation. This is a work of fans, and has nothing to do with them.
