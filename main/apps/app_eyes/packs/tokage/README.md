# tokage: the lizard

![A slanted eye with a dark ball, a gold and green iris with fine black fibres and an upright slit for a pupil, looking about and blinking slowly](../../../../../docs/images/patterns/tokage.gif)

The eye of a reptile, in the manner of dark fantasy. An upright slit runs from rim to rim through an iris that is gold in the middle and dark green at the edge, with sixteen fine fibres around it. There is no white: the ball is dark, like wet stone. It is cold-blooded: it lies in wait, holds you for a long time without a tremble, and then its look is somewhere else at once.

A watch has one eye with this pack. It lives, takes a tap, a finger and shaking like every eye, and a key shows the same eye again: its pattern spins once around and settles.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/tokage.h`](../../styles/tokage.h): a long slanted almond with sharp corners. The upper and the lower lid are the same shape, turned upside down. |
| Its character | [`characters/tokage.h`](../../characters/tokage.h): cold-blooded. It blinks seldom and slowly. |
| What its power shows | `Afterimage, Glow`: the pattern is seen twice for a moment, or the eye glows. The powers that would spin the slit are left out. |
| How one eye turns into another | `Rings`, for a key that shows the same eye again. |
| The eyes | [`tokage`](../../../../../tools/eyes/patterns/tokage.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-worlds) describes. |

## Build it

```bash
idf.py -B build/tokage -DIDF_TARGET=esp32s3 -DEYES_PACK=tokage build
idf.py -B build/tokage -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_tokage film build/out.rgb tokage 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has measured whether its pictures are ready in time, so the eye may stutter on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_tokage`, says what to look at there:

- The tables of the picture take 3,798 bytes more of the fast memory than those of the watch as it comes, which has 19,875 bytes of it left.
- It draws 34 outlines in one picture, 13 % more than the heaviest measured picture: the slit and its sixteen fibres.
- At rest it fills 61,001 pixels with colour, 49 % more than a picture of the watch as it comes that is alike.
- Its halo has 22 % more pixels than the heaviest measured picture.

[Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Made by

Yunho Ding, with Claude. MIT licence.
