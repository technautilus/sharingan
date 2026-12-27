# konpeito: the sugar star

![A large round eye with a violet and pink iris, a black pupil with a white star and two white dots in it, looking about and blinking](../../../../../docs/images/patterns/konpeito.gif)

A large, soft eye in the manner of a romantic comedy. The iris goes from violet to a rosy pink, and three highlights sparkle in a big black pupil: a star with four points and two dots. It is trusting and lively: it looks at you a lot, blinks often and softly, and opens its lids wide when something surprises it.

A watch has one eye with this pack. It lives, takes a tap, a finger and shaking like every eye, and a key shows the same eye again: its pattern spins once around and settles.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/konpeito.h`](../../styles/konpeito.h): large and round, all iris. The iris takes 56 % of the screen, against 42 % in the watch as it comes, and the white is a little rosy. |
| Its character | [`characters/konpeito.h`](../../characters/konpeito.h): trusting and lively. |
| What its power shows | `Turn, Afterimage, Glow, Negative`: the pattern turns once around with its highlights, or is seen twice, or the eye glows, and now and then the picture is its negative for a moment. It has no rings to push, and it does not bleed. |
| How one eye turns into another | `Rings`, for a key that shows the same eye again. |
| The eyes | [`konpeito`](../../../../../tools/eyes/patterns/konpeito.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-worlds) describes. |

## Build it

```bash
idf.py -B build/konpeito -DIDF_TARGET=esp32s3 -DEYES_PACK=konpeito build
idf.py -B build/konpeito -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_konpeito film build/out.rgb konpeito 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has measured whether its pictures are ready in time, so the eye may stutter on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_konpeito`, says what to look at there:

- The tables of the picture take 6,488 bytes more of the fast memory than those of the watch as it comes, which has 19,875 bytes of it left.
- At rest it fills 75,000 pixels with colour, 84 % more than a picture of the watch as it comes that is alike: the iris is larger.
- Its lids dim 21,180 pixels in one picture, 115 % more than the heaviest measured picture, and its halo has 20 % more pixels.
- It draws 8 outlines, against 30: the pattern itself is light.

[Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Made by

Yunho Ding, with Claude. MIT licence.
