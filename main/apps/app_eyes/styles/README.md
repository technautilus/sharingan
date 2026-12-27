# The styles

A style is what the eye looks like around its pattern: the outline of the lids, how much of the iris they cover, the shadow under the upper lid, and the white. Each one is a file of numbers in this folder, and one of them is built. They change nothing that the eye does, and nothing about the keys, the tap, the finger or the shaking.

| Name | What it is | Made by |
| --- | --- | --- |
| `uchiha` | **The style of the watch.** A long, low, slanted eye, measured from a picture of Itachi's. | Yunho Ding |
| `round` | The example of another style: a rounder, wide-awake eye with a warmer white. | Yunho Ding |
| [`cold`](#cold), `cold_right` | Narrow and sharp, with a flat upper lid and a pointed outer corner. | Yunho Ding, with Claude |
| [`gentle`](#gentle), `gentle_right` | Tall, round and young, with an outer corner that hangs a little. | Yunho Ding, with Claude |
| [`sleepy`](#sleepy), `sleepy_right` | A heavy upper lid that hangs down to the pupil, with a broad shadow. | Yunho Ding, with Claude |
| [`dark`](#for-single-eyes) | For single eyes of a pack: the ball is dark around the iris, and the iris has no line around it. All else is the style of its pack. | Yunho Ding, with Claude |

Three more styles belong each to an eye of its own, and come with its [pack](../packs/README.md): `konpeito`, `tokage` and `renzu`. [The page of the eyes](../../../../tools/eyes/patterns/README.md#eyes-of-other-worlds) shows them.

## Choose one

Name it when you build, here `cold`. Give that build a folder of its own, so that your usual build stays what it is:

```bash
idf.py -B build/cold -DIDF_TARGET=esp32s3 -DEYES_STYLE=cold build
idf.py -B build/cold -p PORT flash
```

The folder keeps the name until it is given another one, and `-DEYES_STYLE=` with nothing behind it takes it back. A [pack](../packs/README.md) can name a style too, with a character, the eyes and all else that a watch has.

To see it on the computer, without a watch:

```bash
cmake -S tools/eyes_preview -B build/preview_cold -G Ninja -DEYES_STYLE=cold
cmake --build build/preview_cold --target gaze_preview
build/preview_cold/gaze_preview film build/out.rgb itachi 20
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

In the usual build, without a choice, every style has a preview of its own: `gaze_preview_style_cold`. So several can be compared. [The guide of the app](../README.md#make-a-style) says how to make a style of your own.

## For single eyes

A [pack](../packs/README.md#a-style-for-single-eyes) has one style for its eyes, and may give single eyes another one: `#define EYES_STYLES (dark, madara), (gentle, sarada)`. Any style of this folder can be named there, if its iris is as large as that of the pack.

A file that is made for single eyes says only what it changes. [`dark.h`](dark.h) has two lines, `White` and `RimLine`: the eye keeps the lids, the shadow and the look of its pack, and the ball around its iris is dark. A number that such a file leaves out is that of the style of the pack; one that the pack leaves out too is that of the watch as it comes. Built alone, as `-DEYES_STYLE=dark`, it is the style of the watch with a dark ball.

## cold

<img src="images/cold.gif" width="233" alt="Itachi's pattern in a narrow, slanted eye: it blinks, glances aside, fights, and glares through a slit">

A narrow eye that is not impressed. The upper lid is one long, nearly straight line just above the pupil, the shadow under it is thin and hard, and the outer corner is a point drawn far up. The white is cool. It moves its look and hardly its lids, and its glare is a slit. Made by Yunho Ding, with Claude.

## gentle

<img src="images/gentle.gif" width="233" alt="Itachi's pattern in a tall, round eye whose outer corner hangs lower than the inner one">

A young, soft eye. The upper lid is a high arch that leaves nearly all of the iris to be seen, and falls in one bow to an outer corner that lies lower than the inner one. The white is light and warm. Even its glare looks more sulky than dangerous. Made by Yunho Ding, with Claude.

## sleepy

<img src="images/sleepy.gif" width="233" alt="Itachi's pattern below a heavy upper lid with a broad shadow; in the fight the lid lifts">

An eye that would rather be left alone. The upper lid hangs flat across the iris, so low that the pupil lies in its broad, dark shadow, and the white is a tired grey. Shake the watch and the lid lifts for the fight. When it is over, it sinks again. Made by Yunho Ding, with Claude.

## The right eye

![Each of the three styles as a pair, at rest and in the glare](images/pairs.png)

Every style on this page is a left eye. `cold_right`, `gentle_right` and `sleepy_right` are the right eyes that belong to them: the same lids in a mirror. Seen from the front, the right eye stands on the left, so two watches side by side look at you with a pair. Only the lids are mirrored: the pattern, and the way it turns, stays as it is. Made by Yunho Ding, with Claude.

A pack cannot name both eyes of a pair yet, one for its eyes and one for a single eye: the build says so.

A new style gets its right eye from [`mirror.h`](mirror.h): `cold.h` and `cold_right.h` show how. It needs `ShadowOut = 0`, because the edge of the shadow can lean only towards the corner at the right of the screen. `uchiha` leans it, so it has no right eye yet.
