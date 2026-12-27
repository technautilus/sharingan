# grandline: two eyes that rule the sea of One Piece

![A long, narrow eye with bold black lids on dark skin and two black rings in a golden iris: it looks aside, blinks in an instant, and after a tap its ring draws together and it thrusts at you with a flash](preview.gif)

**Hawk Eyes, Dracule Mihawk,** the best swordsman of the world. The eye is a long slit that rises to the outer corner, with a heavy black line around it, on skin that lies in the shadow of his hat. The upper lid is nearly one straight line and lies just above the pupil; under the iris you see white. In the golden iris are a small pupil and two bold black rings: one half way out, and one that is the rim.

**Imu,** who sits on the throne that must be empty. A key first shows a shadow with an eye: red, with a pale ring and a small mark in it, and only two triangles of white. One more key, and you have seen the face: an eye that is yellow from corner to corner, with amber and red in it and a bold black line between two colours, as on the cover of volume 116.

![A red eye in the dark, which looks aside; then a key, and it is a yellow one with amber and red in it, on red skin](keys.gif)

![The three eyes, one in each row: at rest, half covered by the lid, under a finger, and in a cast](eyes.png)

*From left to right: at rest, half covered, under a finger, and in a cast.*

| Eye | Its shape | Its character |
| --- | --- | --- |
| [`mihawk`](../../../../../tools/eyes/patterns/mihawk.py) | [`hawk`](../../styles/hawk.h), the style of the pack | [`hawk`](../../characters/hawk.h) |
| [`imu_shadow`](../../../../../tools/eyes/patterns/imu_shadow.py) | [`imu_shadow`](../../styles/imu_shadow.h): short lids, no line and no skin | [`imu`](../../characters/imu.h) |
| [`imu`](../../../../../tools/eyes/patterns/imu.py) | [`imu`](../../styles/imu.h): heavier lids, and a ball that is yellow where others are white | [`imu`](../../characters/imu.h) |

## What it does

- **Mihawk, left alone,** sits on you like a hawk, up to twenty seconds without a blink. A blink is over before you are sure of it. It checks a corner with one jump, or takes your measure with narrowed lids and a faint light. Now and then it is bored: its look drifts off, and comes back in no hurry.
- **Imu, left alone,** hardly moves. The lids sink slowly, stay shut a little longer than they must, and rise slowly. It seldom looks aside. What it does is to glow, long and often.
- **Tap it:** its lids hardly move, as nothing startles it. It **strikes**: the ring draws together, and then it is there with one thrust and a flash. Or the ring is driven outwards in three pushes, like **a wave** on water. Or it **clenches**, or it **glows**. Each of the four comes about as often as the others. Sometimes the picture turns into its **negative** at the end, for a moment.
- **Turn it with a finger:** the rings of Mihawk and of Imu are drawn as if with a brush, thicker on one side. So you see them turn, which a perfect ring would not show. While you turn it, lids and skin are gone, and with them the yellow of Imu, which is the ball of the eye.
- **Shake it:** its look jumps from point to point. Then it has found you, and glares.

## What is missing

- The slit of light across the iris of Mihawk, and the white dot in the red of Imu: an eye has no highlights yet.
- The second line below the lower lid of Mihawk, and the lashes of Imu.
- The grey white in the corner of Imu's eye, beside the yellow: the ball of an eye has one colour.
- The shadow of Imu is smaller than it should be. All eyes of a pack have an iris of one size, and this eye is nearly all iris.
- A cut of Mihawk's black blade across the screen.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/hawk.h`](../../styles/hawk.h). The iris takes 40 % of the screen, against 42 % in the watch as it comes. For single eyes: [`styles/imu.h`](../../styles/imu.h) and [`styles/imu_shadow.h`](../../styles/imu_shadow.h). |
| Its character | [`characters/hawk.h`](../../characters/hawk.h). For both eyes of Imu: [`characters/imu.h`](../../characters/imu.h). |
| What its power shows | `HawkStrike, RingWave, Clench, Glow, Negative`. [`HawkStrike`](../../effects/hawk_strike.h) was made for Mihawk, and [`RingWave`](../../effects/README.md#ring_wave) for an eye with rings and a white. |
| How one eye turns into the next | `Rings` |

## Build it

```bash
idf.py -B build/grandline -DIDF_TARGET=esp32s3 -DEYES_PACK=grandline build
idf.py -B build/grandline -p PORT flash
```

Without a watch:

```bash
cmake -S tools/eyes_preview -B build/preview_grandline -G Ninja -DEYES_PACK=grandline
cmake --build build/preview_grandline --target gaze_preview
build/preview_grandline/gaze_preview film build/out.rgb imu 20
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

[The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has seen this pack on a watch yet, so nobody knows whether its pictures are in time. The skin is what may be too dear. It fills the round screen, in every picture in which the eye is seen as a whole, and what that costs on the watch is still being worked on. What the cost sheet counts on the computer, `eye_cost_pack_grandline`:

| The largest in one picture | This pack | Mihawk alone | Mihawk without line and skin | The watch as it comes |
| --- | --- | --- | --- | --- |
| Strips sent, in ten pictures | 226 | 217 | 165 | 205 |
| Lit rows | 466 | 466 | 246 | 297 |
| Lit pixels | 164,449 | 164,449 | 55,150 | 89,831 |
| Pixels filled with colour | 68,709 | 62,680 | 62,680 | 90,755 |
| Pixels of the skin | 164,307 | 164,307 | 0 | 0 |
| Outlines drawn | 4 | 4 | 4 | 30 |
| Pixels dimmed by the lids | 9,089 | 6,874 | 6,874 | 9,837 |
| Pixels of the halo in the night | 14,441 | 14,364 | 14,709 | 14,032 |
| Tables in the fast memory, in bytes | 133,466 | 133,426 | 130,570 | 131,328 |

So the eyes themselves ask for less than those of the watch as it comes, and Imu adds little to Mihawk: 40 bytes, and a tenth more pixels to fill. The skin lights the whole screen, which is 83 % more pixels than the watch as it comes lights in any picture. The line along the lids is black and lights nothing.

## Made by

Yunho Ding, with Claude. MIT licence for the drawings and the numbers, which are own work: no picture was copied. The characters belong to Eiichiro Oda, Shueisha and Toei Animation. This is a work of fans, and has nothing to do with them.
