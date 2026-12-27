# orochimaru: Orochimaru: the snake

![A slanted eye with a brown and gold iris and an upright slit: it draws back, strikes at you, and sinks back slowly](preview.gif)

The eye of Orochimaru, one of the three legendary ninja. A narrow black slit stands upright in a brown iris, with a band of gold around it, a ragged fringe of level dark strokes at its left and at its right, and a heavy black rim. The upper lid rises steeply from the inner corner and runs on nearly straight.

It has found something that it wants. It looks at you without a blink for as long as it likes, and shuts only four or five times in a minute, slowly. Now and then its lids just sink, with pleasure. When it looks aside it glides there. Its lids fly open only for a stare, once in two or three minutes; for its power they narrow.

Tap it, and the snake strikes: the eye draws back, slowly, and then it is before you at once.

The violet marks around his eye are not here: the watch draws nothing on the skin.

![The eye at rest, half shut, looking to its outer corner, turning under a finger, and showing its power](eyes.png)

At rest, half shut, looking to its outer corner, turning under a finger, and showing its power.

A watch has one eye with this pack. It lives, takes a tap, a finger and shaking like every eye, and a key shows the same eye again: its pattern spins once around and settles.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/orochimaru.h`](../../styles/orochimaru.h): a slanted almond with a low, pointed inner corner and a grey white. |
| Its character | [`characters/orochimaru.h`](../../characters/orochimaru.h): a snake that waits. |
| What its power shows | `Strike, Glow, Negative`: the strike, a light in the iris, and at the end of one of them now and then the negative. `Turn` is left out, because it would lay the slit on its side. |
| How one eye turns into another | `Rings`, for a key that shows the same eye again. |
| The eye | [`orochimaru`](../../../../../tools/eyes/patterns/orochimaru.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#orochimaru-the-snake) describes. |

## Build it

```bash
idf.py -B build/orochimaru -DIDF_TARGET=esp32s3 -DEYES_PACK=orochimaru build
idf.py -B build/orochimaru -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_orochimaru film build/out.rgb orochimaru 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Its tests pass, and nobody has measured it on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_orochimaru`, says what to look at there: when the eye glows, its halo has 10 % more pixels than in the heaviest measured picture of the watch as it comes. In a fight the lids dim 9 % more, and its tables take 1,846 bytes more of the fast memory. At rest it fills 28 % more pixels with colour than a picture of the watch as it comes that is alike. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## In the list of the README

| Eye | Naruto | 火影忍者 | NARUTO -ナルト- |
| --- | --- | --- | --- |
| The pack | Orochimaru | 大蛇丸 | 大蛇丸 |
| `orochimaru` | Orochimaru | 大蛇丸 | 大蛇丸 |

## Made by

Yunho Ding, with Claude. The files are under the MIT licence. Orochimaru belongs to Masashi Kishimoto's Naruto and its publishers: this is a fan's drawing of the eye, made by looking at the series, and no picture of the series is in the repository.
