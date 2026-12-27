# throne: the eye on the empty throne, of One Piece

![A red eye with one pale ring, white only in its corners: it hardly moves, blinks slowly, and after a tap it shines](preview.gif)

Imu, who sits on a throne that is said to be empty. The iris is so large that both lids cut it, and what is left of the white is a small triangle in each corner.

## The eyes

![The two eyes in four columns: at rest, half covered by the lid, under a finger, and shining](eyes.png)

*From left to right: at rest, half covered, under a finger, and in a cast.*

| Eye | What it is | What it was drawn after |
| --- | --- | --- |
| [`imu_shadow`](../../../../../tools/eyes/patterns/imu_shadow.py) | The shadow on the throne | The anime: flat red that shines in the dark, one thin pale ring, and a small upright mark in the middle. |
| [`imu`](../../../../../tools/eyes/patterns/imu.py) | The face in the light | The colours of the cover of volume 116: a black pupil in a red middle, then amber and yellow, with one bold line between two colours. |

## What it does

- **Left alone,** it is still. Its lids are heavy: they sink slowly, and rise in no hurry. It hardly looks aside, and often it begins to shine by itself, for some seconds.
- **Tap it:** nothing startles it. Its light comes up (**glow**), or it beats like a **heart**, or its pattern **clenches**, each about as often as the others. Sometimes the picture turns into its **negative** at the end, for a moment.
- **Press a key:** the pattern of one eye spins, and the other one comes out of it: the shadow shows its face.
- **Turn it with a finger:** the mark in the shadow goes round. The rings of the other eye are thicker on one side, as if drawn with a brush, so you see them turn too.
- **Shake it:** its look jumps, but not far. Then it has found you.

![A key turns the red eye into the one in red, amber and yellow, and another key turns it back](keys.gif)

## What is missing

The white dot beside the pupil and the pointed lashes, the skin of the face, and for the shadow a red light in the dark around the whole eye that stays. The black line around the iris of the shadow is not in the anime: the style draws it for both eyes. Its mark is black, where the anime has a darker red.

These are the eyes of the same series as [`grandline`](../grandline/README.md), which has Mihawk. They are two packs because a pack has one shape of lids.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/throne.h`](../../styles/throne.h). The iris takes 70 % of the screen, against 42 % in the watch as it comes, and the look goes only 0.3 radii aside. |
| Its character | [`characters/throne.h`](../../characters/throne.h) |
| What its power shows | `Heartbeat, Clench, Glow, Negative` |
| How one eye turns into the other | `Rings` |

## Build it

```bash
idf.py -B build/throne -DIDF_TARGET=esp32s3 -DEYES_PACK=throne build
idf.py -B build/throne -p PORT flash
```

Without a watch:

```bash
cmake -S tools/eyes_preview -B build/preview_throne -G Ninja -DEYES_PACK=throne
cmake --build build/preview_throne --target gaze_preview
build/preview_throne/gaze_preview film build/out.rgb imu_shadow 20
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

[The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No, and it is heavier than the watch as it comes.** Nobody has seen this pack on a watch yet. Its iris has nearly three times the area, and what the cost sheet counts on the computer, `eye_cost_pack_throne`, says that some pictures may be late:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Lit pixels | 112,672 | 89,831 | 125 % |
| Pixels filled with colour | 118,643 | 90,755 | 131 % |
| Pixels from the table of the fast spin | 83,572 | 30,100 | 278 % |
| Pixels of the halo in the night | 24,558 | 14,032 | 175 % |
| Outlines drawn | 8 | 30 | 27 % |
| Tables in the fast memory | 145,522 bytes | 131,328 bytes | 111 % |

Three things to look at on a watch first:

- A fight, which fills the most pixels, and a glow, which has the largest halo.
- The change from one eye to the other, where the whole round iris spins.
- The memory. The tables take 14,194 bytes more, and the watch as it comes has 19,875 left, the largest piece 13,824. Only the log of the watch can say whether each table finds its place.

## Made by

Yunho Ding, with Claude. MIT licence for the drawings and the numbers, which are own work: no picture was copied. The characters belong to Eiichiro Oda, Shueisha and Toei Animation. This is a work of fans, and has nothing to do with them.
