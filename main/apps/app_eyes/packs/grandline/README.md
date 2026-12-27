# grandline: the ringed eyes of One Piece

![A long, narrow eye with two rings in a golden iris: it looks aside, blinks in an instant, and after a tap its rings draw together and it thrusts at you with a flash](preview.gif)

The hawk eyes of Dracule Mihawk, and the eye on the empty throne. What they have in common is their rings: they do not turn like a Sharingan, they take aim.

The eye is a long slit that rises to the outer corner. The upper lid is nearly one straight line, and it lies on the pupil; under the iris you see white.

## The eyes

![The three eyes in four columns: at rest, half covered by the lid, under a finger, and at the height of a strike](eyes.png)

*From left to right: at rest, half covered, under a finger, and in a cast.*

| Eye | Whose it is | What it was drawn after |
| --- | --- | --- |
| [`mihawk`](../../../../../tools/eyes/patterns/mihawk.py) | Dracule Mihawk, the best swordsman of the world | The anime: a small pupil, a yellow middle, two black rings, amber around them, and a broad black rim. |
| [`imu_shadow`](../../../../../tools/eyes/patterns/imu_shadow.py) | Imu as a shadow on the throne | The anime: red, with one pale ring in the middle and no pupil. |
| [`imu`](../../../../../tools/eyes/patterns/imu.py) | Imu with the face in the light | The colours of the cover of volume 116: a red middle, then amber and yellow with double lines between them. |

The rings are drawn as if with a brush, thicker on one side. So you see them turn under your finger, which a perfect ring would not show.

## What it does

- **Left alone,** it sits on you like a hawk, up to twenty seconds without a blink. A blink is over before you are sure of it. It checks a corner with one jump, or takes your measure with narrowed lids and a faint light. Now and then it is bored: its look drifts off, and comes back in no hurry.
- **Tap it:** its lids hardly move, as nothing startles it. It **strikes**: the rings draw together, and then it is there with one thrust and a flash. Or the rings **clench**, or it **glows**, each about as often as the others. Sometimes the picture turns into its **negative** at the end, for a blink of time.
- **Press a key:** the rings of one eye spin, and the rings of the next one come out of them.
- **Shake it:** its look jumps from point to point. Then it has found you, and glares.

![A key turns the golden rings into red ones, another key into red, amber and yellow, and a third back into gold](keys.gif)

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/hawk.h`](../../styles/hawk.h). The iris takes 40 % of the screen, against 42 % in the watch as it comes. |
| Its character | [`characters/hawk.h`](../../characters/hawk.h) |
| What its power shows | `Strike, Clench, Glow, Negative`. [`Strike`](../../effects/strike.h) was made for this pack. |
| How one eye turns into another | `Rings`, between all of them |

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
| Lit pixels | 59,011 | 89,831 | 66 % |
| Pixels filled with colour | 63,187 | 90,755 | 70 % |
| Outlines drawn | 16 | 30 | 53 % |
| Pixels dimmed by the lids | 6,942 | 9,837 | 71 % |
| Pixels of the halo in the night | 15,139 | 14,032 | 108 % |
| Pixels of the negative | 170,580 | 170,580 | 100 % |
| Tables in the fast memory | 130,570 bytes | 131,328 bytes | 99 % |

So it asks for less than the watch as it comes in nearly everything. It asks for more in three things:

- The halo of its glow is 8 % larger.
- At rest its eye is taller, as it is so slanted: 212 lit rows, 59 % more than a picture of the watch as it comes that is alike.
- A glow and a negative can meet in one picture, which never happens in the watch as it comes.

## Made by

Yunho Ding, with Claude. MIT licence for the drawings and the numbers, which are own work: no picture was copied. The characters belong to Eiichiro Oda, Shueisha and Toei Animation. This is a work of fans, and has nothing to do with them.
