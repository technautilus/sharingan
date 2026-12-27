# kimetsu: four eyes of Demon Slayer

<p>
<img src="../../../../../docs/images/patterns/tanjiro.gif" width="170" alt="Tanjiro's eye: a crimson iris, nearly black in its upper part with a jagged lower edge, and a white pupil, looking about and blinking">
<img src="../../../../../docs/images/patterns/nezuko.gif" width="170" alt="Nezuko's eye: a pink iris, dark plum above a jagged edge and nearly white below, with a white diamond for a pupil">
<img src="../../../../../docs/images/patterns/rengoku.gif" width="170" alt="Rengoku's eye: a white dot in a red disc in a gold iris with a dark outline">
<img src="../../../../../docs/images/patterns/muzan.gif" width="170" alt="Muzan's eye: an upright slit in an iris that glows from salmon in the middle to red at the rim, with fine dark strokes">
</p>

Four eyes of *Demon Slayer: Kimetsu no Yaiba*, each drawn after stills of the anime, so that somebody who has seen the series knows whose eye it is.

- **Tanjiro Kamado.** The upper part of the iris is nearly black and ends in a jagged edge; below it lies a bright crimson crescent, and the pupil is a white oval.
- **Nezuko Kamado.** The same build in pink: dark plum above, nearly white at the lower rim, and a white diamond for a pupil.
- **Kyojuro Rengoku.** A white dot in a red disc in a gold iris with a dark outline. It is colours alone.
- **Muzan Kibutsuji.** An upright slit in an iris that glows from salmon in the middle to red at the rim, with fine dark strokes that come in from the rim.

The keys go through the four, and the last is followed by the first. Each lives, takes a tap, a finger and shaking like every eye.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/kimetsu.h`](../../styles/kimetsu.h): the large, tall eye of the young characters. The lids touch the iris above and below, so no white is seen there, and the iris takes 54 % of the screen. |
| Its character | None yet: the four rest and blink like nobody, and their power shows nothing. A character for each of them is [in work](https://github.com/yunho7687/irisling/issues/9). |
| What its power shows | `Afterimage, Glow, Heartbeat, Negative`. Not the turn: these eyes have an above and a below, and would stand on their heads. |
| How one eye turns into another | `Rings` for every pair. |
| The eyes | [`tanjiro`](../../../../../tools/eyes/patterns/tanjiro.py), [`nezuko`](../../../../../tools/eyes/patterns/nezuko.py), [`rengoku`](../../../../../tools/eyes/patterns/rengoku.py) and [`muzan`](../../../../../tools/eyes/patterns/muzan.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-series) describes. |

## What the watch cannot draw yet

A still of the series shows more than this pack does. What is missing is missing because a pack is data, and the engine has no word for it today:

- **The tall iris.** Tanjiro's and Nezuko's iris is an upright oval, about 1.25 times as high as wide. Here it is a circle.
- **A lid for each eye.** Rengoku's eye is wide open, with white all around the iris, and Muzan's is narrow under a heavy lid. The engine can do that now, with [a style for single eyes](../README.md#a-style-for-single-eyes), but these two styles are not made yet: all four have that of the two children.
- **The lashes**, and the highlights that lie over the iris. A [line along the lids](../../README.md#make-a-style) can be drawn now, and this style has none yet.

## Build it

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
idf.py -B build/kimetsu -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_kimetsu film build/out.rgb tanjiro 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**Not measured on a watch yet.** The firmware compiles with it without a warning, and its tests pass on the computer. Its cost sheet, `build/eyes_preview/eye_cost_pack_kimetsu`, says what to look at there. The iris is larger than that of the watch as it comes, so at rest a picture lights 62,082 pixels, 62 % more than a picture of the watch as it comes that is alike. Its lids dim 17,685 pixels in one picture, 80 % more than the heaviest measured picture of the watch as it comes, and its halo has 38 % more pixels. Its tables take 5,586 bytes more of the fast memory, of which the watch has 19,875 left. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Where the designs come from

The names and designs belong to *Demon Slayer: Kimetsu no Yaiba* by Koyoharu Gotouge. This is a fan project. It is not affiliated with, or endorsed by, the rights holders. The eyes were drawn for this app after character stills of the anime: proportions, counts and colours were measured from them, and no picture of the series is in the repository.

## In the list of the README

| Eye | Demon Slayer | 鬼灭之刃 | 鬼滅の刃 |
| --- | --- | --- | --- |
| The pack | Kimetsu | 鬼灭之刃 | 鬼滅の刃 |
| `tanjiro` | Tanjiro | 炭治郎 | 竈門炭治郎 |
| `nezuko` | Nezuko | 祢豆子 | 竈門禰豆子 |
| `rengoku` | Rengoku | 炼狱 | 煉獄杏寿郎 |
| `muzan` | Muzan | 无惨 | 鬼舞辻無惨 |

## Made by

Yunho Ding, with Claude. MIT licence.
