# chainsaw: the eye of Makima

![Makima's eye: a gold iris with two rings of red around a small dark pupil, between calm lids, looking about and blinking](../../../../../docs/images/patterns/makima.gif)

The eye of Makima in *Chainsaw Man*: a small dark pupil, two rings of red in a gold iris, and a dark outline. The lids are long and calm, and the upper one lies over the top of the iris, so the eye gives nothing away.

A watch has one eye with this pack. It lives, takes a tap, a finger and shaking like every eye, and a key shows the same eye again.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/makima.h`](../../styles/makima.h): long and low, with an upper lid that covers the top of the iris. The iris takes 46 % of the screen. |
| Its character | None yet: she rests and blinks like nobody, and her power shows nothing. Her character is [in work](https://github.com/yunho7687/irisling/issues/9). |
| What its power shows | `Glow, Heartbeat, Negative`. The eye is colours alone, so it has no shape that could turn or be seen twice. |
| How one eye turns into another | `Rings`, for a key that shows the same eye again. |
| The eyes | [`makima`](../../../../../tools/eyes/patterns/makima.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-series) describes. |

## What is not certain

The number of rings is from a small picture and from what readers of the manga know of this eye: no close still of the anime was at hand to count them. If you have one, count, and correct [`makima.py`](../../../../../tools/eyes/patterns/makima.py).

## Build it

```bash
idf.py -B build/chainsaw -DIDF_TARGET=esp32s3 -DEYES_PACK=chainsaw build
idf.py -B build/chainsaw -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_chainsaw film build/out.rgb makima 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**Not measured on a watch yet.** The firmware compiles with it without a warning, and its tests pass on the computer. Its cost sheet, `build/eyes_preview/eye_cost_pack_chainsaw`, says what to look at there. At rest a picture lights 49,578 pixels, 29 % more than a picture of the watch as it comes that is alike. Its lids dim 16,892 pixels in one picture, 72 % more than the heaviest measured picture of the watch as it comes, and its halo has 10 % more pixels. It draws no outline at all, and its tables take 1,854 bytes more of the fast memory, of which the watch has 19,875 left. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Where the design comes from

The name and the design belong to *Chainsaw Man* by Tatsuki Fujimoto. This is a fan project. It is not affiliated with, or endorsed by, the rights holders. The eye was drawn for this app, and no picture of the series is in the repository.

## In the list of the README

| Eye | Chainsaw Man | 电锯人 | チェンソーマン |
| --- | --- | --- | --- |
| The pack | Chainsaw | 电锯人 | チェンソーマン |
| `makima` | Makima | 玛奇玛 | マキマ |

## Made by

Yunho Ding, with Claude. MIT licence.
