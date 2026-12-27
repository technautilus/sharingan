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

**Yes, and it is in time.** One run of the measuring firmware on a watch, on 2026-12-27, from commit a60a64b:

| | This pack | The watch as it comes |
| --- | --- | --- |
| Pictures late | none | none |
| Pictures torn | none | none |
| Cost of the heaviest picture | 17.8 ms, in a fight | 17.1 ms, in the glow |
| Fast memory left | 15,139 bytes, the largest piece 11,264 | 19,875 bytes, the largest piece 13,824 |
| Tables outside the fast memory | none | none |

Also without a power it is heavier than the watch as it comes: when a key is pressed, a picture takes 6.0 ms of work on average, against 4.1 ms. The cost sheet, `build/eyes_preview/eye_cost_pack_tokage`, says why:

- It draws 34 outlines in one picture, 13 % more than the heaviest measured picture of the watch as it comes: the slit and its sixteen fibres.
- At rest it fills 61,001 pixels with colour, 49 % more than a picture of the watch as it comes that is alike.
- Its halo has 22 % more pixels than the heaviest measured picture.

[Measured, or not](../README.md#measured-or-not) says what such a run is, and what it is not.

## Made by

Yunho Ding, with Claude. MIT licence.
