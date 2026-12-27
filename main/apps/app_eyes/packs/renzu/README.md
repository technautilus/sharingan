# renzu: the lens

![A round lens with a lit core, rings of cyan and amber light and a broken black ring, looking about in straight moves and closing to a slit](../../../../../docs/images/patterns/renzu.gif)

The lens of a machine. A white core shines in the middle, with rings of cyan and amber light around it, and a broken black ring with twelve marks turns at the edge. It has no white and no corners: it hangs in the dark, and two shutters close it from above and below. It is exact: every blink is like the last one, it never trembles, and its look goes to a point in one straight move and holds it.

A watch has one eye with this pack. It lives, takes a tap, a finger and shaking like every eye, and a key shows the same eye again: its pattern spins once around and settles.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/renzu.h`](../../styles/renzu.h): a lens that hangs in the dark, with two shutters. |
| Its character | [`characters/renzu.h`](../../characters/renzu.h): exact in all it does. |
| What its power shows | `Turn, Afterimage, Glow, Negative`: the pattern turns once around, or is seen twice, or the lens glows, and now and then the picture is its negative for a moment. It has no rings to push, and it does not bleed. |
| How one eye turns into another | `Rings`, for a key that shows the same eye again. |
| The eyes | [`renzu`](../../../../../tools/eyes/patterns/renzu.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-worlds) describes. |

## Build it

```bash
idf.py -B build/renzu -DIDF_TARGET=esp32s3 -DEYES_PACK=renzu build
idf.py -B build/renzu -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_renzu film build/out.rgb renzu 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has measured whether its pictures are ready in time, so the eye may stutter on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_renzu`, says what to look at there:

- It is the heaviest of the packs, and the one that is most likely to be late.
- The tables of the picture take 9,600 bytes more of the fast memory than those of the watch as it comes, which has 19,875 bytes of it left.
- It fills 119,796 pixels with colour in one picture, 32 % more than the heaviest measured picture, and lights 106,068 of them, 18 % more.
- It draws 36 outlines, 20 % more than the heaviest measured picture, and its halo has 44 % more pixels.

[Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Made by

Yunho Ding, with Claude. MIT licence.
